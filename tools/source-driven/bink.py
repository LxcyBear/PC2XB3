"""A still picture as a Bink video, the format of the game's loading screens (<map>_load.bik).

The retail zombie maps do the same: a 1280x720 video of two frames. Only the simplest parts of the format are
used here: a flat or an uncompressed block for every 8x8 pixels, then a frame that repeats the first one.
"""
import struct

SKIP, FILL, RAW = 0, 6, 9
SWAP = bytes((b >> 4 | b << 4) & 255 for b in range(256))       # each value is two codes, high half first


class Bits:
    """Least significant bit first."""
    def __init__(self): self.out = bytearray(); self.value = self.count = 0
    def put(self, value, count):
        self.value |= value << self.count; self.count += count
        if self.count >= 1 << 15:
            n = self.count >> 3; self.out += (self.value & (1 << 8*n) - 1).to_bytes(n, 'little')
            self.value >>= 8*n; self.count -= 8*n
    def align(self):
        self.put(0, -(8*len(self.out) + self.count) % 32)
        self.out += self.value.to_bytes(self.count + 7 >> 3, 'little'); self.value = self.count = 0


def plane(bits, width, rows):
    """rows: for every row of blocks, its 64-byte blocks, or None for a row that repeats the last frame."""
    across = (width + 7) // 8
    length = lambda n: (n + 511).bit_length()
    kinds, colours = length(width >> 3), length(across*64)
    # The plain code tree everywhere: block types, sub types, 16 + 1 for colours, patterns, x, y and runs.
    bits.put(0, 4*(2 + 17 + 3 + 1))
    for n, blocks in enumerate(rows):
        bits.put(across, kinds)
        if blocks is None: bits.put(1 | SKIP << 1, 5); values = b''
        else:
            bits.put(0, 1); values = bytearray()
            for b in blocks:
                flat = b.count(b[0]) == 64
                bits.put(FILL if flat else RAW, 4); values += b[:1] if flat else b
        unused = lambda *sizes: [bits.put(0, s) for s in sizes] if n == 0 else None      # a count of zero closes a list
        unused(length(width >> 4))
        if values: bits.put(len(values), colours); bits.put(0, 1); bits.put(int.from_bytes(values.translate(SWAP), 'little'), 8*len(values))
        else: unused(colours)
        unused(length(across << 3), kinds, kinds, kinds, kinds, length(across*48))
    bits.align()


def blocks(data, width, height):
    for y in range(0, height, 8):
        lines = [data[width*i:width*(i+1)] for i in range(y, y+8)]
        yield [b''.join(l[x:x+8] for l in lines) for x in range(0, width, 8)]


def still(image, width=1280, height=720):
    from PIL import Image
    y, cb, cr = image.convert('RGB').resize((width, height), Image.Resampling.LANCZOS).convert('YCbCr').split()
    # Video range, and half resolution for the two colour planes.
    y = y.point([round(16 + v*219/255) for v in range(256)])
    half = [c.point([round(128 + (v-128)*224/255) for v in range(256)]).resize((width//2, height//2), Image.Resampling.BOX) for c in (cr, cb)]
    packets = []
    for first in (True, False):
        bits = Bits(); bits.put(0, 32); start = 0
        for p in (y, *half):
            w, h = p.size
            plane(bits, w, blocks(p.tobytes(), w, h) if first else [None]*(h//8))
            start = start or len(bits.out)
        struct.pack_into('<I', bits.out, 0, start); packets.append(bytes(bits.out))
    at = 44 + 4*(len(packets)+1); table = [at | 1]
    for p in packets: table.append(table[-1] + len(p) & ~1)
    head = struct.pack('<4s10I', b'BIKi', table[-1]-8, len(packets), max(map(len, packets)), len(packets), width, height, 15, 1, 0, 0)
    return head + struct.pack(f'<{len(table)}I', *table) + b''.join(packets)
