# PC2XB3: World at War PC to Xbox 360 map converter

Converts PC custom zombie maps for **Call of Duty: World at War** into Xbox 360 user maps that load through [CodXe](https://github.com/michaeloliverx/codxe).

**This is a beta.** Maps load and play, but expect bugs. See [Known limits](#known-limits).

PC2XB3 rebuilds each map for the console. It does not patch an existing Xbox file. World geometry, models, animations, textures, sounds, effects, weapons and scripts are read from the PC map and written in the Xbox 360 format. Stock assets come from your own copy of the Xbox 360 game.

## What you need

- Windows 10 or 11, 64-bit, with 8 GB of free memory and about 10 GB of free disk space
- Your own PC copy of World at War, and your own Xbox 360 copy extracted to a folder
- A modified Xbox 360 (or Xenia Canary) with World at War, title update 7 and [CodXe](https://github.com/michaeloliverx/codxe)
- CodXe's `patch.ff` and `patch_ui.ff`, from `_codxe/zone`
- Optional: the Xbox 360 SDK with its Windows x64 libraries. The map authors' own sounds need its encoder, which can't be shipped here. Without it, only stock sounds play

## Convert a map

1. Download `PC2XB3-<version>-windows.zip` from [Releases](https://github.com/LxcyBear/PC2XB3/releases) and unpack it. Nothing needs to be installed.
2. Open `PC2XB3.exe`, choose your two game folders and press **Set up**. This is needed once and takes a few minutes. Your game files are only read.
3. Press **Add maps** and choose the PC map's mod folder, or a folder with several. Keep the mod folder complete.
4. Press **Convert**. A map takes a few minutes.
5. Press **Open finished maps** and copy the map's folder to `_codxe/usermaps/` next to the Xbox game. The map appears under **Custom Maps**.

Press **Set up again** after you update CodXe, and convert your maps again if their preview pictures are missing. CodXe changed the size of these pictures, and the converter follows the version you have.

## Command line

`pc2xb3-cli.exe` in the same folder does the same:

```
pc2xb3-cli setup --pc "D:\PC World at War" --xbox "D:\Xbox World at War" --codxe-patch "D:\...\_codxe\zone\patch.ff"
pc2xb3-cli convert "D:\mods\nazi_zombie_example" --title "Example" --author "Map author"
pc2xb3-cli convert "D:\mods"
```

The last line converts every map in the folder. `check` tells you if anything is missing, and `list FOLDER` shows the maps it finds.

| Option | Use |
| --- | --- |
| `--title`, `--author`, `--map-version`, `--description` | Text for the map list. The title defaults to the author's own |
| `--preview IMAGE`, `--crop x,y,w,h` | Picture for the map list and the loading screen. Defaults to the author's loading screen |
| `--extra FILE...` | More fast files that the mod loads |
| `--budget MB` | Memory limit, 178 by default |
| `--reverb keep` | Keep echo that was copied unchanged from a stock map. It is removed by default |
| `--out DIR` | Where to write the map |

Every build leaves a `report.json` in `.cache/maps/<map>/<version>/`. It lists what was substituted, left out or scaled down.

## What a converted map contains

| File | Use |
| --- | --- |
| `<map>.ff` | The map. Short sounds are inside it |
| `<map>_patch.ff` | Replacements of common files, when the mod has any |
| `<map>_load.ff`, `<map>_load.bik` | The loading screen. CodXe versions that don't play the `.bik` show the picture in the `.ff` |
| `sounds/` | Streamed sounds, such as music |
| `map.json`, `map.arena`, `preview.dds` | Name, text and picture for the map list |

## Memory

The console has 512 MB, shared by the game, the map and everything on screen. Maps of up to 181 MB have run on a real console, and maps of 240 MB and more ran out of memory. Xenia accepts both, so a map that runs in Xenia can still be too big for the console.

The converter scales down the largest textures until the map fits the limit. It uses the author's own smaller versions when they exist, and averages the original pixels when they don't.

## Tested maps

These maps loaded and played in short Xenia sessions with an earlier build of the converter. That does not prove that they fit on a real console.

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

- Xenia tests were short sessions. Late rounds, Easter eggs, buyable endings and co-op have not been tested
- The loading videos were checked with FFmpeg, not in CodXe. Its latest release doesn't play them yet
- Custom menus from PC mods are left out, and the stock Xbox menus are used
- Effects that depend on PC-only shaders use the closest shader on the console
- A few scripts are adjusted where the console behaves differently. `report.json` lists each change under `platformEdits`

## Run from source

Needs Python 3.11+, Node.js 20+ and the .NET 8 SDK.

```
git clone https://github.com/LxcyBear/PC2XB3.git
cd PC2XB3
pip install -r requirements.txt
python gui.py
python pc2xb3.py --help
```

`python release/build.py` makes the Windows package. Linux also works from source, with Wine for the audio encoder, but the current version was only tested on Windows.

## Reporting a problem

Open an issue with the map's name and download link, its `report.json`, whether you used a console or Xenia, and a photo of any error. Don't attach game files or maps.

## Map authors

The maps belong to their authors. Ask before you publish a converted map, and credit the author. Converted maps keep the author's title and text, followed by `Converted Using PC2XB3 made by Lxcy`.

## Licence

[GPL-3.0](LICENSE). See [third-party notices](THIRD_PARTY_NOTICES.md). You need to own the game. This project contains no game files and is not affiliated with Activision or Microsoft.
