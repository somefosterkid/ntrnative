#ifndef OVERLAY_96_OV96_CB_TABLE_H
#define OVERLAY_96_OV96_CB_TABLE_H

#include "global.h"

typedef s16 (*Ov96_CbFn)(u16);

/* asm data at 0x0221D9C8: 9 code pointers (ov96_0221A640 .. ov96_0221A720) then a 0 terminator word */
extern Ov96_CbFn ov96_0221D9C8[10];

#endif
