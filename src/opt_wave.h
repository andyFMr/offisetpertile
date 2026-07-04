/*---------------------------------------------------------------------------------

    Offset-Per-Tile Wave Effect Module — Header
    Manipulates BG3 tilemap as OPT offset table for modes 2, 4, and 6.

---------------------------------------------------------------------------------*/
#ifndef OPT_WAVE_H_
#define OPT_WAVE_H_

#include <snes.h>

#define OPT_MAX_COLUMNS 32
#define OPT_BG3_VRAM_ADDR 0x6800
#define OPT_MAX_AMP 31

#define OPT_DIR_H 0
#define OPT_DIR_V 1
#define OPT_DIR_HV 2

typedef struct {
  u16 amp;
  u16 freq;
  u16 phase;
  u16 speed;
  u8 dir;
  u8 snes_mode;
} OptWaveParams;

extern OptWaveParams opt_wave;
extern u8 opt_active;

extern const s16 sine_lut_2d[32][256];

void optWaveInit(u8 snes_mode);
void optWaveUpdate(void);
void optWaveVblank(void);
void optWaveChangeDir(void);
void optWaveStop(void);

#endif
