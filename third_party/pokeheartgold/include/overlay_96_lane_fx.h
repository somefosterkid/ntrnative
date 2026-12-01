#ifndef POKEHEARTGOLD_OVERLAY_96_LANE_FX_H
#define POKEHEARTGOLD_OVERLAY_96_LANE_FX_H

#include "global.h"

struct Ov96Obj;
struct Ov96SpriteSetElem;

// The jump/hop animation record of a lane row (UnkStruct_ov96_021FAB24 at +0x24, ov96_021FA83C).
typedef struct Ov96LaneAnim {
    struct Ov96SpriteSetElem *fx; // 0x00
    s32 mode;                     // 0x04 lane state (4 = done)
    s32 phase;                    // 0x08
    u8 frame;                     // 0x0C
    u8 hop;                       // 0x0D
    u8 spin;                      // 0x0E
    u8 pad_0F;
    s32 baseX;                    // 0x10
    s32 baseY;                    // 0x14
    s32 jumpY;                    // 0x18
    s32 shadowY;                  // 0x1C
    struct Ov96Obj *obj44;        // 0x20
    struct Ov96Obj *obj48;        // 0x24
    struct Ov96Obj *obj4C;        // 0x28
    f32 topSpeed;                 // 0x2C
    f32 accel;                    // 0x30
    u8 kind;                      // 0x34
    u8 pad_35[0x3];
    u16 unk_38;                   // 0x38
    u16 unk_3A;                   // 0x3A
    u16 unk_3C;                   // 0x3C
    u16 unk_3E;                   // 0x3E
} Ov96LaneAnim;

// sizeof(Ov96LaneAnim) == 0x40 on the DS

// One digit effect (ov96_021FBE54..FBF5C): two sprite objects and active/flag words.
typedef struct Ov96Digit {
    u32 active;           // 0x00
    struct Ov96Obj *obj0; // 0x04
    struct Ov96Obj *obj1; // 0x08
    u32 flag;             // 0x0C
} Ov96Digit;

// sizeof(Ov96Digit) == 0x10 on the DS

typedef struct Ov96DigitSet {
    Ov96Digit *digits; // ring of 4
    s32 head;
} Ov96DigitSet;

// The 0xC24-byte object UnkStruct_ov96_021F94A8.unk_D8 (ov96_021FC028).
typedef struct Ov96LaneFx {
    Ov96DigitSet sets[3]; // 0x000
    u8 data[0x600];       // 0x018 NARC a/2/2/6 member
    u8 flags[3][0x200];   // 0x618
    s32 last[3];          // 0xC18
} Ov96LaneFx;

// sizeof(Ov96LaneFx) == 0xc24 on the DS

#endif // POKEHEARTGOLD_OVERLAY_96_LANE_FX_H
