/*---------------------------------------------------------------------------------

    SNES BG Modes 0-6 Demo with OPT Wave Effects

---------------------------------------------------------------------------------*/

#include "../res/gfx/bgs/pvsneslibfont.inc"
#include "../res/gfx/bgs/pvsneslibfontbg2.inc"
#include "../res/gfx/bgs/pvsneslibfontm5.inc"
#include "../res/gfx/bgs/pvsneslibmode0.inc"
#include "../res/gfx/bgs/pvsneslibmode1.inc"
#include "../res/gfx/bgs/pvsneslibmode3.inc"
#include "../res/gfx/bgs/pvsneslibmode5.inc"
#include "gui.h"
#include "opt_wave.h"
#include <snes.h>

// Custom VBlank handler
void myVblank(void) {
  guiVblank();
  optWaveVblank();
}

int mode = 0;

void change_mode(int new_mode) {
  setBrightness(0); // Hide screen during loading
  optWaveStop();    // Disable OPT wave from previous mode

  if (new_mode == 0) {
    guiInit(0, 0);
    // Initialize BG0 with its default background map
    bgInitTileSet(1, &pvsneslibmode0_til, &pvsneslibmode0_pal, 2,
                  (&pvsneslibmode0_tilend - &pvsneslibmode0_til),
                  (&pvsneslibmode0_palend - &pvsneslibmode0_pal), BG_16COLORS,
                  0x4000);
    bgInitMapSet(1, &pvsneslibmode0_map, 2048, SC_32x32, 0x0000);

    bgInitTileSet(0, &pvsneslibfont_til, &pvsneslibfont_pal, 0,
                  (&pvsneslibfont_tilend - &pvsneslibfont_til),
                  (&pvsneslibfont_palend - &pvsneslibfont_pal), BG_16COLORS,
                  0x6000);

    setPaletteColor(0, 0);

    // Enter Mode 0
    setMode(BG_MODE0, 0);
    bgSetDisable(2);
    bgSetDisable(3);
    writestring(2, 8, "MODE 0                                ");
    setScreenOn();
  } else if (new_mode == 1) {
    guiInit(2, 0);

    // Initialize BG0 with its default background map
    bgInitTileSet(0, &pvsneslibmode1_til, &pvsneslibmode1_pal, 2,
                  (&pvsneslibmode1_tilend - &pvsneslibmode1_til),
                  (&pvsneslibmode1_palend - &pvsneslibmode1_pal), BG_16COLORS,
                  0x4000);
    bgInitMapSet(0, &pvsneslibmode1_map, 2048, SC_32x32, 0x0000);

    // Initialize BG3 with font tiles
    // BG3 in Mode 1 uses 4 colors per tile (BG_4COLORS).
    bgInitTileSet(2, &pvsneslibfont_til, &pvsneslibfont_pal, 0,
                  (&pvsneslibfont_tilend - &pvsneslibfont_til),
                  (&pvsneslibfont_palend - &pvsneslibfont_pal), BG_4COLORS,
                  0x6000);

    setPaletteColor(0, 0);

    // Enter Mode 1 and set BG3 to high priority (will render in front
    // of everything)
    setMode(BG_MODE1, BG3_MODE1_PRIORITY_HIGH);
    bgSetDisable(1); // Disable BG1 (since we only want BG0 and BG3)

    setScreenOn();
    writestring(2, 8, "MODE 1");

  } else if (new_mode == 2) {
    guiInit(1, 0);
    // Initialize BG0 with its default background map
    bgInitTileSet(0, &pvsneslibmode1_til, &pvsneslibmode1_pal, 2,
                  (&pvsneslibmode1_tilend - &pvsneslibmode1_til),
                  (&pvsneslibmode1_palend - &pvsneslibmode1_pal), BG_16COLORS,
                  0x4000);
    bgInitMapSet(0, &pvsneslibmode1_map, 2048, SC_32x32, 0x0000);

    bgInitTileSet(1, &pvsneslibfontbg2_til, &pvsneslibfontbg2_pal, 0,
                  (&pvsneslibfontbg2_tilend - &pvsneslibfontbg2_til),
                  (&pvsneslibfontbg2_palend - &pvsneslibfontbg2_pal),
                  BG_16COLORS, 0x6000);

    setPaletteColor(0, 0);

    // Enter Mode 2 (Offset-per-tile)
    setMode(BG_MODE2, 0);
    optWaveInit(2);
    setScreenOn();
    writestring(2, 8, "MODE 2 - OFFSET PER TILE");
  } else if (new_mode == 3) {
    guiInit(1, 0);

    bgInitTileSet(0, &pvsneslibmode3_til, &pvsneslibmode3_pal, 0,
                  (&pvsneslibmode3_tilend - &pvsneslibmode3_til), 256 * 2,
                  BG_256COLORS, 0x0000);

    // Copy Map to VRAM
    bgInitMapSet(0, &pvsneslibmode3_map,
                 (&pvsneslibmode3_mapend - &pvsneslibmode3_map) * 2, SC_32x32,
                 0x6000);

    bgInitTileSet(1, &pvsneslibfontbg2_til, &pvsneslibfont_pal, 0,
                  (&pvsneslibfontbg2_tilend - &pvsneslibfontbg2_til),
                  (&pvsneslibfontbg2_palend - &pvsneslibfontbg2_pal),
                  BG_16COLORS, 0x7000);

    setMode(BG_MODE3, 0);
    setScreenOn();
    writestring(2, 8, "MODE 3                  ");
  } else if (new_mode == 4) {
    guiInit(1, 0);

    bgInitTileSet(0, &pvsneslibmode3_til, &pvsneslibmode3_pal, 1,
                  (&pvsneslibmode3_tilend - &pvsneslibmode3_til), 256 * 2,
                  BG_256COLORS, 0x0000);

    // Copy Map to VRAM
    bgInitMapSet(0, &pvsneslibmode3_map,
                 (&pvsneslibmode3_mapend - &pvsneslibmode3_map) * 2, SC_32x32,
                 0x6000);

    bgInitTileSet(1, &pvsneslibfont_til, &pvsneslibfont_pal, 0,
                  (&pvsneslibfont_tilend - &pvsneslibfont_til),
                  (&pvsneslibfont_palend - &pvsneslibfont_pal), BG_16COLORS,
                  0x7000);

    setMode(BG_MODE4, 0);
    optWaveInit(4);
    setScreenOn();
    writestring(2, 8, "MODE 4 - OFFSET PER TILE");
  } else if (new_mode == 5) {
    guiInit(1, 1);

    bgInitTileSet(0, &pvsneslibmode5_til, &pvsneslibmode5_pal, 0,
                  (&pvsneslibmode5_tilend - &pvsneslibmode5_til),
                  (&pvsneslibmode5_palend - &pvsneslibmode5_pal), BG_16COLORS,
                  0x0000);

    // Copy Map to VRAM
    bgInitMapSet(0, &pvsneslibmode5_map,
                 (&pvsneslibmode5_mapend - &pvsneslibmode5_map) * 2, SC_32x32,
                 0x6000);

    bgInitTileSet(1, &pvsneslibfontm5_til, &pvsneslibfontm5_pal, 2,
                  (&pvsneslibfontm5_tilend - &pvsneslibfontm5_til),
                  (&pvsneslibfontm5_palend - &pvsneslibfontm5_pal), BG_16COLORS,
                  0x7000);

    setMode(BG_MODE5, 0);
    setScreenOn();
    writestring(1, 8, "MODE 5 | NEXT: MODE 6 OPT");

  } else if (new_mode == 6) {

    bgInitTileSet(0, &pvsneslibmode5_til, &pvsneslibmode5_pal, 0,
                  (&pvsneslibmode5_tilend - &pvsneslibmode5_til),
                  (&pvsneslibmode5_palend - &pvsneslibmode5_pal), BG_16COLORS,
                  0x0000);

    // Copy Map to VRAM
    bgInitMapSet(0, &pvsneslibmode5_map,
                 (&pvsneslibmode5_mapend - &pvsneslibmode5_map) * 2, SC_32x32,
                 0x6000);

    setMode(BG_MODE6, 0);
    optWaveInit(6);
    setScreenOn();
  }
}

//---------------------------------------------------------------------------------
int main(void) {
  // Set up global VBlank handler (before first change_mode)
  nmiSet(myVblank);

  // Load initial mode
  change_mode(mode);

  while (1) {

    unsigned short pad0 = padsDown(0);

    // If button A is pressed, advance to next mode
    if (pad0 & KEY_A) {
      mode++;
      if (mode > 6) {
        mode = 0;
      }
      change_mode(mode);
    }

    // L or R changes wave direction in OPT modes (2, 4, 6)
    if (pad0 & (KEY_L | KEY_R)) {
      if (mode == 2 || mode == 4 || mode == 6) {
        optWaveChangeDir();
      }
    }

    // Update OPT wave animation
    optWaveUpdate();

    WaitForVBlank();
  }
  return 0;
}