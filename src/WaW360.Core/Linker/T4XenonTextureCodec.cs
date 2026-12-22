using System.Buffers.Binary;
using System.Numerics;

namespace WaW360.Core.Linker;

/// <summary>Encode logical levels in descending size, six faces per level for cubes.</summary>
internal static class T4XenonTextureCodec
{
    internal const uint Dxt1 = 0x1a200152, Dxt3 = 0x1a200153, Dxt5 = 0x1a200154, Dxn = 0x1a200171;
    internal const uint L8 = 0x28000102, Argb = 0x18280186, Xrgb = 0x28280186;
    // Black Ops lightmaps: 5_6_5 and 16_16, as the stock console maps store them.
    internal const uint R5G6B5 = 0x28280144, G16R16 = 0x2d200199;
    internal sealed record Encoded(byte[] Texture, byte[] Pixels, int BaseSize);
    private static int Align(int n, int alignment) => checked(n + alignment - 1) & -alignment;

    internal static Encoded Encode(ReadOnlySpan<byte> source, int width, int height, uint format,
        int levels, bool cube)
    {
        int faces = cube ? 6 : 1;
        if (!BitOperations.IsPow2(width) || !BitOperations.IsPow2(height) ||
            width > 8192 || height > 8192 || (cube && width != height) ||
            levels != 1 && levels != BitOperations.Log2((uint)Math.Max(width, height)) + 1)
            throw new InvalidDataException($"Invalid texture {width}x{height} with {levels} levels.");
        var (edge, bytes, swizzle) = format switch
        {
            Dxt1 => (4, 8, 0xd10u),
            Dxt3 or Dxt5 or Dxn => (4, 16, 0xd10u),
            Argb => (1, 4, 0xc14u),
            Xrgb => (1, 4, 0x1414u),
            L8 => (1, 1, 0x1400u),
            R5G6B5 => (1, 2, 0x1414u),
            G16R16 => (1, 4, 0x1690u),
            _ => throw new InvalidDataException($"Unknown Xenos image format 0x{format:X8}.")
        };
        int firstPacked = levels == 1 ? levels :
            Math.Max(0, BitOperations.Log2((uint)Math.Min(width, height)) - 4);
        int Stride(int level) => Align(Math.Max(1, (width >> level) / edge), 32);
        int Rows(int level) => Align(Math.Max(1, (height >> level) / edge), 32);
        int Size(int level) => Align(checked(Stride(level) * Rows(level) * bytes), 4096);

        // Each non-packed face starts on its own 4 KiB page. The final
        // mip levels share one macro-tiled region per face.
        int baseSize = checked(Size(0) * faces);
        int total = baseSize;
        for (int i = 1; i < levels && i <= firstPacked; i++)
            total = checked(total + Size(i) * faces);
        if (total > 128 << 20)
            throw new InvalidDataException("Texture exceeds the supported allocation.");
        var pixels = new byte[total];
        int input = 0, start = 0;
        for (int i = 0; i < levels; i++)
        {
            if (i > 0 && i <= firstPacked)
                start += Size(i - 1) * faces;
            int region = Math.Min(i, firstPacked);
            int stride = Stride(region), size = Size(region);
            int nx = Math.Max(1, (width >> i) / edge), ny = Math.Max(1, (height >> i) / edge);
            int x0 = 0, y0 = 0;
            if (i >= firstPacked)
            {
                int tail = i - firstPacked;
                if (tail < 3)
                    x0 = (16 >> tail) / edge;
                else
                    y0 = (Math.Max(width, height) >> (i - 2)) / edge;
                if (width > height)
                    (x0, y0) = (y0, x0);
            }
            if (x0 + nx > stride || y0 + ny > Rows(region))
                throw new InvalidDataException("Packed mip exceeds the allocated tile.");
            for (int face = 0; face < faces; face++)
            {
                if (source.Length - input < nx * ny * bytes)
                    throw new InvalidDataException($"Short image at level {i}, face {face}.");
                Span<byte> tile = pixels.AsSpan(start + face * size, size);
                for (int y = 0; y < ny; y++)
                for (int x = 0; x < nx; x++)
                {
                    int at = T4XboxImageCodec.TiledOffset(x0 + x, y0 + y, stride, bytes) * bytes;
                    source.Slice(input, bytes).CopyTo(tile.Slice(at, bytes));
                    input += bytes;
                }
            }
        }
        if (input != source.Length)
            throw new InvalidDataException($"Extra linear texture bytes ({source.Length - input}).");
        switch ((format >> 6) & 3)
        {
            case 0:
                break;
            case 1:
                for (int i = 0; i < total; i += 2)
                    (pixels[i], pixels[i+1]) = (pixels[i+1], pixels[i]);
                break;
            case 2:
                for (int i = 0; i < total; i += 4)
                    BinaryPrimitives.WriteUInt32BigEndian(pixels.AsSpan(i),
                        BinaryPrimitives.ReadUInt32LittleEndian(pixels.AsSpan(i)));
                break;
            default:
                throw new InvalidDataException("Unsupported GPU byte order.");
        }

        // GfxImage is big endian, but the GPU fetch data is a little-endian
        // array of register words. Texture addresses are relative page numbers.
        var header = new byte[52];
        void Word(int index, uint value) => BinaryPrimitives.WriteUInt32LittleEndian(header.AsSpan(4 * index), value);
        Word(0, 3);
        Word(1, 1);
        Word(5, 0xffff0000);
        Word(6, 0xffff0000);
        Word(7, 0x80000002u | (uint)(Stride(0) * edge / 32) << 22);
        Word(8, format & 255);
        Word(9, (uint)(width - 1) | (uint)(height - 1) << 13 | (uint)(faces - 1) << 26);
        Word(10, swizzle);
        Word(11, (uint)(levels - 1) << 6);
        Word(12, (cube ? 0x600u : 0x200u) | (levels > 1 ? 0x800u : 0u) |
            (total > baseSize ? (uint)baseSize : 0u));
        return new(header, pixels, baseSize);
    }
}
