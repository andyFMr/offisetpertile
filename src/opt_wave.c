/*---------------------------------------------------------------------------------

    Offset-Per-Tile Wave Effect Module — Implementation

    In modes 2, 4, and 6, BG3's tilemap is repurposed as a per-column
    scroll offset table. We fill a buffer with sine-wave offsets each
    frame and DMA it to VRAM during VBlank.

    OPT entry format (16-bit):
      Bit 15: Mode 4 only — direction (0=H, 1=V)
      Bit 14: Override scroll for BG2
      Bit 13: Override scroll for BG1
      Bits 9-0: 10-bit scroll value

    Modes 2 and 6 use two rows (H + V).
    Mode 4 uses one row (each entry is H or V via bit 15).

---------------------------------------------------------------------------------*/

#include "opt_wave.h"

/* 64 entries: [0..31] = H offsets (row 0), [32..63] = V offsets (row 1) */
u16 opt_buf[64];
u8 opt_update;
u8 opt_active;
OptWaveParams opt_wave;

void optWaveInit(u8 snes_mode) {
    u16 i;

    opt_wave.amp = 10;
    opt_wave.freq = 0x0C00;
    opt_wave.phase = 0;
    opt_wave.speed = 0x0300;
    opt_wave.dir = OPT_DIR_V;
    opt_wave.snes_mode = snes_mode;

    for (i = 0; i < 64; i++) {
        opt_buf[i] = 0;
    }

    /* Configure BG3 tilemap address for OPT data */
    bgSetMapPtr(2, OPT_BG3_VRAM_ADDR, SC_32x32);

    /* BG3 scroll to (0,0) so the PPU reads from the start of the tilemap.
       Write-twice registers: low byte then high byte. */
    REG_BG3HOFS = 0;
    REG_BG3HOFS = 0;
    REG_BG3VOFS = 0;
    REG_BG3VOFS = 0;

    /* Initial DMA to clear the OPT area in VRAM (during forced blank) */
    if (snes_mode == 4) {
        dmaCopyVram((u8 *)opt_buf, OPT_BG3_VRAM_ADDR, 64);
    } else {
        dmaCopyVram((u8 *)opt_buf, OPT_BG3_VRAM_ADDR, 128);
    }

    opt_active = 1;
    opt_update = 0;
}

void optWaveStop(void) {
    opt_active = 0;
    opt_update = 0;
}

void optWaveUpdate(void) {
    u16 i;
    u16 phase_acc;
    s16 disp;
    u8 angle;
    u8 amp_idx;

    if (!opt_active) return;

    amp_idx = opt_wave.amp & 0x1F;
    phase_acc = opt_wave.phase;

    if (opt_wave.snes_mode == 4) {
        /* Mode 4: single row, bit 15 selects H (0) or V (1) */
        for (i = 0; i < 32; i++) {
            angle = (phase_acc >> 8) & 0xFF;
            disp = sine_lut_2d[amp_idx][angle];

            if (opt_wave.dir == OPT_DIR_V) {
                /* Bit 15 = 1 (vertical), bit 13 = 1 (override BG1) */
                opt_buf[i] = (u16)(0xA000 | (disp & 0x03FF));
            } else {
                /* Bit 15 = 0 (horizontal), bit 13 = 1 (override BG1) */
                opt_buf[i] = (u16)(0x2000 | (disp & 0x03FF));
            }

            phase_acc += opt_wave.freq;
        }
    } else {
        /* Modes 2 and 6: two rows — H at [0..31], V at [32..63] */
        for (i = 0; i < 32; i++) {
            angle = (phase_acc >> 8) & 0xFF;
            disp = sine_lut_2d[amp_idx][angle];

            /* Horizontal row */
            if (opt_wave.dir == OPT_DIR_H || opt_wave.dir == OPT_DIR_HV) {
                opt_buf[i] = (u16)(0x2000 | (disp & 0x03FF));
            } else {
                opt_buf[i] = 0;
            }

            /* Vertical row */
            if (opt_wave.dir == OPT_DIR_V || opt_wave.dir == OPT_DIR_HV) {
                opt_buf[32 + i] = (u16)(0x2000 | (disp & 0x03FF));
            } else {
                opt_buf[32 + i] = 0;
            }

            phase_acc += opt_wave.freq;
        }
    }

    opt_wave.phase += opt_wave.speed;
    opt_update = 1;
}

void optWaveVblank(void) {
    if (!opt_update) return;

    if (opt_wave.snes_mode == 4) {
        dmaCopyVram((u8 *)opt_buf, OPT_BG3_VRAM_ADDR, 64);
    } else {
        dmaCopyVram((u8 *)opt_buf, OPT_BG3_VRAM_ADDR, 128);
    }
    opt_update = 0;
}

void optWaveChangeDir(void) {
    if (opt_wave.snes_mode == 4) {
        /* Mode 4: toggle H <-> V */
        if (opt_wave.dir == OPT_DIR_H) {
            opt_wave.dir = OPT_DIR_V;
        } else {
            opt_wave.dir = OPT_DIR_H;
        }
    } else {
        /* Modes 2 and 6: cycle H -> V -> HV -> H */
        opt_wave.dir++;
        if (opt_wave.dir > OPT_DIR_HV) {
            opt_wave.dir = OPT_DIR_H;
        }
    }
}
