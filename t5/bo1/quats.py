"""Xbox 360 quaternion packing, as the console XAnim format stores rotations (after OpenAssetTools' XenonQuaternion).

48-bit: the largest component is dropped; the other three are 15-bit ratios to it, then its index and sign.
"""


def _ratio(value, bits):
    """Rounded to nearest (ties to even): this matches the stock console data best, within one step otherwise."""
    sign = 1 << (bits - 1)
    q = round(max(-1.0, min(1.0, value)) * (sign - 1))
    return max(-sign, min(sign - 1, q)) & ((1 << bits) - 1)


def pack48(q):
    """q: four int16 components (x, y, z, w). Returns three int16 words."""
    d = max(range(4), key=lambda i: (abs(q[i]), -i))
    dropped = float(q[d])
    if dropped == 0: return (0, 0, 0)
    p = (_ratio((q[(d+1) & 3]) / dropped, 15) | _ratio((q[(d+2) & 3]) / dropped, 15) << 15 | _ratio((q[(d+3) & 3]) / dropped, 15) << 30
         | ((3 - d) & 3) << 45 | (dropped < 0) << 47)
    w = (p >> 32 & 0xffff, p >> 16 & 0xffff, p & 0xffff)
    return tuple(v - 0x10000 if v & 0x8000 else v for v in w)


def pack16(q):
    """q: two int16 components of a half quat (z, w). Returns one int16 word: a 14-bit ratio, which one is largest, sign."""
    d = 0 if abs(q[0]) > abs(q[1]) else 1
    dropped = float(q[d])
    if dropped == 0: return 0
    w = _ratio(q[1-d] / dropped, 14) | (0x4000 if d == 0 else 0) | (0x8000 if dropped < 0 else 0)
    return w - 0x10000 if w & 0x8000 else w
