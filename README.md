# PC2XB3: World at War and Black Ops PC to Xbox 360 map converter

Converts PC custom zombie maps for **Call of Duty: World at War** and **Call of Duty: Black Ops** into Xbox 360 user maps that load through [CodXe](https://github.com/michaeloliverx/codxe).

**This is a beta.** More than a dozen converted maps have been run on a real Xbox 360, and maps also run in Xenia, but expect bugs. See [Known limits](#known-limits).

PC2XB3 rebuilds each map for the console. It does not patch an existing Xbox file. World geometry, models, animations, textures, sounds, effects, weapons and scripts are read from the PC map and written in the Xbox 360 format. Stock assets come from your own copy of the Xbox 360 game.

PC2XB3 asks which game your maps are from when it starts. Everything below is about World at War. For the other game, see [Black Ops](#black-ops).

## What you need

- Windows 10 or 11, 64-bit, or 64-bit Linux, with 8 GB of free memory and about 10 GB of free disk space. On Linux, the map authors' own sounds also need Wine
- Your own PC copy of World at War, in English (`zone/english`)
- Your own Xbox 360 copy, extracted to a folder (not an ISO). It must include the downloadable zombie maps: `nazi_zombie_asylum.ff`, `nazi_zombie_sumpf.ff` and `nazi_zombie_factory.ff`, with `nazi_zombie_factory_load.ff` and `nazi_zombie_factory_patch.ff`
- The PC custom map, installed or unpacked, with its complete mod folder
- A modified Xbox 360 (or Xenia Canary) with World at War, title update 7 and [CodXe](https://github.com/michaeloliverx/codxe)
- CodXe's `patch.ff` and `patch_ui.ff`, both from the version that you play with
- Optional: the Xbox 360 SDK with its Windows x64 libraries. The map authors' own sounds need its encoder, which can't be shipped here. Without it, only stock sounds play

## Convert a map

1. Download `PC2XB3-<version>-windows.zip` (or `-linux.tar.gz`) from [Releases](https://github.com/LxcyBear/PC2XB3/releases) and unpack it. Nothing needs to be installed.
2. Open `PC2XB3.exe` (`PC2XB3` on Linux), pick **World at War**, choose your two game folders and press **Configure Tool**. This is needed once and takes a few minutes. Your game files are only read. A red X beside a folder means that something is missing. Point at it to see what, and what to do.
3. Press **Add maps** and choose the PC map's mod folder, or a folder with several. Keep the mod folder complete. An icon shows whether each map fits on a real console. Point at it for the reason:
   - ✔ green: should fit
   - ⚠ yellow: may be too large. It is converted, but may run out of memory on a console
   - ✖ red: too large for a console. It is skipped unless you tick **Convert Incompatible Maps Anyways**. It may still run in Xenia
4. Press **Convert**. A map takes a few minutes, and the bar beside it shows how far it is. A red X beside the bar means that the map can't be converted. Point at it for the reason and any missing files. If a map failed, press **Save Failure Log** when all maps are done. It puts the details of every map in one text file in the `crashes` folder.
5. Press **Open Converted Folder** and copy the map's folder into CodXe's `usermaps` folder. The map appears under **Custom Maps**.

| CodXe version | Xbox 360 | Xenia |
| --- | --- | --- |
| [Beta, r431](https://beta.codxenon.dev/setup/) | `_codxe/games/t4/usermaps/` on the drive with CodXe | `plugins/4156081C/_codxe/usermaps/` in Xenia's folder |
| r351 | `_codxe/usermaps/` next to the game | `_codxe/usermaps/` next to the game |

In both, `patch.ff` and `patch_ui.ff` are in the `zone` folder beside `usermaps`.

PC2XB3 updates itself. When a new version is released, it is downloaded and installed when PC2XB3 starts, and your settings and maps are kept.

Press **Configure Tool** again after you update CodXe, and convert your maps again if their preview pictures are missing. CodXe changed the size of these pictures, and the converter follows the version you have.

## Black Ops

**This is new and early.** Four maps have been converted and played in Xenia so far, the largest being The Pickle Tower. None has been tested on a real console yet.

You need your own PC copy, your own Xbox 360 copy extracted to a folder, CoD Xe with its Black Ops module and title update 11, and a **zone key file**: a text file with the 64 character key that the Xbox 360 game's fast files are locked with. PC2XB3 can't include that key.

Pick **Black Ops** when PC2XB3 starts, choose the two folders and the key file, and press **Configure Tool**. Then add and convert maps as for World at War. Finished maps are in `output/Black Ops`. Copy a map's folder into the `usermaps` folder of CoD Xe's Black Ops folder (`_codxe/games/t5/usermaps/` on the Xbox 360, `plugins/41560855/_codxe/usermaps/` in Xenia). The map appears under **Custom Maps** in the zombies map list.

- A map's own sounds need the Xbox 360 SDK's encoder, as for World at War. Without it they are silent, and stock sounds still play
- A map's own loading movie is used when it is no heavier than the game's: 1280x720, 30 frames a second and 1.3 MB a second. A heavier one becomes a still picture, as does the author's preview picture when there is no movie. Maps with neither have Kino der Toten's. `--preview IMAGE` sets your own
- PhD Flopper, Stamin-Up, Deadshot, Mule Kick and things from the World at War maps get their pictures from your own Xbox 360 copy of the Rezurrection download. Extract it to a folder and choose that under **Rezurrection (optional)**, or pass `--dlc` to setup. Without it they are left plain
- Large maps keep their pictures and long sounds in `.pak` files next to the map and stream them, so copy the whole folder. Maps larger than any tested so far get a yellow warning

## Command line

`pc2xb3-cli.exe` (`pc2xb3-cli` on Linux) in the same folder does the same:

```
pc2xb3-cli setup --pc "D:\PC World at War" --xbox "D:\Xbox World at War" --codxe-patch "D:\...\_codxe\zone\patch.ff"
pc2xb3-cli convert "D:\mods\nazi_zombie_example" --title "Example" --author "Map author"
pc2xb3-cli convert "D:\mods"
```

The last line converts every map in the folder. `check` tells you if anything is missing, `list FOLDER` shows the maps it finds and whether they fit on a console, and `update` installs the newest version.

For Black Ops, put `bo1` before the command: `pc2xb3-cli bo1 setup --pc ... --xbox ... --key ...`, then `pc2xb3-cli bo1 convert ...`. See `pc2xb3-cli bo1 convert --help` for its options.

| Option | Use |
| --- | --- |
| `--title`, `--author`, `--map-version`, `--description` | Text for the map list. The title defaults to the author's own |
| `--preview IMAGE`, `--crop x,y,w,h` | Picture for the map list and the loading screen. Defaults to the author's loading screen |
| `--extra FILE...` | More fast files that the mod loads |
| `--budget MB` | Memory limit, 178 by default |
| `--allow-too-large` | Also convert maps that are too large for a real console |
| `--reverb keep` | Keep echo that was copied unchanged from a stock map. It is removed by default |
| `--out DIR` | Where to write the map |

Every build leaves a `report.json` in `.cache/maps/<map>/<version>/`. It lists what was substituted, left out or scaled down.

## What a converted map contains

| File | Use |
| --- | --- |
| `<map>.ff` | The map. Short sounds are inside it |
| `<map>_patch.ff` | Replacements of common files, when the mod has any |
| `<map>_load.ff`, `<map>_load.bik` | The loading screen. CodXe r431 plays the `.bik`. Older versions show the picture in the `.ff` |
| `sounds/` | Streamed sounds, such as music |
| `map.json`, `map.arena`, `preview.dds` | Name, text and picture for the map list |

## Memory

The console has 512 MB, shared by the game, the map and everything on screen. Maps of up to 207 MB have run on a real console, and maps of 226 MB and more ran out of memory. Xenia accepts both, so a map that runs in Xenia can still be too big for the console.

The converter scales down the largest textures until the map fits the limit. It uses the author's own smaller versions when they exist, and averages the original pixels when they don't. Models, sounds and the world can't be made smaller, so some maps stay above the limit. Maps of 208 to 225 MB are converted with a warning, and their sounds longer than about two seconds are streamed instead of held in memory. Maps of 226 MB and more are only converted with `--allow-too-large` or the checkbox.

Before a map is converted, its size is estimated from its files, accurate to about 25 MB. After a conversion, the icon shows the measured size.

## Known limits

- Late rounds, Easter eggs, buyable endings and co-op have had little testing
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

`python release/build.py` makes the package for the system it runs on. The Linux package is built and started by the automatic checks on GitHub, but it hasn't been used to convert a map yet. Conversions were tested on Windows.

## Reporting a problem

Open an issue with the map's name and download link, its `report.json`, whether you used a console or Xenia, and a photo of any error. Don't attach game files or maps.

## Map authors

The maps belong to their authors. Ask before you publish a converted map, and credit the author. Converted maps keep the author's title and text, followed by `Converted Using PC2XB3 made by Lxcy`.

## Licence

[GPL-3.0](LICENSE). See [third-party notices](THIRD_PARTY_NOTICES.md). You need to own the game. This project contains no game files and is not affiliated with Activision or Microsoft.
