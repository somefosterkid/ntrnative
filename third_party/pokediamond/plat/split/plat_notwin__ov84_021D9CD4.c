/* ov84_021D9CD4: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "../notwin/ov84_end_credits.h"
#include "bg_window.h"
#include "brightness_controller.h"
#include "graphics.h"
#include "gx_layers.h"
#include "nitro/gx/g2.h"
#include "nitro/gx/gx.h"
#include "sprite.h"
#include "dpcall/GfGfxLoader_LoadScrnData.h"

void ov84_021DA3A0(DpEndCreditsPetalScene *scene);
BOOL ov84_021DA3C8(DpEndCreditsPetalScene *scene);
BOOL ov84_021D82B4(DpEndCreditsApp *app);
void ov84_021D8458(DpEndCreditsApp *app);
BOOL ov84_021D846C(DpEndCreditsApp *app);
void *ov84_021D801C(DpEndCreditsApp *app, int arg1, int arg2, int arg3);
BOOL ov84_021D81C4(const void *arg0);
void ov84_021D81D4(void *arg0);

BOOL ov84_021D9CD4(DpEndCreditsPetalScene *scene, int *state) {
    switch (*state) {
    case 0:
        BrightnessController_StartTransition(32, 0, -16, GX_BLEND_PLANEMASK_BG0 | GX_BLEND_PLANEMASK_BG2 | GX_BLEND_PLANEMASK_BG3 | GX_BLEND_PLANEMASK_OBJ, BRIGHTNESS_BOTH_SCREENS);
        (*state)++;
        break;
    case 1:
        if (BrightnessController_IsTransitionComplete(BRIGHTNESS_BOTH_SCREENS)) {
            G2_SetBlendAlpha(GX_BLEND_PLANEMASK_NONE, GX_BLEND_PLANEMASK_BG2 | GX_BLEND_PLANEMASK_BG3, 10, 0);
            (*state)++;
        }
        break;
    case 2:
        scene->unk_EC++;
        if (scene->unk_EC >= 240) {
            ov84_021DA3A0(scene);
            (*state)++;
        }
        break;
    case 3:
        if (ov84_021DA3C8(scene)) {
            G2_SetBlendAlpha(GX_BLEND_PLANEMASK_BG2, GX_BLEND_PLANEMASK_BG3, 0, 16);
            G2S_SetBlendAlpha(GX_BLEND_PLANEMASK_BG2, GX_BLEND_PLANEMASK_BG3, 0, 16);
            GfGfxLoader_LoadScrnData(127, 28, scene->bgConfig, BG_LAYER_MAIN_2, 0, 0, FALSE, 75);
            GfGfxLoader_LoadScrnData(127, 24, scene->bgConfig, BG_LAYER_SUB_2, 0, 0, FALSE, 75);
            Graphics_LoadTilesToBgLayer(127, 29, scene->bgConfig, BG_LAYER_MAIN_2, 0, 0, FALSE, 75);
            Graphics_LoadTilesToBgLayer(127, 25, scene->bgConfig, BG_LAYER_SUB_2, 0, 0, FALSE, 75);
            scene->unk_EC = 0;
            (*state)++;
        }
        break;
    case 4:
        scene->unk_EC++;
        if (scene->unk_EC > 150) {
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
            GfGfxLoader_LoadScrnData(127, 32, scene->bgConfig, BG_LAYER_MAIN_3, 0, 0, FALSE, 75);
            GfGfxLoader_LoadScrnData(127, 30, scene->bgConfig, BG_LAYER_SUB_3, 0, 0, FALSE, 75);
            Graphics_LoadTilesToBgLayer(127, 33, scene->bgConfig, BG_LAYER_MAIN_3, 0, 0, FALSE, 75);
            Graphics_LoadTilesToBgLayer(127, 31, scene->bgConfig, BG_LAYER_SUB_3, 0, 0, FALSE, 75);
            scene->unk_EC = 0;
            (*state)++;
        }
        break;
    case 6:
        scene->unk_EC++;
        if (scene->unk_EC >= 200) {
            scene->unk_08 = ov84_021D801C(scene->app, 0, 0, 90);
            scene->unk_0C = ov84_021D801C(scene->app, 1, 0, 90);
            (*state)++;
        }
        break;
    case 7:
        if (ov84_021D81C4(scene->unk_08) && ov84_021D81C4(scene->unk_0C)) {
            ov84_021D81D4(scene->unk_08);
            ov84_021D81D4(scene->unk_0C);
            scene->unk_08 = NULL;
            scene->unk_0C = NULL;
            scene->unk_EC = 0;
            (*state)++;
        }
        break;
    case 8:
        if (ov84_021D82B4(scene->app)) {
            scene->unk_EC = 0;
            (*state)++;
        }
        break;
    case 9:
        scene->unk_EC++;
        if (scene->unk_EC >= 90) {
            ov84_021D8458(scene->app);
            (*state)++;
        }
        break;
    case 10:
        if (ov84_021D846C(scene->app)) {
            scene->unk_EC = 0;
            (*state)++;
        }
        break;
    case 11:
        scene->unk_EC++;
        if (scene->unk_EC >= 150) {
            BrightnessController_StartTransition(32, -16, 0, GX_BLEND_PLANEMASK_BG0 | GX_BLEND_PLANEMASK_BG2 | GX_BLEND_PLANEMASK_BG3 | GX_BLEND_PLANEMASK_OBJ, BRIGHTNESS_BOTH_SCREENS);
            (*state)++;
        }
        break;
    case 12:
        if (BrightnessController_IsTransitionComplete(BRIGHTNESS_BOTH_SCREENS)) {
            GXLayers_EngineAToggleLayers(GX_PLANEMASK_BG0, FALSE);
            Sprite_SetDrawFlag(scene->sprite, FALSE);
            GfGfxLoader_LoadScrnData(127, 42, scene->bgConfig, BG_LAYER_MAIN_3, 0, 0, FALSE, 75);
            Graphics_LoadTilesToBgLayer(127, 43, scene->bgConfig, BG_LAYER_MAIN_3, 0, 0, FALSE, 75);
            Graphics_LoadPalette(127, 44, PAL_LOAD_MAIN_BG, 0, 0x20, 75);
            scene->unk_EC = 0;
            (*state)++;
        }
        break;
    case 13:
        scene->unk_EC++;
        if (scene->unk_EC >= 45) {
            BrightnessController_StartTransition(16, 0, -16, GX_BLEND_PLANEMASK_BG0 | GX_BLEND_PLANEMASK_BG2 | GX_BLEND_PLANEMASK_BG3 | GX_BLEND_PLANEMASK_OBJ, BRIGHTNESS_MAIN_SCREEN);
            (*state)++;
        }
        break;
    case 14:
        if (BrightnessController_IsTransitionComplete(BRIGHTNESS_MAIN_SCREEN)) {
            return TRUE;
        }
        break;
    }

    return FALSE;
}
