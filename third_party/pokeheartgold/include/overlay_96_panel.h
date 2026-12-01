#ifndef POKEHEARTGOLD_OVERLAY_96_PANEL_H
#define POKEHEARTGOLD_OVERLAY_96_PANEL_H

#include "constants/heap.h"

#include "overlay_96_name_plate.h"
#include "unk_02013534.h"

struct Ov96Obj;
struct Ov96SpriteMgr;

// One participant row of the panel: a frame and three digit objects, the player name and the value.
typedef struct Ov96PanelRow {
    struct Ov96Obj *objs[4]; // 0x00 frame, then the three digits
    Ov96PlateText name;      // 0x10
    s32 value;               // 0x20
    s32 y;                   // 0x24
} Ov96PanelRow; // 0x28

// The 0xC4-byte text panel (ov96_021F8EB0).
typedef struct Ov96Panel {
    enum HeapID heapID;              // 0x00
    struct Ov96SpriteMgr *spriteMgr; // 0x04
    UnkStruct_02013534 *fontSystem;  // 0x08
    Ov96TextWindow window;           // 0x0C
    Ov96PanelRow rows[4];            // 0x24
} Ov96Panel; // 0xC4

#endif // POKEHEARTGOLD_OVERLAY_96_PANEL_H
