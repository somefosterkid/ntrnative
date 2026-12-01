// Asm-only on the DS (asm/overlay_96_0220F3FC.s); this body is for the port.
#if defined(SDK_PORT) || defined(NONMATCHING)
#include "global.h"

#include "error_handling.h"
#include "filesystem.h"
#include "filesystem_files_def.h"
#include "overlay_96_sprite_res_man.h"
#include "overlay_96_unk_struct_ov96_0220e3f0.h"
#include "pokeathlon/pokeathlon.h"
#include "sprite.h"
#include "sprite_system.h"
#include "unk_02009D48.h"

s32 ov96_021E6104(void);
s32 ov96_021E6138(PokeathlonMonPerf *perf);
PokeathlonMonPerf *ov96_021E60C0(PokeathlonCourseData *data, s32 arg1, s32 arg2);
void ov96_021E62AC(PokeathlonCourseData *data, s32 baseY, struct UnkStruct_ov96_021E9A78 *resSrc, SpriteList *list, NNS_G2D_VRAM_TYPE vram, u16 count, u16 *pos);
Sprite *ov96_021E64F8(PokeathlonCourseData *data, Ov96SpriteSetElem *elem, struct UnkStruct_ov96_021E9A78 *resSrc, SpriteList *spriteList, s32 arg4);
void ov96_0220D554(Ov96SpriteSetElem *elem, s32 flag);
void ov96_0220F280(PokeathlonCourseData *data);
UnkStruct_ov96_0220E3F0_Cell *ov96_0220F378(PokeathlonCourseData *data, u32 arg1, u32 arg2);
void ov96_0220F4A0(UnkStruct_ov96_0220E3F0 *work);
extern s16 ov96_0221CFBC[][3][2];

void ov96_0220F4A0(UnkStruct_ov96_0220E3F0 *work) {
    s32 pos[3][2] = { 0 };
    s16 coords[3][2];
    s32 outX;
    s32 outY;
    Ov96SpriteResDesc *desc;
    Ov96SpriteSetElem *obj;
    s32 quot;
    s32 y;
    s32 x;
    s32 rem;
    PokeathlonCourseData *data;
    Ov96SpriteSetElem *sprObj;
    s32 i;
    UnkStruct_ov96_0220E3F0_Unit *unit;
    u8 *copy;
    s32 r;
    s16 *tbl;

    ReadWholeNarcMemberByIdPair(pos, NARC_a_1_7_0, 0x11);
    GF_ASSERT(work != NULL);
    GF_ASSERT(work->course != NULL);
    data = work->course;
    ov96_0220F280(data);
    for (i = 0; i < 4; i++) {
        work->entries[i].unk_E0 = (work->entries[i].unk_E0 & ~3) | (i & 3);
    }
    for (i = 0; i < 12; i++) {
        rem = i % 3;
        quot = i / 3;
        unit = &work->entries[quot].units[rem];
        sprObj = ov96_021EAA04(work->unk_20, i);
        ov96_021EAB38(sprObj, 1);
        r = ov96_021E6138(ov96_021E60C0(data, i / 3, i % 3));
        ov96_021EAF70(sprObj, pos[r - 1][0], pos[r - 1][1]);
        obj = ov96_021EAA04(work->unk_20, i);
        desc = ov96_021E8BB0(ov96_021EAA20(obj));
        ov96_0220D554(obj, 0);
        ov96_021EB10C(obj, 1.0f, 1.0f);
        tbl = ov96_0221CFBC[quot][rem];
        x = tbl[0];
        y = tbl[1];
        ov96_021EAC0C(obj, 2);
        ov96_021EAF94(obj, x, y);
        ov96_021EAF6C(obj, ov96_021E6104());
        ov96_021EB0A4(obj, x, y, &outX, &outY);
        unit->course = data;
        unit->unk_40.raw = (unit->unk_40.raw & 0xFFF0FFFF) | ((i & 0xF) << 16);
        unit->unk_45 = quot;
        unit->unk_46 = rem;
        unit->unk_4 = obj;
        unit->unk_40.raw = (unit->unk_40.raw & 0xFCFFFFFF) | ((desc->isLarge & 3) << 24);
        unit->cell = ov96_0220F378(data, quot, rem);
        unit->state = 2;
        unit->unk_40.raw = (unit->unk_40.raw & 0xFF0FFFFF) | (2 << 20);
        unit->unk_1C.x = outX << 12;
        unit->unk_1C.y = outY << 12;
        unit->unk_10.x = outX << 12;
        unit->unk_10.y = outY << 12;
        if (quot == ov96_021E5F24(data)) {
            coords[rem][0] = x;
            coords[rem][1] = y;
            Sprite_SetDrawPriority(ov96_021E64F8(data, obj, work->unk_1C, SpriteManager_GetSpriteList(work->spriteManager), 1), 4);
            ov96_021EABA8(obj, 6);
        } else {
            ov96_021EABA8(obj, 7);
        }
        if (ov96_021E5F24(data) == FALSE) {
            copy = ov96_021E8A20(PokeathlonCourse_GetDataCopyArea(data) + 0x28);
            copy[i + 4] = outX;
            copy[i + 0x10] = outY;
        }
    }
    ov96_021E62AC(data, 0, work->unk_1C, SpriteManager_GetSpriteList(work->spriteManager), 1, 3, (u16 *)coords);
}
#endif
