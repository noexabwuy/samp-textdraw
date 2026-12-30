# Installing TextDrawLab

The skill runs on 64-bit Windows. The installer uses Windows PowerShell 5.1 or later and the current user's local cache. No system Python, pip, administrator access or changes to the game are required. The Python helpers work with Python 3.10+ and the standard library. Run these commands from the skill folder or pass absolute script paths.

## First use

With Python installed, run the launcher or call `render_matrix.py` directly. Both locate a compatible installation or install the pinned release before rendering. The first command below also returns the executable path, Python path, version and installation source.

```powershell
$info = python -B scripts/lab.py --locate | ConvertFrom-Json
if (!$info.ok) { throw $info.error }
$py = $info.python
python -B scripts/lab.py --version
```

Without a system Python, run the installer once. Use its returned interpreter for the helper scripts.

```powershell
$info = & .\scripts\bootstrap.ps1 | ConvertFrom-Json
if (!$info.ok) { throw $info.error }
$py = $info.python
& $py -B -X utf8 scripts/lab.py --version
```

For a new CLI installation, the launcher reads [release.json](../scripts/release.json) and downloads the [pinned Windows ZIP](https://github.com/moreveal/TextDrawLab/releases/download/v1.0.0/TextDrawLab-win64.zip). It checks the archive length and SHA-256, extracts into a temporary directory, verifies the pinned file inventory and runs `--version` before making the installation available. Concurrent launches using the same cache entry share a lock. Other caches can install independently. A valid managed cache works without network access. The helper rechecks the inventory before reuse. A damaged installation is set aside during a successful repair.

## Game files and fonts

The server API defaults to [open.mp](api.md). The rendering profile is independent of the server headers. The renderer reads a local GTA San Andreas 1.0 US installation with SA-MP 0.3.7 R5-1 files. It does not launch the game, launcher or server. Game assets, SanLtd fonts and the Pawn compiler are separate inputs. Check the game path and font profile before beginning a Russian design.

```powershell
$env:TDLAB_GAME = Read-Host 'Directory containing gta_sa.exe and samp.dll'
& $info.lab --font-profile game --fonts
& $info.lab --font-profile game --size 1280x720 --clear 0A1F28 (Join-Path (Split-Path $info.lab) 'examples/mirror.pwn') -o review/mirror.png
```

Use the `$info` from either installation example above. A command-line `--game` overrides `TDLAB_GAME` for that run. Without either, the renderer checks standard Games and Rockstar Games installation folders. If a valid installation cannot be found, ask for the game directory once. Do not fetch any game files.

For Russian text, use a matching SanLtd pair in the game or set `TDLAB_SANLTD` to an external directory containing `models/fonts.txd` and `data/fonts.dat`. Keep the stock game intact. The profile report should show `sanltd=true`. If it does not, explain which files are missing before claiming a verified Russian render.

```powershell
$env:TDLAB_SANLTD = Read-Host 'External SanLtd directory'
& $info.lab --font-profile sanltd --fonts
& $py -B -X utf8 evals/smoke.py --out review/checks
```

## Overrides and offline use

1. A manual `--lab` in the matrix script or `TDLAB_EXE` can select an executable or its containing folder. An invalid explicit override produces an error. Fix or unset it to resume automatic setup.
2. The resolver also looks for a version-matched sibling `TextDrawLab` folder, a private `paths.local.json` with a `lab` entry in the skill root, or an installation on PATH. These are user-managed installations. Only select a trusted local copy.
3. Otherwise it checks the managed version under `%LOCALAPPDATA%\TextDrawLab\releases`. Set `TDLAB_CACHE` to move the cache outside the game directory. Use a short path on machines with legacy Windows path limits.
4. On a cache miss the source order is `TDLAB_ARCHIVE`, the optional bundled `assets/TextDrawLab-win64.zip`, then the pinned GitHub release. The archive digest is always required. Set `TDLAB_OFFLINE=1` to forbid downloading.

For an air-gapped machine, extract the offline skill ZIP including its assets directory. Alternatively, point to the original, unmodified portable ZIP. To exercise only the managed path, bypassing manual installations, run either of the following.

```powershell
$env:TDLAB_ARCHIVE = (Resolve-Path .\TextDrawLab-win64.zip).Path
& .\scripts\bootstrap.ps1 -Managed -Offline
# Equivalent when a Python interpreter is already available
python -B scripts/lab.py --install --offline
```

If the download is unavailable, obtain the exact pinned ZIP from the maintainer. A different build requires a new release pin. Do not bypass the checksum. For installation errors, report the JSON error and the failed stage. Use the supported PowerShell policy on that computer.
