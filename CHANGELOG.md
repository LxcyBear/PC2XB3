# Changelog

## Unreleased

- PC2XB3 starts by asking which game your maps are from: **World at War** or **Black Ops**. Each has its own menu, folders and settings, and **Change Game** goes back
- Black Ops zombie maps can be converted, for CoD Xe's Black Ops module. A map's own sounds need the Xbox 360 SDK, as for World at War. Large maps fit by streaming their pictures and long sounds from disc. Perks and other things from the downloadable maps get their pictures from your own copy of Rezurrection, if you have it. A map's own versions of the game's scripts are kept, in its `scripts` folder, so its doors, perks and counters work. This is new: several maps have been played on a real console, the rest only in Xenia. Maps keep their own loading screen, as a still picture when the author's movie is too heavy for the console
- `pc2xb3-cli bo1 setup`, `check`, `list` and `convert` do the same on the command line
- Black Ops: a map whose file happened to have a block's length across the edge of the game's read buffer crashed while loading (3D Cinema). The file is now padded there, as the game expects
- Black Ops: a map's own PC menus are left out instead of stopping the conversion (Büros der Toten, 3D Cinema)
- Black Ops: a gun whose left hand or alternate gun is not in the map's files is kept without it, instead of stopping the game
- Black Ops: large uncompressed pictures are made smaller too. Lost Offices needs 127 MB instead of 144
- Black Ops: models, animations and pictures that nothing in a larger map uses are left out, to save memory
- Black Ops: heavy models that a map places many times and that have no simpler version for far away get two (the seats and lamps of 3D Cinema)
- Black Ops: a map's own picture is also found when its name leaves out `zombie_`, and a map without one gets the first of its author's screenshots
- Black Ops: a map's picture is also found under the name in its `mod.arena`, and a still picture from a movie comes from its middle. It was the first frame, which is often black (Blacksite Omega)
- Black Ops: a long loading movie is cut to 30 seconds, as the console only starts the map when it ends (Highschool of the Dead's runs almost four minutes)
- Black Ops: the largest maps stream pictures of up to 512 instead of 1024, as little memory is left for them
- Black Ops: the window is the same as World at War's, with progress bars, reasons and failure logs
- The progress bars no longer show the percentage as text
- Map descriptions end with `Converted Using PC2XB3`, without a name

## 0.1.0-beta.7

- Maps that name a picture which is in none of their files convert. A plain picture stands in for it (#4)
- Maps convert when a gun names a model that the author never included. The gun gets the game's empty model, as on the PC (#3)
- Unlit surfaces of menus and scopes convert (#5)

## 0.1.0-beta.6

- The map list shows a progress bar for each map, for the whole conversion
- A map that can't be converted has a red X beside its progress bar. Point at it for the reason and for any files that are missing. Maps that are damaged, already converted or from another game are recognised when they are added, and skipped
- Setup names every missing file, and the map pack it comes from if it is DLC. A folder that lacks files gets a red X. Point at it for the list
- When a map failed, **Save Failure Log** can be pressed once all maps are done. It writes the details of every map to one text file in the `crashes` folder. PC2XB3 no longer asks to report problems on GitHub, and sends nothing
- The map list no longer has a **Type** column
- On Linux, setup only needs Wine for the map authors' own sounds
- Textures saved without their smallest levels no longer stop the map. The missing levels are made from the last one

## 0.1.0-beta.5

- **Add maps** can pick several map folders at once
- The map list has a **Type** column: **UGX** for maps made with UGX Mod, **Normal** for the rest
- Only the maps are listed. UGX Mod's lobby level and old builds an author left in the folder are not, when the folder's `mod.arena` names the map
- When a conversion fails, the console shows a short summary of what could not be converted. The whole error is in `.cache/last-error.txt`
- The map list's status only shows **Standing By** or **Converting**. Each step, and whether a map was done, failed or skipped, is in the console
- Large textures are streamed from the map's `highmip` folder like CoD Xe's own conversions, instead of being held in memory
- A map's streamed sounds go in its `sounds` folder, where CoD Xe r431 plays them from, and in `<map>.pak` for later CoD Xe versions. Long sounds the map loaded into memory are streamed too, and maps stay under the console's limit of 1600 loaded sounds
- Music players that open a PC menu (Tom_bmx's, as in Super Mario 64) get a song list on the console: RT and LT choose, Use plays
- Every map gets a loading screen, black when the author made none, instead of the missing texture pattern
- Rumble the map uses is registered when it starts, so the console no longer stops with "Could not play rumble"
- UGX Mod 1.0 and 1.1 maps skip the host's game mode vote and play Classic
- Skyboxes taken from multiplayer maps get their real textures (read from the Xbox game's signed multiplayer zones) instead of plain grey, which also fixes the heavy lag facing Super Mario 64's castle
- Black Ops perk packs' Mule Kick lets you carry a third gun
- When a conversion fails or PC2XB3 runs into an error, it offers to send a crash report to GitHub. You see the whole report first, with your Windows user name, folder paths and email addresses removed. With the GitHub CLI signed in it is posted for you; otherwise GitHub's new issue page opens filled in. Each crash is offered once, and **Don't ask again** turns the offer off
- Textures that are not a power of two in size and compressed (a 720×720 scope overlay), and textures with one extra small mip level, convert instead of failing, and the weapons that use them are no longer left out
- Maps of up to 207 MB are known to run on a real console (Christmas at the Mall at 205, TMG Alcatraz at 207), so maps between 182 and 207 MB no longer get a size warning. 226 MB ran out of memory (TMG Alcatraz before the change below), so that is now the size counted as too large
- Maps over 207 MB stream their sounds longer than about two seconds instead of holding them in memory. Gunshots, footsteps and other short sounds stay in memory
- Maps still over 207 MB after the usual texture shrinking let their largest textures go one size smaller (64 pixels for colour, 32 for the rest) until they fit. TMG Alcatraz went from 226 MB, out of memory, to 207 MB, which runs. Maps that already fit are not touched
- The texture and animation helpers end quietly when a conversion stops, instead of printing errors that hid the real one
- Images a map adds to its HUD menu (Super Mario 64's ammo backdrop) are drawn on the console

## 0.1.0-beta.4

- The **Convert** button is always visible. On small screens, or with Windows display scaling above 100%, the window was taller than the screen and the button was cut off
- The window opens at a size that fits the screen and can be made smaller

## 0.1.0-beta.3

- The window has a console. At startup it shows the version and checks everything needed to convert maps
- `check` on the command line shows the same list, with what is missing
- Each map shows whether it fits on a real console: a green check mark, a yellow warning or a red X. Point at the icon for the reason
- Maps with a red X are skipped unless you tick **Convert Incompatible Maps Anyways**, or use `--allow-too-large`
- **Set up** is now **Configure Tool**, with a status beside it. **Open finished maps** is now **Open Converted Folder**
- Maps of 182 to 239 MB are converted with a warning instead of stopping
- PC2XB3 updates itself when a new version is released. `pc2xb3-cli update` does it from the command line
- A Linux package

## 0.1.0-beta.2

- Tested with the CoD Xe beta (r431): maps load, and the `.bik` loading screens play
- Finds `patch.ff` in the beta's new folder layout, and explains where maps go in each version

## 0.1.0-beta.1

First public beta, with a Windows package that needs nothing installed.

- New, simple window, and a command line tool that converts one map or a whole folder
- Fixed: maps used the lighting of a stock map instead of their own. Convert maps made with earlier code again
- Fixed: streamed sounds were written to a folder where CodXe doesn't look. They are now in `sounds/`
- Fixed: the preview picture now has the size that your version of CodXe expects
- Fixed: volumes and distances that an author changed on stock sounds are kept
- New: loading screens, as `<map>_load.ff` and `<map>_load.bik`
- New: room echo that was copied unchanged from a stock map is removed
- New: `map.json`, so that older CodXe versions show the map's title
- Files that replace common ones are also in the main map file, for CodXe versions that don't apply `<map>_patch.ff`

- Converts a complete PC map with its mod, patch, localized files and `.iwd` archives
- Scripts in the `.iwd` archives take priority over the fast files, as on PC
- Rebuilds world, models, animations, textures, sounds, effects, weapons and scripts in the Xbox 360 format
- Keeps maps within console memory by scaling down the largest textures
- Writes the map list entry with a preview image and the author's own title
- Reports every substitution, omission and script change in `report.json`
