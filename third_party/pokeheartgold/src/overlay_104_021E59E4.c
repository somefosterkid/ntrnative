#include "global.h"

#include "constants/heap.h"

#include "camera.h"
#include "gf_3d_render.h"
#include "overlay_manager.h"
#include "screen_fade.h"
#include "sound_02004A44.h"
#include "unk_02005D10.h"
#include "unk_02026E30.h"
#include "unk_0208805C.h"
#include "overlay_104_ov104_app.h"

void ov104_021E5BEC(ov104_App *);

s32 ov104_021E5E78(ov104_Slot *, s32);

s32 ov104_021E5EB0(s32, s32);

extern VecFx32 ov104_021E5EFC;

extern MtxFx33 ov104_021E5F3C;

BOOL ov104_021E59E4(OverlayManager *man, s32 *state);

BOOL ov104_021E59E4(OverlayManager *man, s32 *state) {
    MtxFx33 sp18;
    VecFx32 spC;
    VecFx32 sp0;
    ov104_Slot *temp_r4;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 var_r7;
    u8 var_r2;
    void *temp_r1;
    NNSG3dAnmObj *anm;
    ov104_App *temp_r5;

    temp_r5 = OverlayManager_GetData(man);
    temp_r4 = &temp_r5->slots[temp_r5->pad_d[0]];
    temp_r0 = *state;
    var_r7 = 0;
    switch (temp_r0) {
    case 0:
        if (ov104_021E5E78(temp_r4, temp_r5->pad_d[0]) != 0) {
            ov104_021E5EB0(*((u8 *)&((ov104_App *)temp_r5)->pad_d[0]), 0x95);
            *state += 1;
        }
        break;
    case 1:
        if (IsPaletteFadeFinished() != 0) {
            *((u8 *)&((ov104_App *)temp_r5)->pad_d[0]) = (u8)(*((u8 *)&((ov104_App *)temp_r5)->pad_d[0]) + 1);
            *((u8 *)&((ov104_App *)temp_r5)->pad_d[1]) = (u8)(*((u8 *)&((ov104_App *)temp_r5)->pad_d[1]) + 1);
            if ((u32) *((u8 *)&((ov104_App *)temp_r5)->pad_d[1]) >= 3U) {
                var_r7 = 1;
            } else {
                ov104_021E5BEC(temp_r5);
                App_StartScreenFade(0U, HEAP_ID_149);
                *state = 0;
            }
        }
        break;
    }
    if (temp_r4->animObjs[0]->frame == 0) {
        PlaySE((u16) * (s32 *)(*((u8 **)&((ov104_App *)temp_r5)->table) + (*((u8 *)&((ov104_App *)temp_r5)->pad_d[0]) * 4)));
        if (*((u8 *)&((ov104_App *)temp_r5)->pad_d[0]) == 2) {
            Sound_SetSceneAndPlayBGM(0x44U, 0x447U, 1);
        }
    }
    var_r2 = 0;
    do {
        anm = temp_r4->animObjs[var_r2];
        temp_r0_2 = anm->frame + 0x1000;
        if (temp_r0_2 < (s32)(*(u16 *)((u8 *)anm->resAnm + 4) << 0xC)) {
            anm->frame = temp_r0_2;
        }
        var_r2 += 1;
    } while ((u32)var_r2 < 2U);
    sp18 = ov104_021E5F3C;
    spC = ov104_021E5EFC;
    temp_r1 = &sp0;
    ((VecFx32 *)temp_r1)->x = 0;
    ((VecFx32 *)temp_r1)->y = 0;
    ((VecFx32 *)temp_r1)->z = 0;
    Thunk_G3X_Reset();
    Camera_PushLookAtToNNSGlb();
    GF3dRender_DrawModel(&temp_r4->renderObj, &sp0, &sp18, &spC);
    RequestSwap3DBuffers(GX_SORTMODE_MANUAL, GX_BUFFERMODE_W);
    return var_r7;
}
