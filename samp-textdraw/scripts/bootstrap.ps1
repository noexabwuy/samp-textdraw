# Windows PowerShell 5.1+ or PowerShell 7. Writes one JSON object to stdout.
[CmdletBinding()]
param(
    [string] $LabPath,
    [string] $Archive = $env:TDLAB_ARCHIVE,
    [switch] $Offline,
    [switch] $Managed
)

$ErrorActionPreference = 'Stop'
$ProgressPreference = 'SilentlyContinue'
[Console]::OutputEncoding = [System.Text.UTF8Encoding]::new($false)
$skill = Split-Path -Parent $PSScriptRoot

function Read-ReleaseSpec {
    $spec = Get-Content -LiteralPath (Join-Path $PSScriptRoot 'release.json') -Raw -Encoding UTF8 | ConvertFrom-Json
    $uri = [Uri]$spec.url
    if ($spec.version -notmatch '^\d+\.\d+\.\d+$' -or
        $spec.sha256 -notmatch '^[a-f0-9]{64}$' -or $spec.inventory -notmatch '^[a-f0-9]{64}$' -or
        [long]$spec.bytes -le 0 -or [long]$spec.files -le 0 -or
        ($uri.Scheme -ne 'https' -and !($uri.Scheme -eq 'http' -and $uri.IsLoopback))) {
        throw 'Invalid release manifest. Reinstall the skill from a trusted source.'
    }
    return $spec
}

function Get-LabInfo([string] $Folder, [string] $Source) {
    $folderPath = [IO.Path]::GetFullPath($Folder)
    return [ordered]@{
        ok = $true
        lab = [IO.Path]::Combine($folderPath,'TextDrawLab.exe')
        python = [IO.Path]::Combine($folderPath,'runtime','python.exe')
        version = $spec.version
        source = $Source
    }
}

function Find-ManualLab([string] $Location, [string] $Source, [bool] $Required) {
    if (!$Location) { return }
    if (Test-Path -LiteralPath $Location -PathType Container) {
        $Location = Join-Path $Location 'TextDrawLab.exe'
    }
    if (Test-Path -LiteralPath $Location -PathType Leaf) {
        $exe = Get-Item -LiteralPath $Location
        $folder = $exe.DirectoryName
        $versionFile = Join-Path $folder 'VERSION'
        if ((Test-Path -LiteralPath $versionFile -PathType Leaf) -and
            ([IO.File]::ReadAllText($versionFile).Trim() -eq $spec.version) -and
            (Test-Path -LiteralPath (Join-Path $folder 'runtime/python.exe') -PathType Leaf) -and
            (Test-Path -LiteralPath (Join-Path $folder 'native/raster.dll') -PathType Leaf) -and
            (Test-Path -LiteralPath (Join-Path $folder 'engine/tdcalls.py') -PathType Leaf) -and
            (Test-Path -LiteralPath (Join-Path $folder 'lab.py') -PathType Leaf)) {
            # A repacked portable build can share a version with an older archive.
            $index = Join-Path $folder 'CONTENTS.sha256'
            if ((Test-Path -LiteralPath $index -PathType Leaf) -and
                (Get-FileHash -LiteralPath $index -Algorithm SHA256).Hash -ne $spec.inventory) {
                if ($Required) { throw 'Your explicit CLI has an older build. Update it or unset TDLAB_EXE.' }
                return
            }
            $info = Get-LabInfo $folder $Source
            $info.lab = $exe.FullName
            return $info
        }
    }
    if ($Required) {
        throw "Expected a complete TextDrawLab $($spec.version) installation at $Location. Correct the explicit path or unset TDLAB_EXE to use the managed CLI."
    }
}

function Test-ManagedLab([string] $Folder) {
    $index = Join-Path $Folder 'CONTENTS.sha256'
    if (!(Test-Path -LiteralPath $index -PathType Leaf)) { return $false }
    if ((Get-FileHash -LiteralPath $index -Algorithm SHA256).Hash -ne $spec.inventory) { return $false }
    $entries = [IO.File]::ReadAllLines($index)
    if ($entries.Length -ne $spec.files) { return $false }
    $hasher = [Security.Cryptography.SHA256]::Create()
    try {
        foreach ($entry in $entries) {
            if ($entry -notmatch '^([a-f0-9]{64})  (.+)$') { return $false }
            $file = [IO.Path]::Combine($Folder, $Matches[2])
            if (![IO.File]::Exists($file)) { return $false }
            $stream = [IO.File]::OpenRead($file)
            try { $digest = [BitConverter]::ToString($hasher.ComputeHash($stream)).Replace('-','') }
            finally { $stream.Dispose() }
            if ($digest -ne $Matches[1]) { return $false }
        }
    } finally { $hasher.Dispose() }
    return $true
}

function Install-ManagedLab([string] $Base) {
    $basePath = [IO.Directory]::CreateDirectory($Base).FullName
    $key = "v$($spec.version)-$($spec.sha256.Substring(0,16))"
    $dest = Join-Path $basePath $key
    $app = Join-Path $dest 'TextDrawLab'
    if (Test-ManagedLab $app) { return Get-LabInfo $app 'cache' }

    $localAsset = Join-Path $skill 'assets/TextDrawLab-win64.zip'
    $src = 'download'
    if ($Archive) { $src = 'archive' }
    elseif (Test-Path -LiteralPath $localAsset -PathType Leaf) { $src = 'bundled' }
    elseif ($Offline -or $env:TDLAB_OFFLINE -eq '1') {
        throw "No intact cached CLI in offline mode. Set TDLAB_ARCHIVE to TextDrawLab-win64.zip for v$($spec.version)."
    }
    # The longest ZIP entry is nested in NumPy's license directory. Keep temporary
    # paths no longer than the final cache path for Windows PowerShell 5.1.
    $stage = Join-Path $basePath ('.staging-' + [Guid]::NewGuid().ToString('N').Substring(0,12))
    [void](New-Item -ItemType Directory -Path $stage)
    $zip = Join-Path $stage 'TextDrawLab-win64.zip'
    try {
        if ($src -eq 'download') {
            try {
                $curl = Join-Path $env:SystemRoot 'System32/curl.exe'
                if (Test-Path -LiteralPath $curl -PathType Leaf) {
                    & $curl -q --fail --silent --show-error --location --max-redirs 6 --connect-timeout 15 --max-time 180 --output $zip -- $spec.url
                    if ($LASTEXITCODE) { throw "curl.exe failed with exit code $LASTEXITCODE." }
                } else {
                    Invoke-WebRequest -UseBasicParsing -Uri $spec.url -OutFile $zip -TimeoutSec 120 -MaximumRedirection 6
                }
            } catch {
                throw "Could not download $($spec.url). $($_.Exception.Message) Set TDLAB_ARCHIVE to the original release ZIP or use the offline package."
            }
        } else {
            if ($src -eq 'archive') { $localAsset = $Archive }
            Copy-Item -LiteralPath $localAsset -Destination $zip
        }
        if ((Get-Item -LiteralPath $zip).Length -ne $spec.bytes -or
            (Get-FileHash -LiteralPath $zip -Algorithm SHA256).Hash -ne $spec.sha256) {
            throw 'Release size or SHA-256 mismatch. No executable has been installed.'
        }
        Add-Type -AssemblyName System.IO.Compression.FileSystem
        $unpacked = Join-Path $stage 'x'
        [IO.Compression.ZipFile]::ExtractToDirectory($zip,$unpacked)
        $folder = Join-Path $unpacked 'TextDrawLab'
        if (!(Test-ManagedLab $folder)) { throw 'The extracted file inventory does not match the pinned release.' }
        $versionText = & (Join-Path $folder 'TextDrawLab.exe') --version
        if ($LASTEXITCODE -ne 0 -or $versionText -ne "TextDrawLab $($spec.version)") {
            throw 'TextDrawLab did not pass its version check.'
        }
        if (Test-Path -LiteralPath $dest) {
            # Never recursively delete a pre-existing cache. Keep a damaged copy for diagnosis.
            $old = Join-Path $basePath ('invalid-' + [Guid]::NewGuid().ToString('N').Substring(0,12))
            [IO.Directory]::Move($dest,$old)
        }
        [IO.Directory]::Move($unpacked,$dest)
        return Get-LabInfo $app $src
    } finally {
        $checked = [IO.Path]::GetFullPath($stage)
        if ([IO.Path]::GetDirectoryName($checked) -eq $basePath.TrimEnd('\','/') -and
            [IO.Path]::GetFileName($checked) -match '^\.staging-[0-9a-f]{12}$' -and
            (Test-Path -LiteralPath $checked -PathType Container)) {
            Remove-Item -LiteralPath $checked -Recurse -Force
        }
    }
}

function Resolve-TextDrawLab {
    if (!$Managed) {
        if ($LabPath) { return Find-ManualLab $LabPath 'explicit' $true }
        if ($env:TDLAB_EXE) { return Find-ManualLab $env:TDLAB_EXE 'environment' $true }
        $nearby = Join-Path (Split-Path -Parent $skill) 'TextDrawLab'
        $found = Find-ManualLab $nearby 'sibling' $false
        if ($found) { return $found }
        $cfg = Join-Path $skill 'paths.local.json'
        if (Test-Path -LiteralPath $cfg -PathType Leaf) {
            $local = Get-Content -LiteralPath $cfg -Raw -Encoding UTF8 | ConvertFrom-Json
            $found = Find-ManualLab $local.lab 'local' $false
            if ($found) { return $found }
        }
        $cmd = Get-Command TextDrawLab.exe -CommandType Application -ErrorAction SilentlyContinue | Select-Object -First 1
        if ($cmd) {
            $found = Find-ManualLab $cmd.Source 'path' $false
            if ($found) { return $found }
        }
    }
    $base = $env:TDLAB_CACHE
    if (!$base) { $base = Join-Path ([Environment]::GetFolderPath('LocalApplicationData')) 'TextDrawLab\releases' }
    $base = $ExecutionContext.SessionState.Path.GetUnresolvedProviderPathFromPSPath($base)
    if ($env:TDLAB_GAME) {
        $game = [IO.Path]::GetFullPath($env:TDLAB_GAME).TrimEnd('\','/') + '\'
        if (($base.TrimEnd('\','/')+'\').StartsWith($game,[StringComparison]::OrdinalIgnoreCase)) {
            throw 'Choose TDLAB_CACHE outside the game directory.'
        }
    }
    # Serialize writers for the same cache entry without blocking independent installations.
    $identity = [IO.Path]::GetFullPath($base).TrimEnd('\','/').ToUpperInvariant() + '|' + $spec.sha256
    $hasher = [Security.Cryptography.SHA256]::Create()
    try { $key = [BitConverter]::ToString($hasher.ComputeHash([Text.Encoding]::UTF8.GetBytes($identity))) }
    finally { $hasher.Dispose() }
    $mutex = [Threading.Mutex]::new($false, ('Local\TextDrawLab-' + $key))
    $locked = $false
    try {
        try { $locked = $mutex.WaitOne(180000) }
        catch [Threading.AbandonedMutexException] { $locked = $true }
        if (!$locked) { throw 'Timed out waiting for another TextDrawLab installation.' }
        return Install-ManagedLab $base
    } finally {
        if ($locked) { $mutex.ReleaseMutex() }
        $mutex.Dispose()
    }
}

try {
    if (![Environment]::Is64BitOperatingSystem -or $env:OS -ne 'Windows_NT') {
        throw 'The portable CLI needs 64-bit Windows.'
    }
    $spec = Read-ReleaseSpec
    $result = Resolve-TextDrawLab
    $result | ConvertTo-Json -Compress
} catch {
    $message = $_.Exception.Message
    if ($_.Exception.GetBaseException() -is [IO.PathTooLongException]) {
        $message = 'The installation path exceeds the Windows path limit. Set TDLAB_CACHE to a shorter directory.'
    }
    [ordered]@{ok=$false;error=$message} | ConvertTo-Json -Compress
    exit 1
}
