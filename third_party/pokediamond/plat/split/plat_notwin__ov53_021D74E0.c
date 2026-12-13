/* ov53_021D74E0: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "comm_manager.h"
#include "communication_system.h"
#include "constants/graphics.h"
#include "constants/heap.h"
#include "constants/narc.h"
#include "generated/fade_types.h"
#include "gx_layers.h"
#include "heap.h"
#include "message.h"
#include "network_icon.h"
#include "nitro/gx/gx.h"
#include "overlay_manager.h"
#include "screen_fade.h"
#include "sound.h"
#include "string_template.h"
#include "system.h"
#include "touch_pad.h"
#include "union_room.h"
#include "unk_02033200.h"

#include "../notwin/overlay_53.h"

#include "bg_window.h"
#include "message.h"
#include "string_template.h"
void GfGfx_DisableEngineBPlanes(void);
void *OverlayManager_GetData(ApplicationManager *appMan);
void *OverlayManager_GetField18(ApplicationManager *appMan);
void ov53_021D78A8(void *param0);
void ov53_021D78D0(void);
void ov53_021D78F0(BgConfig *param0);
void ov53_021D79F8(UnkStruct_ov53_021D74E0 *param0);
void ov53_021D7B60(UnkStruct_ov53_021D74E0 *param0);
void ov53_021D7C54(void);
void ov53_021D7C84(UnkStruct_ov53_021D74E0 *param0);
void ov53_021D7E08(UnkStruct_ov53_021D74E0 *param0);
void ov53_021D7FDC(UnkStruct_ov53_021D74E0 *param0, ApplicationManager *param1);
void sub_02083D48(UnkStruct_ov53_021D74E0 *param0);

int ov53_021D74E0(ApplicationManager *appMan, int *param1)
{
    UnkStruct_ov53_021D74E0 *v0;

    switch (*param1) {
    case 0:
        SetVBlankCallback(NULL, NULL);
        DisableHBlank();
        GXLayers_DisableEngineALayers();
        GfGfx_DisableEngineBPlanes();

        GX_SetVisiblePlane(0);
        GXS_SetVisiblePlane(0);

        Heap_Create(HEAP_ID_MAIN, HEAP_ID_39, 0x40000);

        v0 = ApplicationManager_NewData(appMan, sizeof(UnkStruct_ov53_021D74E0), HEAP_ID_39);
        memset(v0, 0, sizeof(UnkStruct_ov53_021D74E0));
        v0->unk_00 = BgConfig_New(HEAP_ID_39);
        v0->unk_0C = StringTemplate_Default(HEAP_ID_39);
        v0->unk_10 = MessageLoader_Init(MSG_LOADER_PRELOAD_ENTIRE_BANK, NARC_INDEX_MSGDATA__PL_MSG, 0x176, HEAP_ID_39);

        SetAutorepeat(4, 8);

        ov53_021D78D0();
        ov53_021D78F0(v0->unk_00);

        SetScreenColorBrightness(DS_SCREEN_MAIN, 0);
        SetScreenColorBrightness(DS_SCREEN_SUB, 0);
        StartScreenFade(FADE_BOTH_SCREENS, FADE_TYPE_CIRCLE_IN, FADE_TYPE_CIRCLE_IN, 0, 16, 1, HEAP_ID_39);

        v0->unk_08 = OverlayManager_GetField18(appMan);

        ov53_021D7B60(v0);

        EnableTouchPad();
        InitializeTouchPad(2);
        SetVBlankCallback(ov53_021D78A8, v0->unk_00);

        ov53_021D79F8(v0);
        ov53_021D7C54();
        ov53_021D7C84(v0);
        ov53_021D7E08(v0);
        ov53_021D7FDC(v0, appMan);

        Sound_SetSceneAndPlayBGM(0x34, 0, 0);

        GX_SetDispSelect(GX_DISP_SELECT_SUB_MAIN);

        sub_02083D48(v0);
        CommManager_SetErrorHandling(0, 1);

        if (CommSys_CurNetId() == 0) {
            CommManager_SetMaxNumConnections(3);
        }

        NetworkIcon_Init();

        if (CommSys_CurNetId() == 0) {
            UnionRoom_SetStatus(UR_STATUS_DRAWING);
            sub_02033ED4(1);
        }

        (*param1)++;
        break;
    case 1:
        OverlayManager_GetData(appMan);
        *param1 = 0;
        return 1;
    }

    return 0;
}
