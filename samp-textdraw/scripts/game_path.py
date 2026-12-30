"""Shared game discovery for tools that must avoid writing inside the installation."""
import os
from pathlib import Path


def game_directory():
    """Prefer an explicit game path, otherwise check common Windows install locations."""
    if os.getenv('TDLAB_GAME'):
        return Path(os.environ['TDLAB_GAME']).expanduser()
    drive = Path(os.environ.get('SystemDrive') or Path.home().drive or '/') / '/'
    games = drive / 'Games' / 'GTA San Andreas'
    candidates = [games]
    for key in ('ProgramFiles(x86)', 'ProgramFiles'):
        if os.getenv(key):
            candidates.append(Path(os.environ[key]) / 'Rockstar Games' / 'GTA San Andreas')
    return next((d for d in candidates if (d / 'gta_sa.exe').is_file() and (d / 'samp.dll').is_file()), games)
