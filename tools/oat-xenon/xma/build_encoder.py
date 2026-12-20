#!/usr/bin/env python3
"""Make the XMA1 (resident sample) or XMA2 (stream) encoder from a local Xbox 360 SDK.

The SDK's xmaencoder.lib can't be given away, so it is joined to our precompiled part on the user's machine.
No compiler is needed. prebuilt/*.obj come from encode_xma.cpp and startup.cpp:
  cl /c /O2 /GS- /GR- /Zl /std:c++17 /DWAW_XDK_ABI [/DWAW_XMA2_STREAM] encode_xma.cpp
"""
import argparse, os
from pathlib import Path
from link import link

HERE = Path(__file__).resolve().parent
LIBRARY = 'lib/x64/vs2010/xmaencoder.lib'
IMPORTS = {
    'kernel32': '''WriteFile GetLastError SetFilePointer CloseHandle ReadFile CreateFileW
        CreateFileA OutputDebugStringA QueryPerformanceFrequency GetVersionExA QueryPerformanceCounter
        GetProcessTimes GetCurrentProcess WaitForSingleObject SetEvent SetThreadPriority
        GetThreadPriority GetCurrentThread CreateThread CreateEventA GetSystemInfo ExitProcess __chkstk''',
    'advapi32': 'RegCloseKey RegQueryValueExA RegOpenKeyA SystemFunction036',
    'msvcrt': '''??2@YAPEAX_K@Z ??3@YAXPEAX@Z free memcpy memset _wremove _wtempnam malloc
        _vsnprintf memcmp sprintf _purecall realloc printf fprintf __iob_func ceilf floor ceil sqrt cos sin
        __C_specific_handler atan pow memmove exp log10 atan2 log fflush sscanf fclose fopen vfprintf''',
}


def build(sdk, out, stream=False):
    parts = [HERE/'prebuilt'/(n + '.obj') for n in ('startup', 'encode2' if stream else 'encode1')]
    temp = Path(str(out) + '.tmp')
    link(parts, (Path(sdk)/LIBRARY).read_bytes(), {d: s.split() for d, s in IMPORTS.items()}, temp)
    os.replace(temp, out)


if __name__ == '__main__':
    cli = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    cli.add_argument('sdk', type=Path)
    cli.add_argument('output', type=Path)
    cli.add_argument('--stream', action='store_true', help='XMA2 streams instead of XMA1 samples')
    args = cli.parse_args()
    build(args.sdk, args.output, args.stream)
