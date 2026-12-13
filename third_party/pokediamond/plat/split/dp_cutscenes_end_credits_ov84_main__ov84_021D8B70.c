#include "../notwin/ov84_end_credits.h"

#include "brightness_controller.h"
#include "graphics.h"
#include "heap.h"
#include "dpcall/GfGfxLoader_LoadScrnData.h"

extern const BgTemplate ov84_021DAC70;
extern const BgTemplate ov84_021DAC8C;

void ov84_021D8C3C(DpEndCreditsSkyScene *scene);

BOOL ov84_021D88DC(DpEndCreditsBikeScene *scene, int *state);

BOOL ov84_021D8958(DpEndCreditsBikeScene *scene, int *state);

BOOL ov84_021D8AC0(DpEndCreditsSkyScene *scene, int *state);

BOOL ov84_021D8B70(DpEndCreditsSkyScene *scene, int *state)
{
    switch (*state) {
    case 0:
        Bg_InitFromTemplate(scene->bgConfig, BG_LAYER_MAIN_2, &ov84_021DAC8C, 0);
        Bg_InitFromTemplate(scene->bgConfig, BG_LAYER_SUB_2, &ov84_021DAC8C, 0);
        (*state)++;
        break;
    case 1:
        GfGfxLoader_LoadScrnData(127, 36, scene->bgConfig, BG_LAYER_MAIN_2, 0, 0, FALSE, 75);
        GfGfxLoader_LoadScrnData(127, 34, scene->bgConfig, BG_LAYER_SUB_2, 0, 0, FALSE, 75);
        (*state)++;
        break;
    case 2:
        Graphics_LoadTilesToBgLayer(127, 37, scene->bgConfig, BG_LAYER_MAIN_2, 0, 0, FALSE, 75);
        (*state)++;
        break;
    case 3:
        Graphics_LoadTilesToBgLayer(127, 35, scene->bgConfig, BG_LAYER_SUB_2, 0, 0, FALSE, 75);
        (*state)++;
        break;
    default:
        return TRUE;
    }

    return FALSE;
}
