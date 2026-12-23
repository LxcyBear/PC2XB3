# Black Ops (T5) support: work in progress

Conversion of PC **Call of Duty: Black Ops** custom zombie maps to the Xbox 360, played with CoD Xe. `blackops.py` in the main folder runs these tools.

- `T5Zone` reads and writes Xbox 360 zones
- `schema` has the layout observers for PC (`T5`) and Xbox 360 (`T5Xenon`) zones. `schema/prebuilt` has them compiled
- `bo1` converts the assets and writes the zone. `convert_zone.py` runs it
- `loading.py` writes a map's loading movie and `preview.dds`, its picture for the map list

Nothing has been tested on a real console.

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
python t5/schema/build.py --oat <OpenAssetTools-xenon> --out t5/schema/prebuilt
node t5/schema/observe.mjs T5 <pc map.ff> <out.jsonl> t5/schema/prebuilt
node t5/schema/observe.mjs T5Xenon <decoded.zone> <out.jsonl> t5/schema/prebuilt
```

Xbox 360 zones are decoded with `T5Zone decode` first.

## xiso.py

Lists or extracts files from an Xbox 360 game disc image:

```
python t5/xiso.py <game.iso> list
python t5/xiso.py <game.iso> extract <folder> [part of a name ...]
```
