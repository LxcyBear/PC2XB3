// T5Zone: read and write Call of Duty: Black Ops (T5) Xbox 360 zone files.
//
// Layout: "IWff0100" (signed) or "IWffu100" (unsigned), version 473, flags, "PHEEBs71", 4 zero bytes,
// the zone name (32 bytes), a 256-byte RSA signature (zero when unsigned), then blocks of
// [big-endian size][data]. Blocks go to four streams in turn. Each block is Salsa20-encrypted raw deflate.
// A stream's IV comes from a 4000-byte table (50 slots of 20 bytes per stream) seeded with the zone name; after each block the SHA-1 of the
// decrypted block is XORed into the stream's next slot of that table.
using System;
using System.Buffers.Binary;
using System.IO;
using System.IO.Compression;
using System.Security.Cryptography;
using System.Text;

static class Salsa20
{
    static uint R(uint v, int c) => (v << c) | (v >> (32 - c));
    public static void Crypt(byte[] key, ReadOnlySpan<byte> iv, Span<byte> data)
    {
        Span<uint> s = stackalloc uint[16], x = stackalloc uint[16];
        Span<byte> ks = stackalloc byte[64];
        var c = Encoding.ASCII.GetBytes("expand 32-byte k");
        uint U(byte[] b, int o) => BinaryPrimitives.ReadUInt32LittleEndian(b.AsSpan(o));
        s[0] = U(c, 0); s[5] = U(c, 4); s[10] = U(c, 8); s[15] = U(c, 12);
        for (int i = 0; i < 4; i++) { s[1 + i] = U(key, i * 4); s[11 + i] = U(key, 16 + i * 4); }
        s[6] = BinaryPrimitives.ReadUInt32LittleEndian(iv); s[7] = BinaryPrimitives.ReadUInt32LittleEndian(iv[4..]);
        ulong ctr = 0;
        for (int pos = 0; pos < data.Length; pos += 64, ctr++)
        {
            s[8] = (uint)ctr; s[9] = (uint)(ctr >> 32); s.CopyTo(x);
            for (int r = 0; r < 10; r++)
            {
                x[4] ^= R(x[0] + x[12], 7); x[8] ^= R(x[4] + x[0], 9); x[12] ^= R(x[8] + x[4], 13); x[0] ^= R(x[12] + x[8], 18);
                x[9] ^= R(x[5] + x[1], 7); x[13] ^= R(x[9] + x[5], 9); x[1] ^= R(x[13] + x[9], 13); x[5] ^= R(x[1] + x[13], 18);
                x[14] ^= R(x[10] + x[6], 7); x[2] ^= R(x[14] + x[10], 9); x[6] ^= R(x[2] + x[14], 13); x[10] ^= R(x[6] + x[2], 18);
                x[3] ^= R(x[15] + x[11], 7); x[7] ^= R(x[3] + x[15], 9); x[11] ^= R(x[7] + x[3], 13); x[15] ^= R(x[11] + x[7], 18);
                x[1] ^= R(x[0] + x[3], 7); x[2] ^= R(x[1] + x[0], 9); x[3] ^= R(x[2] + x[1], 13); x[0] ^= R(x[3] + x[2], 18);
                x[6] ^= R(x[5] + x[4], 7); x[7] ^= R(x[6] + x[5], 9); x[4] ^= R(x[7] + x[6], 13); x[5] ^= R(x[4] + x[7], 18);
                x[11] ^= R(x[10] + x[9], 7); x[8] ^= R(x[11] + x[10], 9); x[9] ^= R(x[8] + x[11], 13); x[10] ^= R(x[9] + x[8], 18);
                x[12] ^= R(x[15] + x[14], 7); x[13] ^= R(x[12] + x[15], 9); x[14] ^= R(x[13] + x[12], 13); x[15] ^= R(x[14] + x[13], 18);
            }
            for (int i = 0; i < 16; i++) BinaryPrimitives.WriteUInt32LittleEndian(ks[(i * 4)..], x[i] + s[i]);
            int n = Math.Min(64, data.Length - pos);
            for (int i = 0; i < n; i++) data[pos + i] ^= ks[i];
        }
    }
}

class IvTable
{
    const int Streams = 4, Hash = 20;
    static readonly int Slots = int.Parse(Environment.GetEnvironmentVariable("T5_SLOTS") ?? "50"), Size = Streams * Slots * Hash;
    readonly byte[] table = new byte[Size];
    readonly int[] counter = new int[Streams];
    public IvTable(string name)
    {
        for (int i = 0; i < Size; i += 4) { byte ch = (byte)name[(i / 4) % name.Length]; table[i] = table[i + 1] = table[i + 2] = table[i + 3] = ch; }
    }
    int Slot(int stream) => (counter[stream] * Streams * Hash) % Size + stream * Hash;
    public ReadOnlySpan<byte> Iv(int stream) => table.AsSpan(Slot(stream), 8);
    public void Advance(int stream, ReadOnlySpan<byte> decrypted)
    {
        var h = SHA1.HashData(decrypted);
        counter[stream]++;
        int o = Slot(stream);
        for (int i = 0; i < Hash; i++) table[o + i] ^= h[i];
    }
}

static class Program
{
    // The game's zone key is not part of this source. Put it, as 64 hex digits, in the T5_ZONE_KEY environment
    // variable or in t5-zone-key.txt next to the program or in the current folder.
    static byte[] key;
    public static byte[] Key => key ??= LoadKey();
    static byte[] LoadKey()
    {
        string text = Environment.GetEnvironmentVariable("T5_ZONE_KEY");
        foreach (var dir in new[] { AppContext.BaseDirectory, Environment.CurrentDirectory })
        {
            if (text != null) break;
            var f = Path.Combine(dir, "t5-zone-key.txt");
            if (File.Exists(f)) text = File.ReadAllText(f);
        }
        if (text == null) throw new InvalidOperationException("No Black Ops zone key: set T5_ZONE_KEY or make t5-zone-key.txt");
        var k = Convert.FromHexString(text.Trim());
        if (k.Length != 32) throw new InvalidOperationException("The Black Ops zone key must be 32 bytes (64 hex digits)");
        return k;
    }
    const int HeaderSize = 0x13C;

    // The game reads a zone through a ring buffer of 0x60000 bytes. When the four bytes of a block's size would cross
    // its end, the game skips what is left and reads the size at the start of the buffer.
    const int Ring = 0x60000;
    static int SkipToSize(long pos) => Ring - pos % Ring < 4 ? (int)(Ring - pos % Ring) : 0;

    static int Main(string[] args)
    {
        if (args.Length == 3 && args[0] == "decode") return Decode(args[1], args[2]);
        if (args.Length == 2 && args[0] == "blocks") return Decode(args[1], null);
        if (args.Length >= 3 && args[0] == "encode") return Encode(args[1], args[2], args.Length > 3 ? args[3] : null);
        Console.Error.WriteLine("T5Zone decode <in.ff> <out.zone>\nT5Zone blocks <in.ff>\nT5Zone encode <in.zone> <out.ff> [zone name]");
        return 2;
    }

    static int Decode(string input, string output)
    {
        var d = File.ReadAllBytes(input);
        string magic = Encoding.ASCII.GetString(d, 0, 8);
        if (magic != "IWff0100" && magic != "IWffu100" || Encoding.ASCII.GetString(d, 16, 8) != "PHEEBs71")
            throw new InvalidDataException("not a Black Ops Xbox 360 zone");
        string name = Encoding.ASCII.GetString(d, 28, 32).TrimEnd('\0');
        var iv = new IvTable(name);
        using var o = output == null ? Stream.Null : File.Create(output);
        int pos = HeaderSize, block = 0;
        long total = 0;
        while ((pos += SkipToSize(pos)) + 4 <= d.Length)
        {
            int n = BinaryPrimitives.ReadInt32BigEndian(d.AsSpan(pos));
            if (n == 0) break;
            int s = block % 4;
            var data = d.AsSpan(pos + 4, n).ToArray();
            Salsa20.Crypt(Key, iv.Iv(s), data);
            iv.Advance(s, data);
            try {
            using (var z = new DeflateStream(new MemoryStream(data), CompressionMode.Decompress))
            {
                var ms = new MemoryStream(); z.CopyTo(ms); total += ms.Length; ms.Position = 0; ms.CopyTo(o);
                if (output == null) Console.WriteLine($"{block} {ms.Length} {total} {n} {DeflateBlocks(data)}");   // blocks: sizes, running total, compressed size, deflate block types
            }
            } catch (InvalidDataException) { Console.WriteLine($"block {block} (stream {block % 4}) at 0x{pos:x} does not inflate"); return 1; }
            pos += 4 + n; block++;
        }
        Console.WriteLine($"{name}: {magic}, flags {BinaryPrimitives.ReadUInt32BigEndian(d.AsSpan(12))}, {block} blocks, {total} bytes, {d.Length - pos} bytes after the last block");
        return 0;
    }

    // The types of the raw deflate blocks in a stream, in order: S stored, F fixed Huffman, D dynamic Huffman.
    static string DeflateBlocks(byte[] data)
    {
        var sb = new StringBuilder(); long bit = 0;
        int Bits(int n) { int v = 0; for (int i = 0; i < n; i++, bit++) v |= ((data[bit >> 3] >> (int)(bit & 7)) & 1) << i; return v; }
        try {
            while (true)
            {
                int final = Bits(1), type = Bits(2);
                sb.Append("SFD?"[type]);
                if (type != 0 || final == 1) break;     // only stored blocks are cheap to skip; stop at the first other one
                bit = (bit + 7) & ~7L; int len = data[bit >> 3] | data[(bit >> 3) + 1] << 8; bit += 32 + 8L * len;
            }
        } catch (IndexOutOfRangeException) { sb.Append('!'); }
        return sb.ToString();
    }

    // Writes an unsigned zone the way Wonderland's maps are written: the 36-byte zone header in the first block,
    // then the rest in pieces of 0xBFC0 bytes (the size the stock zones use), each its own raw deflate stream.
    const int Piece = 0xBFC0, ZoneHeader = 36, MaxCompressed = 0xBD00;
    static int Encode(string input, string output, string name)
    {
        var zone = File.ReadAllBytes(input);
        name ??= Path.GetFileNameWithoutExtension(input);
        if (name.Length > 31) throw new ArgumentException("zone name longer than 31 characters");
        if (BinaryPrimitives.ReadUInt32BigEndian(zone) + ZoneHeader != zone.Length)
            Console.Error.WriteLine("warning: the zone header's size does not match the file");
        var iv = new IvTable(name);
        using var o = File.Create(output);
        var head = new byte[HeaderSize];
        Encoding.ASCII.GetBytes("IWffu100").CopyTo(head, 0);
        BinaryPrimitives.WriteUInt32BigEndian(head.AsSpan(8), 473);
        BinaryPrimitives.WriteUInt32BigEndian(head.AsSpan(12), 1);
        Encoding.ASCII.GetBytes("PHEEBs71").CopyTo(head, 16);
        Encoding.ASCII.GetBytes(name).CopyTo(head, 28);
        o.Write(head);
        int block = 0;
        var size = new byte[4];
        for (int pos = 0; pos < zone.Length; block++)
        {
            int n = block == 0 ? ZoneHeader : Math.Min(Piece, zone.Length - pos);
            byte[] data;
            while (true)
            {
                var ms = new MemoryStream();
                using (var z = new DeflateStream(ms, CompressionLevel.Optimal, true)) z.Write(zone, pos, n);
                data = ms.ToArray();
                // The console decrypts each block into a fixed buffer at the very end of the executable's memory
                // (it ends at 0x84150000): a compressed block of about 48,576 bytes or more runs past it. Stock
                // blocks stay under 48,540. A piece that compresses badly (texture pixels) is made smaller instead.
                if (data.Length <= MaxCompressed || n <= 0x1000) break;
                n -= 0x1000;
            }
            int s = block % 4;
            var plain = (byte[])data.Clone();
            Salsa20.Crypt(Key, iv.Iv(s), data);
            iv.Advance(s, plain);
            BinaryPrimitives.WriteInt32BigEndian(size, data.Length);
            o.Write(new byte[SkipToSize(o.Position)]);
            o.Write(size); o.Write(data);
            pos += n;
        }
        o.Write(new byte[SkipToSize(o.Position) + 4]);          // end marker
        // The reader fetches one more block for each stream after the last one, and must find a zero length there:
        // like stock, end with 64 zero bytes, then pad to 32. With fewer it reads stale buffer data as lengths.
        o.Write(new byte[64]);
        o.Write(new byte[(int)(-o.Position & 0x1F)]);
        Console.WriteLine($"{name}: {block} blocks, {o.Position} bytes");
        return 0;
    }
}
