"""Minimal XDVDFS (Xbox 360 disc) reader: list or extract files from an ISO."""
import struct, sys, os
MAGIC = b'MICROSOFT*XBOX*MEDIA'
def find_base(f):
    for off in (0, 0xFD90000, 0x2080000, 0x18300000):
        f.seek(off + 0x10000)
        if f.read(20) == MAGIC: return off
    raise SystemExit('no XDVDFS volume found')
def walk(f, base, sector, size, path=''):
    f.seek(base + sector * 2048); data = f.read(size)
    seen = set(); stack = [0]
    while stack:
        o = stack.pop()
        if o in seen or o * 4 + 14 > len(data): continue
        seen.add(o); e = o * 4
        left, right, start, length, attr, nlen = struct.unpack_from('<HHIIBB', data, e)
        if left == 0xFFFF: continue
        name = data[e + 14:e + 14 + nlen].decode('latin1')
        if left: stack.append(left)
        if right: stack.append(right)
        p = path + '/' + name
        if attr & 0x10: yield from walk(f, base, start, length, p)
        else: yield p, base + start * 2048, length
if __name__ == '__main__':
    iso, cmd = sys.argv[1], sys.argv[2]
    with open(iso, 'rb') as f:
        base = find_base(f); f.seek(base + 0x10000 + 20)
        root, rsize = struct.unpack('<II', f.read(8))
        files = sorted(walk(f, base, root, rsize))
        if cmd == 'list':
            for p, o, n in files: print(f'{n:>12} {p}')
        else:
            out, pats = sys.argv[3], sys.argv[4:]
            for p, o, n in files:
                if pats and not any(x.lower() in p.lower() for x in pats): continue
                dst = os.path.join(out, p.lstrip('/')); os.makedirs(os.path.dirname(dst), exist_ok=True)
                f.seek(o); left = n
                with open(dst, 'wb') as w:
                    while left:
                        b = f.read(min(left, 1 << 24)); w.write(b); left -= len(b)
                print('extracted', p, n)
