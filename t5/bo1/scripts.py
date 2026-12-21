"""Script (GSC/CSC) text as the console versions ship it: no comments, indentation or blank lines, Unix line ends.

The console has less memory for raw files; the stock Xbox 360 scripts are the PC ones stripped this way.
"""
import struct
import zlib


def strip(text: bytes) -> bytes:
    out = []
    i, n = 0, len(text)
    line = bytearray()
    def end_line():
        s = bytes(line).strip(b' \t\r')
        if s: out.append(s)
        line.clear()
    while i < n:
        c = text[i]
        if c == 0x22:                                  # "string", which may hold // or /*
            j = i + 1
            while j < n and text[j] != 0x22:
                j += 2 if text[j] == 0x5c else 1
            line += text[i:j+1]; i = j + 1
        elif text.startswith(b'//', i):
            while i < n and text[i] != 0x0a: i += 1
        elif text.startswith(b'/#', i):                # developer block: only runs with developer on
            j = text.find(b'#/', i + 2)
            j = n if j < 0 else j + 2
            if b'\n' in text[i:j]: end_line()
            i = j
        elif text.startswith(b'/*', i):
            j = text.find(b'*/', i + 2)
            j = n if j < 0 else j + 2
            # keep line structure: a block comment spanning lines ends the current line
            if b'\n' in text[i:j]: end_line()
            i = j
        elif c == 0x0a:
            end_line(); i += 1
        elif c in (0x20, 0x09):                        # runs of blanks become one space
            if line and line[-1] != 0x20: line.append(0x20)
            i += 1
        else:
            line.append(c); i += 1
    end_line()
    return b'\n'.join(out) + (b'\n' if out else b'')


def pack(text: bytes) -> bytes:
    """A compressed raw file body in console byte order: sizes, zlib data, terminating zero."""
    z = zlib.compress(text, 9)
    return struct.pack('>II', len(text), len(z)) + z + b'\0'
