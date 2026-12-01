#ifndef POKEHEARTGOLD_OVERLAY_96_NAME_PLATE_H
#define POKEHEARTGOLD_OVERLAY_96_NAME_PLATE_H

#include "obj_char_transfer_types.h"
#include "sprite.h"
#include "unk_02013534.h"

typedef struct Ov96PlateText {
    TextOBJ *textObj;
    UnkStruct_02021AC8 res;
} Ov96PlateText; // 0x10

// A BG text window with its text-OBJ manager (+0x10) and the manager's VRAM offset (+0x14).
typedef struct Ov96TextWindow {
    Window window;                 // 0x00
    UnkStruct_02013910 *textMgr;   // 0x10
    u32 vramOffset;                // 0x14
} Ov96TextWindow; // 0x18

// One of the 5 name plates at Ov96 scene +0x14 (stride 0x48).
typedef struct Ov96NamePlate {
    Sprite *sprites[4];     // 0x00
    Ov96PlateText name;     // 0x10
    Ov96PlateText label;    // 0x20
    s32 active;             // 0x30
    u32 unk_34;             // 0x34
    s32 x;                  // 0x38
    s32 y;                  // 0x3C
    s32 player;             // 0x40
    u16 pose;               // 0x44
} Ov96NamePlate; // 0x48

#endif // POKEHEARTGOLD_OVERLAY_96_NAME_PLATE_H
