#include "global.h"

#include "overlay_96_unk_struct_ov96_0220e3f0.h"
#include "overlay_96_app_0221040c.h"

#include "pokeathlon/pokeathlon.h"
#include "overlay_96_sprite_res_man.h"
#include "math_util.h"
#include "sprite_system.h"
#include "unk_02005D10.h"

s32 ov96_021E6454(PokeathlonCourseData *, s32);

#if defined(SDK_PORT) || defined(NONMATCHING)
void ov96_0220DC7C(UnkStruct_ov96_0220E3F0_Hud *, Ov96HitSyncPacket *, PokeathlonCourseData *);
#else
s32 ov96_0220DC7C(UnkStruct_ov96_0220E3F0_Hud *, Ov96HitSyncPacket *, PokeathlonCourseData *);
#endif

#if defined(SDK_PORT) || defined(NONMATCHING)
void ov96_0220DEAC(UnkStruct_ov96_0220E3F0_Hud *, Ov96HitSyncPacket *, PokeathlonCourseData *);
#else
s32 ov96_0220DEAC(UnkStruct_ov96_0220E3F0_Hud *, Ov96HitSyncPacket *, PokeathlonCourseData *);
#endif

void ov96_0221013C(UnkStruct_ov96_0220E3F0_Hud *arg0, PokeathlonCourseData *arg1);

void ov96_0221013C(UnkStruct_ov96_0220E3F0_Hud *arg0, PokeathlonCourseData *arg1) {
    Ov96HitSyncPacket *data;
    UnkStruct_ov96_0220E3F0 *heap;
    u8 idx;
    s32 val;
    u16 *arr;
    data = ov96_021E8A20((u8 *)PokeathlonCourse_GetDataCopyArea(arg1) + 0xF0);
    heap = PokeathlonCourse_GetHeapAllocPtr4(arg1);
    ov96_0220DC7C(arg0, data, arg1);
    ov96_0220DEAC(arg0, data, arg1);
    idx = data->unk_1C.raw >> 30;
    arr = arg0->unk_18C;
    if (((u32)((s32)data->unk_20.raw << 25) >> 25) != arr[idx]) {
        ov96_02210390(arg0->unk_0, idx, (u32)((s32)data->unk_20.raw << 25) >> 25);
    }
    arr[idx] = (u32)((s32)data->unk_20.raw << 25) >> 25;
    val = ((u32)(data->unk_1C.raw << 2) >> 26) - 1;
    if (val <= 0) {
        val = 0;
    }
    if (val <= 0) {
        val = 0;
    }
    ov96_0221040C(heap->unk_C4, val);
    ov96_021E6454(arg1, 0x1E * ((u32)(data->unk_1C.raw << 2) >> 26));
}

#if defined(SDK_PORT) || defined(NONMATCHING)
s16 ov96_0220E6DC(int angle, int param_2);
void ov96_0220DB3C(UnkStruct_ov96_0220E3F0_HudGroup *group, s32 arg1, s32 flag);
void ov96_0220DBE8(UnkStruct_ov96_0220E3F0_HudGroup *group, s32 arg1, s16 x, s16 y);
void ov96_0220DBCC(UnkStruct_ov96_0220E3F0_HudGroup *group, f32 scale);
void ov96_0220DC38(u32 param_1);
void ov96_0220D428(UnkStruct_ov96_0220E3F0_6A8 *param_1, u8 param_2, u8 param_3);

void ov96_0220DC7C(UnkStruct_ov96_0220E3F0_Hud *hud, Ov96HitSyncPacket *packet, PokeathlonCourseData *data) {
    u8 localPlayer = ov96_021E5F24(data);
    UnkStruct_ov96_0220E3F0 *work = PokeathlonCourse_GetHeapAllocPtr4(data);
    s32 i;

    for (i = 0; i < 2; i++) {
        UnkStruct_ov96_0220E3F0_HudGroup *group = &hud->groups[i];
        Ov96HitPlayerBits *bits = &packet->players[i];
        s16 xa = (bits->x * 8) / 2;
        s16 x;
        s32 right;
        s16 y;

        if (bits->kind == 2) {
            xa = (s16)(xa + 0x1e0);
        }
        x = xa;
        right = xa >= 0x120;
        if (right) {
            x = (s16)(x - 0x120);
        }
        y = ov96_0220E6DC(xa, bits->grade);
        if (bits->kind == 0) {
            ov96_0220DB3C(group, 2, 0);
            ManagedSprite_SetDrawFlag(group->unk_10, 0);
            ManagedSprite_SetDrawFlag(group->unk_14, 0);
        } else if (bits->kind >= 3 && group->unk_18.bits.state < 3) {
            ov96_0220DB3C(group, 2, 0);
            ov96_0220DBE8(group, bits->kind, y, (s16)(x - 0x28));
            if (bits->player == localPlayer) {
                ov96_0220D428(&work->unk_6A8, 4, 4);
                ov96_0220DC38(bits->kind);
            } else {
                ManagedSprite_SetDrawFlag(group->unk_10, 0);
            }
            PlaySE(0x8c4);
        } else if (bits->kind == 1) {
            ov96_0220DB3C(group, right, 1);
            ManagedSprite_SetDrawFlag(group->unk_10, 0);
            ManagedSprite_SetDrawFlag(group->unk_14, 0);
        }
        if (group->unk_18.bits.state == 0 && bits->kind == 1) {
            group->unk_18.bits.angle = 0;
            ov96_0220DBCC(group, 1.2f);
            PlaySE(0x8c3);
        }
        if (bits->kind == 1 || bits->kind == 2) {
            f32 scale;

            if (right && y > 0x10) {
                ManagedSprite_SetAnimNoRestart(group->unk_0[right + 2], 1);
            }
            scale = (f32)(GF_SinDeg((u16)group->unk_18.bits.angle) / 18) / 4096.0f + 1.2f;
            group->unk_18.bits.angle += 10;
            ov96_0220DBCC(group, scale);
            ManagedSprite_SetPositionXYWithSubscreenOffset(group->unk_0[right], y, (s16)(x - 0x28), FX32_CONST(480));
            ManagedSprite_SetPositionXYWithSubscreenOffset(group->unk_0[right + 2], y, x, FX32_CONST(480));
        }
        group->unk_18.bits.state = bits->kind;
    }
}

typedef struct Ov96HudSortEntry {
    u8 y;
    Ov96SpriteSetElem *elem;
} Ov96HudSortEntry;

void ov96_021EB06C(Ov96SpriteSetElem *elem, s32 x, s32 y, s32 *outX, s32 *outY);
void ov96_021EB01C(Ov96SpriteSetElem *elem, s32 x, s32 y, s32 flag);
void ov96_021EB10C(Ov96SpriteSetElem *elem, f32 sx, f32 sy);
void ov96_021EAB38(Ov96SpriteSetElem *elem, s32 flag);
void ov96_021EAC0C(Ov96SpriteSetElem *elem, s32 state);
void ov96_021EABA8(Ov96SpriteSetElem *elem, u32 priority);
void ov96_0220D52C(UnkStruct_ov96_0220E3F0_ScaleAnim *anim, void *obj);
void ov96_0220D554(Ov96SpriteSetElem *elem, s32 flag);
s32 ov96_0220E8C0(UnkStruct_ov96_0220E3F0_Cell *cell, s32 counter, f32 *scale);
u16 ov96_0220F3B4(UnkStruct_ov96_0220E3F0_Cell *cell);
UnkStruct_ov96_0220E3F0_Cell *ov96_0220F378(PokeathlonCourseData *data, u32 entry, u32 unit);
s32 ov96_0220DE90(void *a, void *b);

void ov96_0220DEAC(UnkStruct_ov96_0220E3F0_Hud *hud, Ov96HitSyncPacket *packet, PokeathlonCourseData *data) {
    Ov96HudSortEntry entries[12] = { 0 };
    UnkStruct_ov96_0220E3F0 *work = PokeathlonCourse_GetHeapAllocPtr4(data);
    s32 i;

    for (i = 0; i < 12; i++) {
        UnkStruct_ov96_0220E3F0_HudSlot *slot = &hud->slots[i];
        Ov96SpriteSetElem *obj = ov96_021EAA04(work->unk_20, i);
        u8 val;
        s32 x;
        s32 y;
        s32 sx;
        s32 sy;
        u8 visible;
        f32 scale;
        u32 dirBits;

        GF_ASSERT(slot != NULL);
        GF_ASSERT(obj != NULL);
        val = packet->y[i];
        ov96_021EB0A4(obj, packet->x[i], val, &x, &y);
        entries[i].y = val;
        entries[i].elem = obj;
        visible = (packet->unk_20.bits.hitsB >> i) & 1;
        if (visible == 1 && slot->unk_18.bits.shown == 0) {
            ov96_0220D554(obj, 1);
            slot->unk_18.bits.shrinking = 1;
            slot->unk_18.bits.timer = 6;
            slot->scale = FX32_ONE;
            PlaySE(0x89E);
        } else if (visible == 0 && slot->unk_18.bits.shown == 1) {
            ManagedSprite_SetPositionXYWithSubscreenOffset(slot->sprite, x, y, FX32_CONST(480));
            ManagedSprite_SetDrawFlag(slot->sprite, 1);
            ManagedSprite_ResetSpriteAnimCtrlState(slot->sprite);
            ov96_0220D554(obj, 0);
            ov96_021EB10C(obj, 1.0f, 1.0f);
            ov96_021EAB38(obj, 1);
            slot->unk_18.bits.shrinking = 0;
            PlaySE(0x8B6);
        }
        slot->unk_18.bits.shown = visible;
        if (slot->unk_18.bits.shrinking) {
            slot->unk_18.bits.timer--;
            if (slot->unk_18.bits.timer == 0) {
                ov96_021EAB38(obj, 0);
            } else {
                slot->scale -= 0x19A;
                scale = slot->scale / 4096.0f;
                ov96_021EB10C(obj, scale, scale);
                ov96_021EB06C(obj, packet->x[i], packet->y[i], &sx, &sy);
                if (sy >= 0xB4) {
                    y = val + 4 * (6 - slot->unk_18.bits.timer);
                    ov96_021EB01C(obj, x, y, 1);
                }
            }
        } else {
            dirBits = (packet->unk_1C.bits.dirs >> (i * 2)) & 3;
            ov96_021EB01C(obj, x, y, 1);
            ov96_021EAC0C(obj, dirBits + 1);
            if ((packet->unk_20.bits.hitsA >> i) & 1) {
                s32 entry = i / 3;
                UnkStruct_ov96_0220E3F0_Cell *cell = ov96_0220F378(data, entry, i % 3);

                if (entry == ov96_021E5F24(data) && slot->unk_18.bits.bouncing == 0 && slot->unk_18.bits.ringing == 0) {
                    if (cell->unk_2 == 0) {
                        PlaySE(0x5F3);
                    } else {
                        PlaySE(0x8C5);
                    }
                }
                if (cell->unk_2 == 0) {
                    ov96_0220D52C(&slot->anim, obj);
                    slot->unk_18.bits.ringing = 1;
                } else {
                    slot->unk_18.bits.bouncing = 1;
                }
            } else {
                slot->unk_18.bits.ringing = 0;
            }
            if (slot->unk_18.bits.bouncing) {
                UnkStruct_ov96_0220E3F0_Cell *cell = ov96_0220F378(data, i / 3, i % 3);

                ov96_021EB01C(obj, x, y + ov96_0220E8C0(cell, slot->unk_18.bits.counter, &scale), 0);
                ov96_021EB10C(obj, scale, scale);
                slot->unk_18.bits.counter++;
                if (slot->unk_18.bits.counter > ov96_0220F3B4(cell)) {
                    slot->unk_18.bits.bouncing = 0;
                    slot->unk_18.bits.counter = 0;
                    ov96_021EB01C(obj, x, y, 0);
                    ov96_021EB10C(obj, 1.0f, 1.0f);
                }
            }
        }
    }
    MATH_QSort(entries, 12, sizeof(entries[0]), ov96_0220DE90, NULL);
    for (i = 0; i < 12; i++) {
        GF_ASSERT(entries[i].elem != NULL);
        ov96_021EABA8(entries[i].elem, i + 7);
    }
}
#endif
