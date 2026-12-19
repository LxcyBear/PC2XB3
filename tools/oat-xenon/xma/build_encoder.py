#!/usr/bin/env python3
"""Build the offline XMA1 or streaming XMA2 worker using a local Xbox 360 SDK, without copying SDK code."""
import argparse
from pathlib import Path
import os
import shutil
import subprocess
import tempfile

HERE = Path(__file__).resolve().parent
IMPORTS = {
    'kernel32': '''WriteFile GetLastError SetFilePointer CloseHandle ReadFile CreateFileW
        CreateFileA OutputDebugStringA QueryPerformanceFrequency GetVersionExA QueryPerformanceCounter
        GetProcessTimes GetCurrentProcess WaitForSingleObject SetEvent SetThreadPriority
        GetThreadPriority GetCurrentThread CreateThread CreateEventA GetSystemInfo ExitProcess __chkstk''',
    'advapi32': 'RegCloseKey RegQueryValueExA RegOpenKeyA SystemFunction036',
    'msvcr100': '''??2@YAPEAX_K@Z ??3@YAXPEAX@Z free memcpy memset _wremove _wtempnam malloc
        _vsnprintf memcmp sprintf _purecall realloc printf fprintf __iob_func ceilf floor ceil sqrt cos sin
        __C_specific_handler atan pow memmove exp log10 atan2 log fflush sscanf fclose fopen vfprintf''',
}

# When only the XDK is installed, use the Wine CRT and the MS x64 ABI.
# This worker handles file/encoder failures via return codes. Fail closed
# if the library raises a structured exception or a stack guard is violated.
STARTUP = r'''
extern int main();
extern "C" {
    __declspec(dllimport) __declspec(noreturn) void ExitProcess(unsigned);
    __declspec(dllimport) unsigned char SystemFunction036(void*, unsigned);
    int _fltused = 0x9875;
    unsigned long long __security_cookie;
    void __security_check_cookie(unsigned long long value) {
        if (__security_cookie != value) ExitProcess(0xc0000409u);
    }
    void __GSHandlerCheck() { ExitProcess(0xc0000409u); }
    void startup() {
        if (!SystemFunction036(&__security_cookie, sizeof(__security_cookie))) ExitProcess(99);
        __security_cookie &= 0xffffffffffffull;
        if (!__security_cookie) ExitProcess(99);
        ExitProcess(main());
    }
}
'''

def run(work, *args):
    subprocess.run(list(args), cwd=work, check=True)


def build(sdk, out, stream=False):
    lib = sdk / 'lib/x64/vs2010/xmaencoder.lib'
    if not lib.is_file():
        raise FileNotFoundError(lib)
    if out.exists() or out.is_symlink():
        raise FileExistsError(out)
    with tempfile.TemporaryDirectory(dir=out.parent) as temp:
        work = Path(temp)
        if os.name == 'nt':
            run(work, 'cl', '/nologo', '/O2', '/EHsc', '/MT', '/std:c++17', *(['/DWAW_XMA2_STREAM'] if stream else []),
                '/I' + str(sdk / 'include/win32'), HERE / 'encode_xma.cpp',
                '/Fe:worker.exe', lib, 'advapi32.lib', '/link', '/OPT:REF')
        else:
            dlltool = next((tool for suffix in ['', '-22', '-21', '-20', '-19', '-18']
                            if (tool := shutil.which('llvm-dlltool' + suffix))), None)
            if not dlltool:
                raise RuntimeError('llvm-dlltool is required')
            for dll, symbols in IMPORTS.items():
                (work / (dll + '.def')).write_text('LIBRARY ' + dll + '.dll\nEXPORTS\n' +
                                                    '\n'.join(symbols.split()) + '\n')
                run(work, dlltool, '-m', 'i386:x86-64', '-d', dll + '.def', '-l', dll + '.lib')
            (work / 'startup.cpp').write_text(STARTUP)
            for path in [HERE / 'encode_xma.cpp', work / 'startup.cpp']:
                run(work, 'clang++', '--target=x86_64-pc-windows-msvc', '-DWAW_XDK_ABI',
                    *(['-DWAW_XMA2_STREAM'] if stream else []), '-std=c++17', '-O2', '-fno-exceptions', '-fno-rtti', '-c', path,
                    '-o', path.stem + '.obj')
            run(work, 'lld-link', '/nodefaultlib', '/entry:startup', '/subsystem:console',
                '/opt:ref', '/Brepro', '/out:worker.exe', 'startup.obj', 'encode_xma.obj', lib,
                *(dll + '.lib' for dll in IMPORTS))
        (work / 'worker.exe').rename(out)


if __name__ == '__main__':
    cli = argparse.ArgumentParser()
    cli.add_argument('sdk', type=Path)
    cli.add_argument('output', type=Path)
    cli.add_argument('--stream', action='store_true', help='Encode unlooped XMA2 streams')
    args = cli.parse_args()
    build(args.sdk.resolve(), args.output.absolute(), args.stream)
