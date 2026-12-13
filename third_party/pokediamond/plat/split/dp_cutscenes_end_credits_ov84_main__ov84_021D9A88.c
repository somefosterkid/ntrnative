#include "../notwin/ov84_end_credits.h"
#include "../notwin/ov84_021D82B8.h"
#include "../notwin/ov84_021D821C.h"

#include "brightness_controller.h"
#include "graphics.h"
#include "gx_layers.h"
#include "heap.h"
#include "dpcall/GfGfxLoader_LoadScrnData.h"

extern const BgTemplate ov84_021DACD4;
extern const BgTemplate ov84_021DAD28;

void ov84_021D7AC8(void);
void ov84_021D7B54(DpEndCreditsApp *app);
void ov84_021D7BC8(DpEndCreditsApp *app);
void TradeSequence_GetReceivingSpecies(UnkStruct_ov84_021D847C *arg0, struct DpEndCreditsApp *arg1);
void ov84_021D81D4(void *arg0);
void ov84_021D821C(UnkStruct_ov84_021D821C *arg0);
void sub_0201FFC8(void *arg0);
void ov84_021D9544(DpEndCreditsSkyScene *scene);
void ov84_021D9C04(DpEndCreditsSkyScene *scene);

void ov84_021D7AA0(DpEndCreditsApp *app);

void ov84_021D8458(DpEndCreditsApp *app);

BOOL ov84_021D93C8(DpEndCreditsSkyScene *scene, int *state);

BOOL ov84_021D93DC(DpEndCreditsSkyScene *scene, int *state);

BOOL ov84_021D9478(DpEndCreditsSkyScene *scene, int *state);

void ov84_021D9A04(DpEndCreditsCityScene *scene);

BOOL ov84_021D95B8(DpEndCreditsCityScene *scene, int *state);

void ov84_021D9A04(DpEndCreditsCityScene *scene);

BOOL ov84_021D9A88(DpEndCreditsSkyScene *scene, int *state)
{
    ov84_021D9C04(scene);
    Heap_Free(scene);
    return TRUE;
}

BOOL ov84_021D9A9C(DpEndCreditsSkyScene *scene, int *state)
{
    switch (*state) {
    case 0:
        GXLayers_EngineAToggleLayers(GX_PLANEMASK_BG0, FALSE);
        BrightnessController_StartTransition(32, 0, -16, 0x1D, BRIGHTNESS_BOTH_SCREENS);
        (*state)++;
        break;
    case 1:
        if (BrightnessController_IsTransitionComplete(BRIGHTNESS_BOTH_SCREENS)) {
            (*state)++;
        }
        break;
    case 2:
        if (++scene->timer >= 0x352) {
            BrightnessController_StartTransition(32, -16, 0, 0x1D, BRIGHTNESS_BOTH_SCREENS);
            (*state)++;
        }
        break;
    case 3:
        if (BrightnessController_IsTransitionComplete(BRIGHTNESS_BOTH_SCREENS)) {
            GXLayers_EngineAToggleLayers(GX_PLANEMASK_BG0, TRUE);
            return TRUE;
        }
        break;
    }

    return FALSE;
}

BOOL ov84_021D9B38(DpEndCreditsSkyScene *scene, int *state)
{
    switch (*state) {
    case 0:
        Bg_InitFromTemplate(scene->bgConfig, BG_LAYER_MAIN_2, &ov84_021DAD28, 0);
        Bg_InitFromTemplate(scene->bgConfig, BG_LAYER_SUB_2, &ov84_021DAD28, 0);
        (*state)++;
        break;
    case 1:
        GfGfxLoader_LoadScrnData(127, 40, scene->bgConfig, BG_LAYER_MAIN_2, 0, 0, FALSE, 75);
        GfGfxLoader_LoadScrnData(127, 34, scene->bgConfig, BG_LAYER_SUB_2, 0, 0, FALSE, 75);
        (*state)++;
        break;
    case 2:
        Graphics_LoadTilesToBgLayer(127, 41, scene->bgConfig, BG_LAYER_MAIN_2, 0, 0, FALSE, 75);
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
