#ifndef GUI_H_
#define GUI_H_

#include <snes.h>

void writestring(u8 x, u8 y, const char *text);
void guiInit(u8 bg, u8 hires);
void guiVblank(void);

#endif
