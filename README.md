# PC2XB3: World at War PC to Xbox 360 map converter

Converts PC custom zombie maps for **Call of Duty: World at War** into Xbox 360 user maps that load through [CodXe](https://github.com/michaeloliverx/codxe).

**This is a work in progress towards the first public beta.** Maps load and play, but expect bugs. The setup steps below have not yet been tested from a clean copy. See [Known limits](#known-limits).

PC2XB3 rebuilds each map for the console. It does not patch an existing Xbox file. World geometry, models, animations, textures, sounds, effects, weapons and scripts are read from the PC map and written in the Xbox 360 format. Stock assets come from your own copy of the Xbox 360 game.

## Status

There is no packaged release yet. The code on `main` is the current converter, and 24 maps load and play with it in Xenia. Still to do before the first beta release:

- Test the setup from a clean copy
- Confirm the larger maps on a real console
- Finish the remaining test maps

## What you need

- A modified Xbox 360 (or Xenia Canary) with World at War, title update 7 and CodXe
- Your own PC copy of World at War, and your own Xbox 360 copy extracted to a folder
- An Xbox 360 SDK, used once to build the XMA audio encoder. The encoder links Microsoft's library, so it can't be shipped here
- Linux. The code has Windows paths in place, but Windows has not been tested
- 8 GB of free memory and about 10 GB of free disk space

Programs: Python 3.11+, Node.js 20+, .NET 8 SDK, Wine, Clang with `lld` and `llvm-dlltool`, and the FFmpeg development packages. On Ubuntu:

```bash
sudo apt install python3-pip nodejs dotnet-sdk-8.0 wine clang lld llvm \
  libavformat-dev libavcodec-dev libswresample-dev libavutil-dev
```

## Set up once

```bash
git clone https://github.com/LxcyBear/PC2XB3-WaW-Converter.git
cd PC2XB3-WaW-Converter
pip install -r requirements.txt
python3 pc2xb3.py setup \
  --pc    "/path/to/PC World at War" \
  --xbox  "/path/to/extracted Xbox 360 game" \
  --codxe-patch "/path/to/_codxe/zone/patch.ff" \
  --sdk   "/path/to/Xbox 360 SDK"
```

Your game files are only read. `python3 pc2xb3.py check` tells you if anything is missing.

## Convert a map

Install or unpack the PC map, then pass its main fast file. Keep the mod folder complete, because the converter also reads `mod.ff`, the patch, the localized files and the `.iwd` archives beside it.

```bash
python3 pc2xb3.py convert "/path/to/mods/nazi_zombie_example/nazi_zombie_example.ff" \
  --title "Example" --author "Map author" --map-version 1.2
```

The finished folder is written to `output/`. Copy it to `_codxe/usermaps/` next to the game, then pick the map from **Custom Maps**.

| Option | Use |
| --- | --- |
| `--title`, `--author`, `--map-version`, `--description` | Text for the map list. The title defaults to the author's own |
| `--preview IMAGE`, `--crop x,y,w,h` | Picture for the map list. Defaults to the author's loading screen |
| `--extra FILE...` | More fast files that the mod loads |
| `--budget MB` | Memory limit, 178 by default |
| `--out DIR` | Where to write the map |

Every build leaves a `report.json` in `.cache/maps/<map>/<version>/`. It lists what was substituted, left out or scaled down.

## Memory

The console has 512 MB, shared by the game, the map and everything on screen. Maps of up to 181 MB have run on a real console, and maps of 240 MB and more ran out of memory. Xenia accepts both, so a map that runs in Xenia can still be too big for the console.

The converter scales down the largest textures until the map fits the limit. It uses the author's own smaller versions when they exist, and averages the original pixels when they don't.

## Tested maps

These maps loaded and played in short Xenia sessions with the current converter. That does not prove that they fit on a real console.

| Map | Size in memory |
| --- | --- |
| 1337 | 124 MB |
| Apex Mirage | 177 MB |
| Asgard | 177 MB |
| Aztec | 175 MB |
| Backrooms | 172 MB |
| Bad Subway | 136 MB |
| Ballbags 2 | 126 MB |
| Ballbags Map | 136 MB |
| Base Ball Field II | 178 MB |
| Danger | 179 MB |
| FRU Mansion | 169 MB |
| Garrys | 161 MB |
| Night Der Hospital | 196 MB (above the largest size proven on a console) |
| Panic Center | 178 MB |
| Paradise | 178 MB |
| Portal | 131 MB |
| Probox Map | 166 MB |
| Simpsons | 173 MB |
| Snow,Snow,Snow!!! | 178 MB |
| Surv | 177 MB |
| The Escape | 178 MB |
| Tower | 91 MB |
| Upside | 171 MB |
| Ward | 178 MB |

## Known limits

- Xenia tests were short automated sessions: load, spawn, move, shoot, throw grenades, die and restart. Late rounds, Easter eggs, buyable endings and co-op have not been tested
- Custom menus from PC mods are left out, and the stock Xbox menus are used
- Effects that depend on PC-only shaders use the closest shader on the console
- A few scripts are adjusted where the console behaves differently. `report.json` lists each change under `platformEdits`

## Reporting a problem

Open an issue with the map's name and download link, its `report.json`, whether you used a console or Xenia, and a photo of any error. Don't attach game files or maps.

## Map authors

The maps belong to their authors. Ask before you publish a converted map, and credit the author. Converted maps keep the author's title and text, followed by `Converted Using PC2XB3 made by Lxcy`.

## Licence

[GPL-3.0](LICENSE). See [third-party notices](THIRD_PARTY_NOTICES.md). You need to own the game. This project contains no game files and is not affiliated with Activision or Microsoft.
