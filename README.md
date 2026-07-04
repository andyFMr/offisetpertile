# SNES BG Modes & Offset-Per-Tile (OPT) Sample

An advanced Super Nintendo (SNES / Super Famicom) homebrew demonstration project built with [PVSnesLib](https://github.com/alekmaul/pvsneslib). This sample provides a comprehensive exploration of **SNES Background (BG) Modes 0 through 6**, featuring real-time **Offset-Per-Tile (OPT)** wave manipulation and a dual-resolution DMA text rendering engine.

---

## Overview

OPT allows developers to apply independent horizontal or vertical scroll offsets to individual 8-pixel or 16-pixel tile columns (and rows in certain modes). By repurposing the background tilemap of **BG3** as an offset lookup table in VRAM, complex pseudo-3D effects, water distortion, heat waves, and parallax scrolling can be achieved purely in hardware without CPU-intensive per-scanline raster timing (HDMA).

This project demonstrates:
- **Interactive Mode Cycling**: Seamlessly transition between BG Modes 0, 1, 2, 3, 4, 5, and 6.
- **Hardware OPT Wave Effects**: Real-time column/row sine-wave distortion in Modes 2, 4, and 6.
- **2D Sine Lookup Table**: High-performance fixed-point wave calculations powered by a pre-computed 16 KB lookup table ([sine_lut.c]).
- **Dual-Resolution GUI & Text System**: A custom DMA-driven text engine supporting standard 256px resolution and pseudo hi-res 512px resolution (interlaced main/sub screen rendering).

---

## Controls

| Button | Action |
| :--- | :--- |
| **A** | Advance to the next SNES Background Mode (Cycles from Mode 0 to Mode 6). |
| **L / R** | Toggle or cycle the wave direction in Offset-Per-Tile modes (Modes 2, 4, and 6). |

---

## Background Modes Summary

This sample showcases the distinct hardware capabilities and tile configurations of each SNES background mode:

| Mode | Active BGs | Color Depth (Bits / Colors) | Resolution | Key Features Demonstrated |
| :---: | :---: | :--- | :---: | :--- |
| **Mode 0** | 4 BGs | 2-bit (4 colors per tile) | 256x224 | Multi-layer rendering with standard 16-palette selection. |
| **Mode 1** | 3 BGs | BG1/BG2: 4-bit (16 colors)<br>BG3: 2-bit (4 colors) | 256x224 | Demonstrates setting **BG3 High Priority** (`BG3_MODE1_PRIORITY_HIGH`) to render text above all layers. |
| **Mode 2** | 2 BGs | 4-bit (16 colors per tile) | 256x224 | **Offset-Per-Tile (OPT)** enabled. BG3 tilemap is repurposed to apply dual-row (H + V) column scrolling. |
| **Mode 3** | 2 BGs | BG1: 8-bit (256 colors)<br>BG2: 4-bit (16 colors) | 256x224 | High-color depth background rendering combined with standard text overlay. |
| **Mode 4** | 2 BGs | BG1: 8-bit (256 colors)<br>BG2: 2-bit (4 colors) | 256x224 | **Offset-Per-Tile (OPT)** enabled with 256-color graphics. Uses single-row OPT where Bit 15 selects H or V offset per column. |
| **Mode 5** | 2 BGs | BG1: 4-bit (16 colors)<br>BG2: 2-bit (4 colors) | 512x224 (Hi-Res) | True 512px width resolution using interlaced main and sub-screen pixel rendering. |
| **Mode 6** | 1 BG | 4-bit (16 colors per tile) | 512x224 (Hi-Res) | Combines **Hi-Res 512px resolution** with **Offset-Per-Tile (OPT)** wave distortion. |

---

## Technical Architecture & Implementation

### 1. Offset-Per-Tile (OPT) Wave Engine
The OPT engine is managed by [opt_wave.c]. 
- **VRAM Memory Mapping**: During OPT initialization in [optWaveInit], BG3's tilemap address is directed to VRAM address `0x6800` (`OPT_BG3_VRAM_ADDR`). The PPU reads this memory space not as character tiles, but as 16-bit scroll offset words.
- **OPT Data Format**: Each 16-bit word written to the OPT table controls the offset for an 8-pixel or 16-pixel column:
  - `Bits 0–9`: 10-bit signed scroll offset value (`-512` to `+511`).
  - `Bit 13`: Enable scroll override for **BG1**.
  - `Bit 14`: Enable scroll override for **BG2**.
  - `Bit 15`: In **Mode 4** only, selects offset direction (`0` = Horizontal, `1` = Vertical).
- **Wave Animation**: In [optWaveUpdate], a 64-entry buffer ([opt_buf]) is populated using values from [sine_lut_2d]. The struct [OptWaveParams] tracks amplitude, frequency, phase, speed, and direction.
- **VBlank DMA Transfer**: To ensure glitch-free graphics, the calculated offset buffer is transferred to VRAM exclusively during the vertical blanking period via [optWaveVblank]. When the user presses **L or R**, [optWaveChangeDir] switches between Horizontal (`OPT_DIR_H`), Vertical (`OPT_DIR_V`), or combined diagonal waves (`OPT_DIR_HV`). [optWaveStop] halts the effect when switching out of OPT modes.

### 2. Dual-Resolution DMA GUI System
The user interface and text rendering system in [gui.c] provides flexible string printing across different screen resolutions:
- **Initialization**: [guiInit] configures a 2 KB text tilemap buffer ([bg_text_buffer]) mapped to VRAM address `0x7800` (`TEXT_MAP_VRAM`).
- **Text Rendering**: The [writestring] function dynamically handles standard and Hi-Res modes:
  - **Standard Resolution (256px)**: Each character ASCII value is directly mapped to a single 8x8 tile entry in the VRAM buffer.
  - **Hi-Res Resolution (512px, Mode 5/6)**: Fonts converted with `gfx4snes -M 5` are split into two 8x8 tiles (left half and right half). The GUI engine writes two consecutive tile entries per character across interlaced main and sub-screen columns.
- **VBlank Synchronization**: During [myVblank], [guiVblank] copies the updated text buffer to VRAM using DMA whenever a change is flagged.

### 3. Main Application Flow
The core application logic resides in [main.c]:
- [main] registers the custom NMI interrupt handler [myVblank] and enters the primary game loop, polling controller inputs with `padsDown(0)` and updating animations.
- [change_mode] handles safe transitions between SNES modes by darkening the screen (`setBrightness(0)`), configuring background tilemaps/palettes (`bgInitTileSet`, `bgInitMapSet`), enabling appropriate PPU modes (`setMode`), and turning the screen back on.

---

## Project Structure

```text
offisetpertile/
├── Makefile                 # PVSnesLib build configuration and asset conversion rules
├── OffSetPerTile.sfc        # Compiled SNES ROM binary (FastROM / HiROM)
├── OffSetPerTile.sym        # Symbol table generated during linking for debugging
├── linkfile                 # Memory linker configuration
├── res/
│   └── gfx/
│       └── bgs/             # Source bitmaps (.bmp, .png) and compiled tilesets/maps
├── src/
│   ├── main.c               # Application entry point and mode switching logic
│   ├── gui.c                # DMA-based text and UI rendering implementation
│   ├── gui.h                # GUI header definitions
│   ├── opt_wave.c           # Offset-Per-Tile wave calculation and VRAM DMA logic
│   ├── opt_wave.h           # OPT module structs and constants
│   └── sine_lut.c           # Pre-calculated 2D Sine Lookup Table (8192 entries)
└── tools/                   # Python utility scripts for asset generation and processing
```

## Building and Running

### Prerequisites
1. **PVSnesLib**: Ensure [PVSnesLib](https://github.com/alekmaul/pvsneslib) is installed on your system.
2. **Environment Variable**: Set the `PVSNESLIB_HOME` environment variable pointing to your PVSnesLib installation directory:
   ```bash
   export PVSNESLIB_HOME=/path/to/pvsneslib
   ```
   *(On Windows, configure this in your System Environment Variables).*

### Build Commands

To build the ROM from scratch, open your terminal in the project root and run:

```bash
# Clean previous build artifacts and generated graphics
make clean

# Convert graphics/bitmaps and compile the ROM (OffSetPerTile.sfc)
make
