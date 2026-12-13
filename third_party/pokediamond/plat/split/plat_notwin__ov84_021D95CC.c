/* ov84_021D95CC: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "../notwin/ov84_end_credits.h"
#include "bg_window.h"
#include "brightness_controller.h"
#include "graphics.h"
#include "nitro/fx/fx.h"
#include "nitro/gx/g2.h"
#include "sprite.h"
#include "dpcall/GfGfxLoader_LoadScrnData.h"

void *ov84_021D801C(DpEndCreditsApp *app, int arg1, int arg2, int arg3);
BOOL ov84_021D81C4(const void *arg0);
void ov84_021D81D4(void *arg0);

BOOL ov84_021D95CC(DpEndCreditsCityScene *scene, int *state) {
    int y;
    VecFx32 pos;

    scene->unk_54 += 0x80;
    y = scene->unk_54 >> FX32_SHIFT;
    Bg_SetOffset(scene->bgConfig, BG_LAYER_MAIN_2, BG_OFFSET_UPDATE_SET_X, y);
    Bg_SetOffset(scene->bgConfig, BG_LAYER_SUB_2, BG_OFFSET_UPDATE_SET_X, y);
    Bg_SetOffset(scene->bgConfig, BG_LAYER_MAIN_3, BG_OFFSET_UPDATE_SET_X, y);
    Bg_SetOffset(scene->bgConfig, BG_LAYER_SUB_3, BG_OFFSET_UPDATE_SET_X, y);

    if (scene->unk_50 != NULL) {
        pos = *Sprite_GetPosition(scene->unk_50);
        pos.y -= 0x40;
        Sprite_SetPosition(scene->unk_50, &pos);
    }

    switch (*state) {
    case 0:
        BrightnessController_StartTransition(16, 0, -16, GX_BLEND_PLANEMASK_BG0 | GX_BLEND_PLANEMASK_BG2 | GX_BLEND_PLANEMASK_BG3 | GX_BLEND_PLANEMASK_OBJ, BRIGHTNESS_BOTH_SCREENS);
        (*state)++;
        break;
    case 1:
        if (BrightnessController_IsTransitionComplete(BRIGHTNESS_BOTH_SCREENS)) {
            G2_SetBlendAlpha(GX_BLEND_PLANEMASK_NONE, GX_BLEND_PLANEMASK_BG2 | GX_BLEND_PLANEMASK_BG3, 16, 0);
            (*state)++;
        }
        break;
    case 2:
        if (++scene->unk_64 >= 370) {
            scene->unk_08 = ov84_021D801C(scene->app, 0, 0, 90);
            scene->unk_0C = ov84_021D801C(scene->app, 1, 0, 90);
            (*state)++;
        }
        break;
    case 3:
        if (ov84_021D81C4(scene->unk_08) && ov84_021D81C4(scene->unk_0C)) {
            ov84_021D81D4(scene->unk_08);
            ov84_021D81D4(scene->unk_0C);
            scene->unk_08 = NULL;
            scene->unk_0C = NULL;
            GfGfxLoader_LoadScrnData(127, 16, scene->bgConfig, BG_LAYER_MAIN_2, 0, 0, FALSE, 75);
            GfGfxLoader_LoadScrnData(127, 18, scene->bgConfig, BG_LAYER_SUB_2, 0, 0, FALSE, 75);
            Graphics_LoadTilesToBgLayer(127, 17, scene->bgConfig, BG_LAYER_MAIN_2, 0, 0, FALSE, 75);
            Graphics_LoadTilesToBgLayer(127, 19, scene->bgConfig, BG_LAYER_SUB_2, 0, 0, FALSE, 75);
            scene->unk_64 = 0;
            (*state)++;
        }
        break;
    case 4:
        if (++scene->unk_64 >= 270) {
            scene->unk_08 = ov84_021D801C(scene->app, 0, 1, 90);
            scene->unk_0C = ov84_021D801C(scene->app, 1, 1, 90);
            (*state)++;
        }
        break;
    case 5:
        if (ov84_021D81C4(scene->unk_08) && ov84_021D81C4(scene->unk_0C)) {
            ov84_021D81D4(scene->unk_08);
            ov84_021D81D4(scene->unk_0C);
            scene->unk_08 = NULL;
            scene->unk_0C = NULL;
            scene->unk_64 = 0;
            (*state)++;
        }
        break;
    case 6:
        if (++scene->unk_64 >= 300) {
            BrightnessController_StartTransition(32, -16, 0, GX_BLEND_PLANEMASK_BG0 | GX_BLEND_PLANEMASK_BG2 | GX_BLEND_PLANEMASK_BG3 | GX_BLEND_PLANEMASK_OBJ, BRIGHTNESS_BOTH_SCREENS);
            (*state)++;
        }
        break;
    case 7:
        if (BrightnessController_IsTransitionComplete(BRIGHTNESS_BOTH_SCREENS)) {
            Sprite_SetDrawFlag(scene->unk_4C, FALSE);
            return TRUE;
        }
        break;
    }

    return FALSE;
}
