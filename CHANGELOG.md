# Changelog

## 0.1.0-beta.1 (unreleased)

First public beta, in preparation.

- Converts a complete PC map with its mod, patch, localized files and `.iwd` archives
- Scripts in the `.iwd` archives take priority over the fast files, as on PC
- Rebuilds world, models, animations, textures, sounds, effects, weapons and scripts in the Xbox 360 format
- Keeps maps within console memory by scaling down the largest textures
- Writes the map list entry with a preview image and the author's own title
- Reports every substitution, omission and script change in `report.json`
