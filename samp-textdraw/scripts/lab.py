"""Resolve the pinned Windows CLI and pass through its arguments, streams and exit code."""
from __future__ import annotations

import json
import os
from pathlib import Path
import subprocess
import sys

INSTALLER = Path(__file__).with_name('bootstrap.ps1').resolve()


def resolve(explicit=None, *, managed=False, offline=False):
    if sys.platform != 'win32':
        raise ValueError('The TextDrawLab CLI requires Windows x64.')
    shell = Path(os.environ['SystemRoot'])/'System32/WindowsPowerShell/v1.0/powershell.exe'
    command = [shell, '-NoProfile', '-NonInteractive', '-File', INSTALLER]
    if explicit:
        command.extend(['-LabPath', Path(explicit).expanduser().resolve()])
    if managed:
        command.append('-Managed')
    if offline:
        command.append('-Offline')
    # Do not let a parent PowerShell 7 session hide Windows PowerShell modules.
    env = os.environ.copy()
    env['PSMODULEPATH'] = str(shell.parent / 'Modules')
    result = subprocess.run(command, env=env, capture_output=True)
    try:
        info = json.loads(result.stdout.decode('utf-8-sig'))
    except (ValueError, UnicodeError) as exc:
        error = (result.stderr or result.stdout).decode('utf-8', 'replace').strip()
        raise ValueError('PowerShell could not run bootstrap.ps1. ' + error[-650:]) from exc
    if result.returncode or not info.get('ok'):
        raise ValueError(info.get('error', 'TextDrawLab installation failed.'))
    return info


def locate(explicit=None):
    """Also used by render_matrix.py. Do not write to the JSON Lines stream."""
    return resolve(explicit)['lab']


def main(args):
    try:
        if args and args[0] in ('--locate', '--install'):
            if set(args[1:]) - {'--offline'}:
                raise ValueError('Usage: lab.py (--locate | --install) [--offline]')
            info = resolve(managed=args[0] == '--install', offline='--offline' in args)
            print(json.dumps(info))
            return 0
        return subprocess.run([locate(), *args]).returncode
    except (OSError, KeyError, ValueError) as exc:
        print(json.dumps(dict(ok=False, error=str(exc))))
        return 1


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
