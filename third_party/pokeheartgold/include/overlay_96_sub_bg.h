#ifndef POKEHEARTGOLD_OVERLAY_96_SUB_BG_H
#define POKEHEARTGOLD_OVERLAY_96_SUB_BG_H

#include "constants/heap.h"

#include "bg_window.h"
#include "filesystem.h"

// Sub-screen background object (ov96_021EE5B4: Heap_Alloc(heapID, sizeof)), 0x30 bytes on DS.
typedef struct Ov96SubBg {
    enum HeapID heapId;
    BgConfig *bgConfig;
    s32 unk_8;
    NARC *narc;
    Window windows[2];
} Ov96SubBg;

Ov96SubBg *ov96_021EE5B4(s32 arg0, enum HeapID heapID);
void ov96_021EE5E0(Ov96SubBg *arg0);
void ov96_021EE60C(Ov96SubBg *arg0, BgConfig *bgConfig);
void ov96_021EE644(Ov96SubBg *arg0);
void ov96_021EE6A0(Ov96SubBg *arg0);

#endif
