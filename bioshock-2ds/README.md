# BioShock Mobile — original Nintendo 2DS port

Native homebrew project targeting the **original wedge-shaped Nintendo 2DS**.

This is the first playable foundation, not a finished port. It deliberately does not assume a New 3DS, C-stick, stereoscopic display, or extra RAM.

## Hardware and controls

- Circle Pad: move
- D-pad left/right: turn
- A: interact
- B: secondary action
- X/Y: reserved for game actions
- L/R: reserved for context actions / alternate interactions
- Touchscreen: touch the on-screen interaction panel

## Build

Requires devkitPro's 3DS development environment, including:
- devkitARM
- libctru
- citro3d
- citro2d

From this directory:

```sh
make
```

Install the resulting `bioshock-2ds.3dsx` with your normal homebrew launcher.

## Current milestone

- Native dual-screen application shell
- Original 2DS control layout
- Lightweight first-person corridor prototype
- Basic movement, turning, and interaction prompt
- Small fixed-size scene data suitable for constrained hardware

## Asset research

The source repository's `v.1.1.1.1 - sam u350 - 176x220 BMP/278579/` directory contains the original phone data files (`bio1.dat`, `bio2.dat`, `bio3d.mod`, `bio3d.idx`, `bio3d.sig`, and `278579.mif`). Their formats still need to be identified and decoded before they can be integrated. The prototype does not pretend these files are already understood.

The goal is to use assets and game data from the supplied phone dump where technically possible, while implementing a native renderer and input layer for the original 2DS.
