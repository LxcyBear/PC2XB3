# Black Ops (T5) support: work in progress

This branch adds conversion of PC **Call of Duty: Black Ops** custom zombie maps to the Xbox 360, played with Wonderland. When it works it will join the World at War converter in one program.

## Status

- [x] Read and write Black Ops Xbox 360 zones (`T5Zone`). Tested on a real console: a Wonderland map re-encoded with `T5Zone` loads and plays
- [x] Layout observers for Black Ops PC (`T5`) and Xbox 360 (`T5Xenon`) zones, built from OpenAssetTools' generated loaders (`t5/schema`). They walk Perk Hall's PC zones, stock Xbox zones and a Wonderland map completely
- [ ] Asset conversion, PC to Xbox 360
- [ ] Textures and sounds (`<map>.pak`, `<map>_snd.all.pak`)
- [ ] Merge the PC `mod.ff` into the map zone, as Wonderland has no mod zone
- [ ] Converter and window integration

Converted maps go in `Wonderland\BO1\Customs\<map>` on the console, with a `map.json`.

## T5Zone

```
dotnet build -c Release t5/T5Zone
T5Zone decode <in.ff> <out.zone>
T5Zone encode <in.zone> <out.ff> [zone name]
```

The zone format, as the Xbox 360 game reads it:

- A 0x13C-byte header: `IWff0100` (signed) or `IWffu100` (unsigned), version 473, flags, `PHEEBs71`, four zero bytes, the zone name (32 bytes), and a 256-byte signature (zeros when unsigned). Wonderland loads unsigned zones
- Then blocks of `[big-endian size][data]`, ending with a zero size and zero padding to 64 bytes
- Blocks go to four streams in turn. Each block is Salsa20-encrypted raw deflate. The first block holds the 36-byte zone header, the rest are at most 0xBFC0 bytes uncompressed
- Each stream's 8-byte IV comes from a table of 50 slots of 20 bytes per stream, seeded with each character of the zone name repeated four times. After each block the SHA-1 of the decrypted (still compressed) block is XORed into the stream's next slot

### The key

The game's 32-byte Salsa20 key is not in this repository. `T5Zone` reads it, as 64 hex digits, from the `T5_ZONE_KEY` environment variable or from `t5-zone-key.txt` next to the program or in the current folder. That file is ignored by git.

## Layout observers

Like the World at War ones in `tools/oat-xenon/schema`, compiled to WebAssembly with clang and run with Node:

```
python t5/schema/build.py --oat <OpenAssetTools-xenon> --out .cache/schema-t5
node t5/schema/observe.mjs T5 <pc map.ff> <out.jsonl> .cache/schema-t5
node t5/schema/observe.mjs T5Xenon <decoded.zone> <out.jsonl> .cache/schema-t5
```

Xbox 360 zones are decoded with `T5Zone decode` first.

## xiso.py

Lists or extracts files from an Xbox 360 game disc image:

```
python t5/xiso.py <game.iso> list
python t5/xiso.py <game.iso> extract <folder> [part of a name ...]
```
