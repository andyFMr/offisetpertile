#include "gui.h"

/*---------------------------------------------------------------------------------
    DMA Text System
    Supports normal (256px) and hi-res (512px, Mode 5/6) text rendering.
    In hi-res mode, each character is written twice in the tilemap —
    the PPU interlaces main/sub screen columns to form the full 512px image.
---------------------------------------------------------------------------------*/

#define TEXT_MAP_VRAM 0x7800
#define TILE_ADDR(x, y) (TEXT_MAP_VRAM + (y) * 32 + (x))

u16 bg_text_buffer[32 * 32];
u8 text_update = 0;
u8 gui_hires = 0;

void guiVblank(void) {
  if (text_update) {
    // Copy 2KB buffer to BG map VRAM
    dmaCopyVram((u8 *)bg_text_buffer, TEXT_MAP_VRAM, 2048);
    text_update = 0;
  }
}

void fillTileBuf(u16 *buf, const char *text, u8 maxlen) {
  u8 i;
  i = 0;
  while (i < maxlen && text[i]) {
    buf[i] = (text[i] - 32) | 0x2000;
    i++;
  }
  while (i < maxlen) {
    buf[i] = 0x2000;
    i++;
  }
}

void writestring(u8 x, u8 y, const char *text) {
  u16 *ptr;

  if (gui_hires) {
    /* Hi-res mode (Mode 5): gfx4snes -M 5 splits each 8x8 glyph into
       two tiles (left half + right half).*/
    ptr = &bg_text_buffer[y * 32 + (x * 2)];
    while (*text) {
      u16 base = (u16)(*text - 32);
      *ptr = (base * 2) | 0x2000;
      ptr++;
      text++;
    }
  } else {
    /* Normal mode: 1 tile = 1 character position */
    ptr = &bg_text_buffer[y * 32 + x];
    while (*text) {
      *ptr = (*text - 32) | 0x2000;
      ptr++;
      text++;
    }
  }
  text_update = 1;
}

void u16ToStrPad(u16 val, char *buf) {
  char tmp[6];
  u8 i, len;

  if (val == 0) {
    buf[0] = '0';
    len = 1;
  } else {
    len = 0;
    while (val > 0 && len < 5) {
      tmp[len] = '0' + (val % 10);
      val = val / 10;
      len++;
    }
    for (i = 0; i < len; i++) {
      buf[i] = tmp[len - 1 - i];
    }
  }
  while (len < 5) {
    buf[len] = ' ';
    len++;
  }
  buf[5] = 0;
}

void guiInit(u8 bg, u8 hires) {
  gui_hires = hires;
  u16 i;
  for (i = 0; i < 32 * 32; i++) {
    bg_text_buffer[i] = 0x2000;
  }

  bgInitMapSet(bg, (u8 *)bg_text_buffer, 2048, SC_32x32, TEXT_MAP_VRAM);
}
