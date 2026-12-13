/* ov54_021D74E0: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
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
#include "overlay059/ov59_021D2F88.h"
#include "overlay059/struct_ov59_021D30E0.h"
#include "overlay_manager.h"
#include "savedata.h"
#include "screen_fade.h"
#include "sound.h"
#include "sprite.h"
#include "sprite_resource.h"
#include "sprite_util.h"
#include "string_template.h"
#include "struct_defs/struct_0203DE34.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "system.h"
#include "union_room.h"

#include "../notwin/overlay_54.h"

int ov54_021D7AA0(UnkStruct_ov54_021D74E0 *);
int ov54_021D799C(UnkStruct_ov54_021D74E0 *);
int ov54_021D7CAC(UnkStruct_ov54_021D74E0 *);
int ov54_021D7DB4(UnkStruct_ov54_021D74E0 *, ApplicationManager *);
int sub_02084098(UnkStruct_ov54_021D74E0 *);
void ov54_021D77E8(SysTask *, void *);
void ov54_021D784C(void *);
void ov54_021D7874(void);
void ov54_021D7894(BgConfig *);
void ov54_021D7B8C(void);
int ov54_021D7BBC(UnkStruct_ov54_021D74E0 *);
void sub_020328E4(void);
void GfGfx_DisableEngineBPlanes(void);
void *OverlayManager_GetData(ApplicationManager *appMan);
void *OverlayManager_GetField18(ApplicationManager *appMan);
void SetMasterBrightnessNeutral(enum DSScreen screen);

int ov54_021D74E0(ApplicationManager *appMan, int *param1)
{
    UnkStruct_ov54_021D74E0 *v0;

    switch (*param1) {
    case 0:
        SetVBlankCallback(NULL, NULL);
        DisableHBlank();
        GXLayers_DisableEngineALayers();
        GfGfx_DisableEngineBPlanes();

        GX_SetVisiblePlane(0);
        GXS_SetVisiblePlane(0);

        Heap_Create(HEAP_ID_APPLICATION, HEAP_ID_51, 0x41000);

        v0 = ApplicationManager_NewData(appMan, sizeof(UnkStruct_ov54_021D74E0), HEAP_ID_51);
        memset(v0, 0, sizeof(UnkStruct_ov54_021D74E0));

        v0->unk_00 = BgConfig_New(HEAP_ID_51);
        v0->unk_08 = (UnkStruct_0203DE34 *)OverlayManager_GetField18(appMan);
        v0->unk_4A38 = v0->unk_08->saveData;
        v0->unk_24 = StringTemplate_Default(HEAP_ID_51);
        v0->unk_28 = MessageLoader_Init(MSG_LOADER_PRELOAD_ENTIRE_BANK, NARC_INDEX_MSGDATA__PL_MSG, 0x1E2, HEAP_ID_51);

        SetAutorepeat(4, 8);

        ov54_021D7874();
        ov54_021D7894(v0->unk_00);

        SetMasterBrightnessNeutral(DS_SCREEN_MAIN);
        SetMasterBrightnessNeutral(DS_SCREEN_SUB);
        StartScreenFade(FADE_BOTH_SCREENS, FADE_TYPE_CIRCLE_IN, FADE_TYPE_CIRCLE_IN, 0, 16, 1, HEAP_ID_51);

        ov54_021D7AA0(v0);
        SetVBlankCallback(ov54_021D784C, v0);

        ov54_021D799C(v0);
        ov54_021D7B8C();
        ov54_021D7BBC(v0);
        ov54_021D7CAC(v0);
        ov54_021D7DB4(v0, appMan);

        Sound_SetSceneAndPlayBGM(0x34, 0, 0);
        sub_02084098(v0);
        sub_020328E4();
        CommManager_SetMaxNumConnections(3);

        if (CommSys_CurNetId() == 0) {
            UnionRoom_SetStatus(UR_STATUS_MIXING_RECORDS);
        }

        NetworkIcon_Init();
        ov59_021D30E0(v0->unk_4A38, &v0->unk_3B4);

        v0->unk_20 = SysTask_ExecuteOnVBlank(ov54_021D77E8, v0, 5);
        (*param1)++;
        break;
    case 1:
        OverlayManager_GetData(appMan);
        *param1 = 0;
        return 1;
    }

    return 0;
}
