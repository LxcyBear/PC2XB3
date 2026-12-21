using System.Text;
using WaW360.Core.FastFiles;

// Contiguous PC XAnimParts records in, Xbox records out. Script string n is names[n].
using var input = new BinaryReader(Console.OpenStandardInput());
using var output = new BinaryWriter(Console.OpenStandardOutput());
while (true)
{
    // The converter closes the input when it is done or has stopped: end quietly, not with a stack trace that hides its error.
    int count;
    try { count = input.ReadInt32(); } catch (EndOfStreamException) { break; }
    if (count == 0) break;
    var names = new string[input.ReadInt32()];
    for (int i = 0; i < names.Length; i++) names[i] = Encoding.Latin1.GetString(input.ReadBytes(input.ReadInt32()));
    var pc = input.ReadBytes(count);
    byte[] result;
    try { result = T4XboxXAnimAssetConverter.ConvertInlinePcAsset(pc, 0, i => names[i]).Bytes; }
    catch (InvalidDataException e) { var m = Encoding.UTF8.GetBytes(e.Message); output.Write(-m.Length); output.Write(m); output.Flush(); continue; }
    output.Write(result.Length);
    output.Write(result);
    output.Flush();
}
