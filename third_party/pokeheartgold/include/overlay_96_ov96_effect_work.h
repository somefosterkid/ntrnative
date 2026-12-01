#ifndef POKEHEARTGOLD_OVERLAY_96_OV96_EFFECT_WORK_H
#define POKEHEARTGOLD_OVERLAY_96_OV96_EFFECT_WORK_H

#include "constants/heap.h"

#include "overlay_96_ov96_sprite_mgr.h"

#define OV96_EFFECT_LANES   3
#define OV96_EFFECT_ENTRIES 5

// One effect sprite slot of a lane.
typedef struct Ov96EffectEntry {
    u32 active;          // 0x0
    struct Ov96Obj *obj; // 0x4
} Ov96EffectEntry; // size 0x8 on the DS

// A lane: a ring of sprite slots; next is the slot the next effect is started in.
typedef struct Ov96EffectLane {
    Ov96EffectEntry entries[OV96_EFFECT_ENTRIES]; // 0x00
    u32 next;                                     // 0x28
} Ov96EffectLane; // size 0x2C on the DS

// The 0x84 object allocated by ov96_021FC618 (UnkStruct_ov96_021F94A8.unk_DC).
typedef struct Ov96EffectWork {
    Ov96EffectLane lanes[OV96_EFFECT_LANES]; // 0x00
} Ov96EffectWork; // size 0x84 on the DS

Ov96EffectWork *ov96_021FC618(enum HeapID heapID);
void ov96_021FC630(Ov96EffectWork *work, Ov96SpriteMgr *mgr, u8 vram);
void ov96_021FC690(Ov96EffectWork *work);
void ov96_021FC698(Ov96EffectWork *work, u32 lane, VecFx32 *pos);
void ov96_021FC6EC(Ov96EffectWork *work, u32 lane, s32 dy);
void ov96_021FC758(Ov96EffectEntry *entry);

#endif
