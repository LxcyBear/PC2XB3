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


# encode2.obj passes its XMA2 block size, 4 KB, as a stack argument: mov dword ptr [rsp+20h], 4
BLOCK_ARGUMENT = bytes.fromhex('c7442420')


def build(sdk, out, stream=False, block_kb=4):
    parts = [HERE/'prebuilt'/(n + '.obj') for n in ('startup', 'encode2' if stream else 'encode1')]
    if block_kb != 4:       # Black Ops has 8 KB blocks
        code, old = parts[1].read_bytes(), BLOCK_ARGUMENT + (4).to_bytes(4, 'little')
        if not stream or code.count(old) != 1: raise SystemExit('the block size can only be set for --stream')
        parts[1] = Path(str(out) + '.obj'); parts[1].write_bytes(code.replace(old, BLOCK_ARGUMENT + block_kb.to_bytes(4, 'little')))
    temp = Path(str(out) + '.tmp')
    link(parts, (Path(sdk)/LIBRARY).read_bytes(), {d: s.split() for d, s in IMPORTS.items()}, temp)
    os.replace(temp, out)
    if block_kb != 4: parts[1].unlink()


if __name__ == '__main__':
    cli = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    cli.add_argument('sdk', type=Path)
    cli.add_argument('output', type=Path)
    cli.add_argument('--stream', action='store_true', help='XMA2 streams instead of XMA1 samples')
    cli.add_argument('--block-kb', type=int, default=4, help='XMA2 block size')
    args = cli.parse_args()
    build(args.sdk, args.output, args.stream, args.block_kb)
