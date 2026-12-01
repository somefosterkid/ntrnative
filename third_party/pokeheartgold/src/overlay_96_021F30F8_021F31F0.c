#include "global.h"

#include "error_handling.h"
#include "sprite.h"
#include "overlay_96_arena_cpu.h"
#include "overlay_96_ov96_sprite_mgr.h"



extern Ov96ArenaSpawn *ov96_0221DBC8[];

void ov96_021F31F0(void *arg0, u8 arg1);

void ov96_021F31F0(void *arg0, u8 arg1) {
    s32 i;
    VecFx32 pos;
    Sprite *sprite;
    Ov96ArenaItemSlots *slots;
    Ov96ArenaItemSlot *slot;
    Ov96ArenaSpawn *spawn;

    slots = arg0;
    i = 0;
    spawn = ov96_0221DBC8[arg1];
    do {
        if (spawn->kind != 0) {
            slot = &slots->slot[slots->next];
            if (slot->used == 1) {
                GF_AssertFail();
            }
            slot->used = 1;
            slot->kind = arg1;
            slot->spawn = spawn;
            sprite = ov96_021EB5B8(slots->slot[slots->next].obj);
            ov96_021EB52C(slots->slot[slots->next].obj, 1, 1);
            Sprite_SetAnimCtrlSeq(sprite, spawn->kind - 1);
            pos.z = 0;
            pos.x = spawn->x << 0xC;
            pos.y = spawn->y << 0xC;
            Sprite_SetMatrix(sprite, &pos);
            slots->next = (slots->next + 1) % 8;
        }
        i += 1;
        spawn++;
    } while (i < 4);
}
