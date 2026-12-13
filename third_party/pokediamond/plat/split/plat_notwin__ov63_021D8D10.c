#include <nitro.h>
#include <string.h>

#include "constants/graphics.h"
#include "notwin/ov63_game_opening_dp.h"

#include "brightness_controller.h"
#include "gx_layers.h"
#include "heap.h"
#include "main.h"
#include "math_util.h"
#include "overlay_manager.h"
#include "screen_fade.h"
#include "system.h"
#include "unk_0202419C.h"

void *OverlayManager_GetData(ApplicationManager *appMan);
void GfGfx_DisableEngineBPlanes(void);

BOOL ov77_021D2E9C(UnkStruct_ov77_021D2E9C *param0);
BOOL ov77_021D33F0(UnkStruct_ov77_021D2E9C *param0);
BOOL ov77_021D5254(UnkStruct_ov77_021D2E9C *param0);

int ov63_021D8D10(ApplicationManager *appMan, int *param1)
{
    UnkStruct_ov77_021D2E9C *v0;

    BrightnessController_ResetAllControllers();
    SetScreenColorBrightness(DS_SCREEN_MAIN, COLOR_WHITE);
    SetScreenColorBrightness(DS_SCREEN_SUB, COLOR_WHITE);
    SetVBlankCallback(NULL, NULL);
    SetHBlankCallback(NULL, NULL);
    GXLayers_DisableEngineALayers();
    GfGfx_DisableEngineBPlanes();
    SetAutorepeat(4, 8);
    Heap_Create(HEAP_ID_APPLICATION, HEAP_ID_76, 0x60000);

    v0 = ApplicationManager_NewData(appMan, sizeof(UnkStruct_ov77_021D2E9C), HEAP_ID_76);
    memset(v0, 0, sizeof(UnkStruct_ov77_021D2E9C));

    v0->heapID = HEAP_ID_76;
    v0->unk_08 = 0;
    v0->unk_2A8 = 0;

    gSystem.whichScreenIs3D = DS_SCREEN_MAIN;
    GXLayers_SwapDisplay();
    v0->unk_14 = LCRNG_GetSeed();

    LCRNG_SetSeed(0);

    return 1;
}

int ov63_021D8D98(ApplicationManager *appMan, int *param1)
{
    UnkStruct_ov77_021D2E9C *v0 = OverlayManager_GetData(appMan);

    if ((v0->unk_2A8) && ((gSystem.pressedKeys & PAD_BUTTON_A) || (gSystem.pressedKeys & PAD_BUTTON_START))) {
        v0->unk_08 = 1;
        gSystem.showTitleScreenIntro = FALSE;
        SetScreenColorBrightness(DS_SCREEN_MAIN, COLOR_WHITE);
        SetScreenColorBrightness(DS_SCREEN_SUB, COLOR_WHITE);
    }

    switch (*param1) {
    case 0:
        v0->unk_18.unk_18 = &v0->unk_2A8;
        (*param1)++;
        break;
    case 1:
        if (ov77_021D2E9C(v0)) {
            (*param1)++;
        }
        break;
    case 2:
        if (ov77_021D33F0(v0)) {
            (*param1)++;
        }
        break;
    case 3:
        if (ov77_021D5254(v0)) {
            (*param1)++;
        }
        break;
    case 4:
        if (v0->unk_04 >= 2700) {
            return 1;
        }
        break;
    default:
        GF_ASSERT(FALSE);
        break;
    }

    if (v0->unk_08) {
        return 1;
    }

    v0->unk_04++;
    return 0;
}
