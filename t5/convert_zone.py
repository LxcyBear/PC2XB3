#!/usr/bin/env python3
"""Runs bo1.build from its file path, as the packaged program runs its tools."""
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from bo1.build import main

if __name__ == '__main__': main(sys.argv[1:])
