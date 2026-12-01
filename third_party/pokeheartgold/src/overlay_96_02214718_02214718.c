#include "global.h"

#include "pokeathlon/pokeathlon.h"

#include "sprite.h"

#include "overlay_96_ov96_course_hud.h"
#include "overlay_96_unk_struct_ov96_021e9a78.h"

#include "overlay_96_ov96_sprite_mgr.h"

Sprite *ov96_021EA2C4(UnkStruct_ov96_021E9A78 *res, SpriteList *list, s32 arg2, enum HeapID heapID);

#if defined(SDK_PORT)

extern const VecFx32 ov96_0221D660;
extern const VecFx32 ov96_0221D66C;
extern const u8 ov96_0221D648[2];
extern const u8 ov96_0221D64C[2];

void ov96_02214718(Ov96SpriteMgr *mgr, Ov96CourseHud *hud, UnkStruct_ov96_021E9A78 *res);

void ov96_02214718(Ov96SpriteMgr *mgr, Ov96CourseHud *hud, UnkStruct_ov96_021E9A78 *res) {
    VecFx32 pos1 = ov96_0221D660;
    VecFx32 pos2 = ov96_0221D66C;
    VecFx32 pos;
    struct Ov96Obj *obj;
    u8 i;

    obj = ov96_021EB3E4(mgr, 0, 2, 0x66, 9);
    ov96_021EB52C(obj, 1, 1);
    ov96_021EB588(obj, &pos1);
    ov96_021EB564(obj, ov96_021E5F24(hud->course) + 1);
    obj = ov96_021EB3E4(mgr, 0, 2, 0x66, 0xA);
    ov96_021EB52C(obj, 1, 1);
    ov96_021EB588(obj, &pos2);
    ov96_021EB564(obj, 5);
    hud->unk_4C = obj;
    for (i = 0; i < 2; i++) {
        hud->digits[i] = ov96_021EA2C4(res, mgr->spriteList, 0, hud->heapID);
        Sprite_SetDrawFlag(hud->digits[i], 1);
        pos.x = ov96_0221D648[i] << 12;
        pos.y = 0x280000;
        pos.z = 0;
        Sprite_SetMatrix(hud->digits[i], &pos);
        Sprite_SetAnimCtrlSeq(hud->digits[i], ov96_0221D64C[i]);
    }
}
#else
extern s32 ov96_0221D648;

extern u8 ov96_0221D64C[];

extern s32 ov96_0221D660;

extern s32 ov96_0221D66C;

void ov96_02214718(Ov96SpriteMgr *arg0, Ov96CourseHud *arg1, UnkStruct_ov96_021E9A78 *arg2, s32 arg3) {
    s32 sp14[6];
    s32 sp8[3];
    UnkStruct_ov96_021E9A78 *sp4;
    Sprite *temp_r0_3;
    struct Ov96Obj *temp_r0;
    struct Ov96Obj *temp_r0_2;
    u8 var_r4;
#if !(defined(SDK_PORT) || defined(NONMATCHING))
    void *temp_r5;
#endif

    sp4 = arg2;
    *(VecFx32 *)(&sp14[3]) = *(VecFx32 *)(&ov96_0221D660);
    *(VecFx32 *)(&sp14[0]) = *(VecFx32 *)(&ov96_0221D66C);
    temp_r0 = ov96_021EB3E4(arg0, 0, 2, 0x66, 9);
    ov96_021EB52C(temp_r0, 1, 1);
    ov96_021EB588(temp_r0, (VecFx32 *)&sp14[3]);
    ov96_021EB564(temp_r0, ov96_021E5F24(arg1->course) + 1);
    temp_r0_2 = ov96_021EB3E4(arg0, 0, 2, 0x66, 0xA);
    ov96_021EB52C(temp_r0_2, 1, 1);
    ov96_021EB588(temp_r0_2, (VecFx32 *)&sp14[0]);
    ov96_021EB564(temp_r0_2, 5);
    arg1->unk_4C = temp_r0_2;
    var_r4 = 0;
    do {
#if defined(SDK_PORT) || defined(NONMATCHING)
        temp_r0_3 = ov96_021EA2C4(sp4, ov96_021EB5E8(arg0), 0, arg1->heapID);
        arg1->digits[var_r4] = temp_r0_3;
        Sprite_SetDrawFlag(temp_r0_3, 1);
        sp8[0] = *(u8 *)(((u8 *)&ov96_0221D648) + var_r4) << 0xC;
        sp8[1] = 0x280000;
        sp8[2] = 0;
        Sprite_SetMatrix(arg1->digits[var_r4], (VecFx32 *)&sp8[0]);
        Sprite_SetAnimCtrlSeq(arg1->digits[var_r4], ov96_0221D64C[var_r4]);
#else
        temp_r5 = (u8 *)arg1 + (var_r4 * 4);
        temp_r0_3 = ov96_021EA2C4(sp4, ov96_021EB5E8(arg0), 0, arg1->heapID);
        *(Sprite **)((u8 *)temp_r5 + 8) = temp_r0_3;
        Sprite_SetDrawFlag(temp_r0_3, 1);
        sp8[0] = *(u8 *)(((u8 *)&ov96_0221D648) + var_r4) << 0xC;
        sp8[1] = 0x280000;
        sp8[2] = 0;
        Sprite_SetMatrix(*(Sprite **)((u8 *)temp_r5 + 8), (VecFx32 *)&sp8[0]);
        Sprite_SetAnimCtrlSeq(*(Sprite **)((u8 *)temp_r5 + 8), ov96_0221D64C[var_r4]);
#endif
        var_r4 += 1;
    } while ((u32)var_r4 < 2U);
}
#endif
