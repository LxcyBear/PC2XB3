using WaW360.Core.Linker;

// Length-prefixed linear images in, tiled texture descriptors and levels out.
using var input = new BinaryReader(Console.OpenStandardInput());
using var output = new BinaryWriter(Console.OpenStandardOutput());
while (true)
{
    // The converter closes the input when it is done or has stopped: end quietly, not with a stack trace that hides its error.
    int count;
    try { count = input.ReadInt32(); } catch (EndOfStreamException) { break; }
    if (count == 0) break;
    if (count < 0 || count > (128 << 20)) throw new InvalidDataException();
    int w = input.ReadInt32(), h = input.ReadInt32();
    uint format = input.ReadUInt32();
    int levels = input.ReadInt32();
    bool cube = input.ReadBoolean();
    var encoded = T4XenonTextureCodec.Encode(input.ReadBytes(count), w, h, format, levels, cube);
    output.Write(encoded.BaseSize);
    output.Write(encoded.Texture.Length);
    output.Write(encoded.Pixels.Length);
    output.Write(encoded.Texture);
    output.Write(encoded.Pixels);
    output.Flush();
}
