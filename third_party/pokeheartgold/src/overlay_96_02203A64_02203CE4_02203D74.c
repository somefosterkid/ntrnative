#include "global.h"
#include "overlay_96_ov96_sprite_mgr.h"
#include "pokeathlon/pokeathlon.h"
#include "overlay_96_ov96_pic_panel.h"
#include "overlay_96_unk_struct_ov96_021e9a78.h"

#if defined(SDK_PORT) || defined(NONMATCHING)
#include "pokeathlon/pokeathlon.h"

#include "overlay_96_ov96_pic_panel.h"
#include "overlay_96_unk_struct_ov96_021e9a78.h"

void ov96_02203D74(Ov96PicPanel *panel, Ov96SpriteMgr *mgr, UnkStruct_ov96_021E9A78 *resSrc) {
    u16 pos[3][2];
    s32 i;

    for (i = 0; i < 3; i++) {
        VecFx32 *objPos = ov96_021EB594(panel->picObjs[i]);

        pos[i][0] = objPos->x / 4096;
        pos[i][1] = objPos->y / 4096;
    }
    ov96_021E62AC(panel->course, 0, resSrc, mgr->spriteList, NNS_G2D_VRAM_TYPE_2DSUB, 3, pos[0]);
}
#else


void ov96_02203D74(Ov96PicPanel *arg0, Ov96SpriteMgr *arg1, UnkStruct_ov96_021E9A78 *arg2);

void ov96_02203D74(Ov96PicPanel *arg0, Ov96SpriteMgr *arg1, UnkStruct_ov96_021E9A78 *arg2) {
    s32 sp18[3];
    u8 *new_var[2];
    UnkStruct_ov96_021E9A78 *sp10;
    Ov96SpriteMgr *spC;
    s32 temp_r2;
    s32 temp_r1;
    s32 temp_r1_2;
    s32 var_r6;
    void *temp_r0;
    void *var_r4;
    new_var[1] = (u8 *)sp18;
    spC = arg1;
    sp10 = arg2;
    var_r6 = 0;
    var_r4 = arg0;
    new_var[0] = new_var[1];
    do {
        temp_r0 = ov96_021EB594(*((void **)(((u8 *)var_r4) + 0x54)));
        temp_r1 = *((s32 *)temp_r0);
        temp_r2 = temp_r1 / 4096;
        *((s16 *)new_var[1]) = (s16)temp_r2;
        temp_r1_2 = *((s32 *)(((u8 *)temp_r0) + 4));
        *((s16 *)(((u8 *)new_var[1]) + 2)) = (s16)(temp_r1_2 / 4096);
        ov96_021E634C(*((void **)(((u8 *)arg0) + 4)), 0, sp10, spC, NNS_G2D_VRAM_TYPE_2DSUB, 3, (u16 *)new_var[0]);
        var_r4 += 4;
        new_var[1] += 4;
        var_r6 += 1;
    } while (var_r6 < 3);
}
#endif
