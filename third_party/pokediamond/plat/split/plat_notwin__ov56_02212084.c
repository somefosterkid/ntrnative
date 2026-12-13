/* ov56_02212084: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "comm_manager.h"
#include "constants/heap.h"
#include "generated/fade_types.h"
#include "gx_layers.h"
#include "heap.h"
#include "nitro/mi/memory.h"
#include "overlay_manager.h"
#include "savedata.h"
#include "screen_fade.h"
#include "struct_defs/wi_fi_list.h"
#include "wifi_list.h"
#include "wifi_overlays.h"

#include "../notwin/ov56_02212084.h"

void *OverlayManager_GetField18(ApplicationManager *appMan);
void *OverlayManager_GetData(ApplicationManager *appMan);

BOOL ov56_02212084(ApplicationManager *man, s32 *state) {
    UnkStruct_ov56_02212084 *args;
    UnkStruct_ov56_02212084_1 *data;

    switch (*state) {
    case 0:
        args = OverlayManager_GetField18(man);
        if (args->unk_04 == 1) {
            Heap_Create(HEAP_ID_MAIN, HEAP_ID_54, 0x70000);
        } else {
            Heap_Create(HEAP_ID_MAIN, HEAP_ID_54, 0xB0000);
        }
        data = ApplicationManager_NewData(man, sizeof(UnkStruct_ov56_02212084_1), HEAP_ID_54);
        MI_CpuFill8(data, 0, sizeof(UnkStruct_ov56_02212084_1));
        data->unk_178 = 8;
        data->unk_C4 = args->unk_00;
        data->unk_00 = SaveData_GetWiFiList(data->unk_C4);
        data->unk_3BC = args->unk_04;
        data->unk_3B4 = 8;
        data->unk_3D8 = -1;
        GXLayers_EngineAToggleLayers(0xF, 0);
        GXLayers_EngineBToggleLayers(0xF, 0);
        ov56_0221244C(data);
        ov56_02211FD4(data);
        StartScreenFade(FADE_BOTH_SCREENS, FADE_TYPE_BRIGHTNESS_IN, FADE_TYPE_BRIGHTNESS_IN, 0, 6, 1, HEAP_ID_54);
        if (CommManager_IsConnectedToWifi() == 0) {
            Overlay_LoadHttpOverlay();
        }
        (*state)++;
        break;
    case 1:
        OverlayManager_GetData(man);
        *state = 0;
        return 1;
    }
    return 0;
}
