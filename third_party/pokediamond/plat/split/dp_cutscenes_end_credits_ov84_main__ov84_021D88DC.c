#include "../notwin/ov84_end_credits.h"

#include "brightness_controller.h"
#include "graphics.h"
#include "heap.h"
#include "dpcall/GfGfxLoader_LoadScrnData.h"

extern const BgTemplate ov84_021DAC70;
extern const BgTemplate ov84_021DAC8C;

void ov84_021D8C3C(DpEndCreditsSkyScene *scene);

BOOL ov84_021D88DC(DpEndCreditsBikeScene *scene, int *state)
{
    int y;

    scene->scrollY += scene->scrollSpeed;
    y = (scene->scrollY >> FX32_SHIFT) + 256;

    Bg_SetOffset(scene->bgConfig, BG_LAYER_MAIN_2, BG_OFFSET_UPDATE_SET_X, y);
    Bg_SetOffset(scene->bgConfig, BG_LAYER_SUB_2, BG_OFFSET_UPDATE_SET_X, y);

    switch (*state) {
    case 0:
        if (++scene->timer >= 1800) {
            BrightnessController_StartTransition(32, -16, 0, GX_BLEND_PLANEMASK_BG0 | GX_BLEND_PLANEMASK_BG2 | GX_BLEND_PLANEMASK_BG3 | GX_BLEND_PLANEMASK_OBJ, BRIGHTNESS_BOTH_SCREENS);
            (*state)++;
        }
        break;
    case 1:
        if (BrightnessController_IsTransitionComplete(BRIGHTNESS_BOTH_SCREENS)) {
            Sprite_SetDrawFlag(scene->sprite, FALSE);
            return TRUE;
        }
        break;
    }

    return FALSE;
}

BOOL ov84_021D8958(DpEndCreditsBikeScene *scene, int *state)
{
    switch (*state) {
    case 0:
        Bg_InitFromTemplate(scene->bgConfig, BG_LAYER_MAIN_2, &ov84_021DAC70, 0);
        Bg_InitFromTemplate(scene->bgConfig, BG_LAYER_SUB_2, &ov84_021DAC70, 0);
        (*state)++;
        break;
    case 1:
        Graphics_LoadPaletteWithSrcOffset(127, 65, PAL_LOAD_MAIN_BG, 0, 0x80, 0x180, 75);
        Graphics_LoadPaletteWithSrcOffset(127, 65, PAL_LOAD_SUB_BG, 0, 0x80, 0x180, 75);
        (*state)++;
        break;
    case 2:
        GfGfxLoader_LoadScrnData(127, 4, scene->bgConfig, BG_LAYER_MAIN_2, 0, 0, FALSE, 75);
        GfGfxLoader_LoadScrnData(127, 6, scene->bgConfig, BG_LAYER_SUB_2, 0, 0, FALSE, 75);
        (*state)++;
        break;
    case 3:
        Graphics_LoadTilesToBgLayer(127, 5, scene->bgConfig, BG_LAYER_MAIN_2, 0, 0, FALSE, 75);
        (*state)++;
        break;
    case 4:
        Graphics_LoadTilesToBgLayer(127, 7, scene->bgConfig, BG_LAYER_SUB_2, 0, 0, FALSE, 75);
        (*state)++;
        break;
    default:
        G2_SetBlendAlpha(GX_BLEND_PLANEMASK_NONE, GX_BLEND_PLANEMASK_BG2 | GX_BLEND_PLANEMASK_BG3, 16, 0);
        return TRUE;
    }

    return FALSE;
}

BOOL ov84_021D8AC0(DpEndCreditsSkyScene *scene, int *state);

BOOL ov84_021D8B70(DpEndCreditsSkyScene *scene, int *state);
