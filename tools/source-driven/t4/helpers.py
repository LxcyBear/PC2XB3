"""Where the .NET helpers are: ready-made in bin/ of a release, or built by setup from source."""
import os
from pathlib import Path

ROOT=Path(__file__).resolve().parents[3]
def helper(name):
    ready=ROOT/'bin'/(name+('.exe' if os.name=='nt' else ''))
    return ready if ready.exists() else ROOT/f'tools/source-driven/{name}/bin/Release/net8.0/{name}.dll'
