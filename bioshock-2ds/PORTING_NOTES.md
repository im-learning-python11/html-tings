# Porting notes — BioShock 3D to original Nintendo 2DS

## Identified source build

The supplied directory is labelled `v.1.1.1.1 - sam u350 - 176x220 BMP`. It is a handset-specific BREW data set for the 176x220 build.

The files examined so far identify the game as BioShock 3D:
- `bio3d.mod`: compiled BREW/ICE3D game module. It is not a 3DS executable and cannot be launched directly by libctru.
- `bio3d.mif`: BREW module metadata.
- `bio3d.sig`: BREW signature.
- `bio3d.idx`: text index listing data-file names and expected byte sizes.
- `bio1.dat`, `bio2.dat`, etc.: packed game resources.

The first data archive contains resource-name strings for HUD fonts, icons, maps, menus, character art, and other game assets. The second includes cutscene images, level images, navigation graph files, and model/animation resource names. This confirms that the data files are structured resource archives, not flat images.

## Port strategy

The original BREW executable must not be treated as portable code. The 2DS build will be a native reimplementation using devkitARM/libctru and citro3d/citro2d.

1. **Resource reader:** document the archive header and entry table, then safely extract supported image/audio/text resources.
2. **Asset conversion:** convert supported source textures to formats the 2DS renderer can upload efficiently. Keep original source files untouched.
3. **Scene format:** identify and document level/navigation/model/animation structures before implementing them.
4. **Renderer:** build a fixed-budget renderer for the original 2DS GPU and memory limits. Use the upper screen at 400x240 and the lower screen at 320x240.
5. **Game systems:** recreate movement, collision, interaction, level progression, menus, save data, and cutscene playback as each format becomes understood.
6. **Verification:** build with devkitPro, test in Azahar, then test on original 2DS hardware.

## Hardware rules

- Target original Nintendo 2DS only.
- No C-stick, New 3DS-only APIs, or stereoscopic rendering.
- Circle Pad movement; D-pad camera; face buttons and shoulder buttons for contextual controls; touchscreen for menus.
- Keep memory allocations bounded and avoid large transient texture uploads.

## Current status

The repository currently contains an early native application shell and corridor rendering experiment. It is not yet a faithful port, and the phone archive's binary entry layout is not fully decoded. Do not claim original levels, models, or gameplay are integrated until they have been parsed and tested.
