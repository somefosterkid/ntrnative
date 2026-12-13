#include "unk_0205C22C.h"

#include <nitro.h>
#include <string.h>

#include "generated/movement_actions.h"
#include "generated/movement_types.h"

#include "struct_decls/map_object.h"
#include "struct_decls/map_object_manager.h"
#include "struct_defs/struct_0203330C.h"
#include "struct_defs/struct_0205C22C.h"
#include "struct_defs/struct_0205C680.h"
#include "struct_defs/struct_0205C924.h"
#include "struct_defs/struct_0205C95C.h"
#include "struct_defs/union_room_game_info.h"

#include "field/field_system.h"
#include "overlay005/ov5_021F134C.h"
#include "overlay005/ov5_021F600C.h"

#include "comm_manager.h"
#include "easy_chat_sentence.h"
#include "field_task.h"
#include "heap.h"
#include "map_object.h"
#include "overworld_anim_manager.h"
#include "pal_pad.h"
#include "player_avatar.h"
#include "savedata.h"
#include "sound_playback.h"
#include "string_gf.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "trainer_info.h"
#include "union_room.h"
#include "unk_020655F4.h"

static void sub_0205C304(SysTask *param0, void *param1);
void sub_0205C44C(UnkStruct_0205C22C *param0, UnionRoomManager *param1, MapObjectManager *param2, PalPad *param3);
static int sub_0205C340(UnkStruct_0205C22C *param0, int param1, WMBssDesc *param2, PalPad *param3);
void sub_0205C51C(UnkStruct_0205C22C *param0, MapObjectManager *param1);
void sub_0205C680(UnkStruct_0205C680 *param0, int param1);
void sub_0205C6BC(UnkStruct_0205C680 *param0);
void sub_0205C6E0(UnkStruct_0205C680 *param0, MapObject *param1, int param2, int param3);
void sub_0205C788(UnkStruct_0205C680 *param0, MapObject *param1);
void sub_0205C7BC(UnkStruct_0205C680 *param0, MapObject *param1);
void sub_0205C7E4(MapObjectManager *param0, int param1, int param2);
void sub_0205C444(UnkStruct_0205C680 param0[], int param1, int param2);
void sub_0205C970(UnkStruct_0205C95C *param0);
UnkStruct_0205C95C *sub_0205C95C(enum HeapID heapID);
void sub_0205C944(UnkStruct_0205C95C *param0);
void sub_0205C924(UnkStruct_0205C924 *param0);
void sub_0205C900(UnkStruct_0205C95C *param0);
void sub_0205C8DC(UnkStruct_0205C924 *param0);

UnkStruct_0205C22C *sub_0205C22C(UnionRoomManager *param0);

void sub_0205C2B0(UnkStruct_0205C22C *param0);

void sub_0205C2C8(UnkStruct_0205C22C *param0);

void sub_0205C2E0(UnkStruct_0205C22C *param0);

void sub_0205C304(SysTask *task, void *param1);

int sub_0205C340(UnkStruct_0205C22C *param0, int param1, WMBssDesc *param2, PalPad *param3);

void sub_0205C444(UnkStruct_0205C680 param0[], int param1, int param2);

void sub_0205C44C(UnkStruct_0205C22C *param0, UnionRoomManager *param1, MapObjectManager *param2, PalPad *param3);

void sub_0205C51C(UnkStruct_0205C22C *param0, MapObjectManager *param1);

void sub_0205C680(UnkStruct_0205C680 *param0, int param1)
{
    if (param0->unk_10 != NULL) {
        if (OverworldAnimManager_IsActive(param0->unk_10)) {
            OverworldAnimManager_Finish(param0->unk_10);
        }

        param0->unk_10 = NULL;
    }

    if (param1) {
        if (param0->unk_14 != NULL) {
            if (OverworldAnimManager_IsActive(param0->unk_14)) {
                OverworldAnimManager_Finish(param0->unk_14);
            }

            param0->unk_14 = NULL;
        }
    }
}

void sub_0205C6BC(UnkStruct_0205C680 *param0)
{
    if (param0->unk_04) {
        param0->unk_06--;

        if (param0->unk_06 == 0) {
            sub_0205C680(param0, 0);
            param0->unk_04 = 0;
        }
    }
}

void sub_0205C6E0(UnkStruct_0205C680 *param0, MapObject *param1, int param2, int param3)
{
    int v0 = MapObject_GetXInitial(param1);
    int v1 = MapObject_GetYInitial(param1);
    int v2 = MapObject_GetZInitial(param1);

    if ((v0 == param2) && (v2 == param3)) {
        return;
    }

    Sound_PlayEffect(SEQ_SE_DP_TELE2_sseq);
    sub_02061AD4(param1, param0->unk_08);
    sub_0205C680(param0, 0);
    MapObject_SetPosDirFromCoords(param1, v0, v1, v2, 1);
    MapObject_Face(param1, 1);
    LocalMapObj_SetAnimationCode(param1, MOVEMENT_ACTION_WARP_IN);
    MapObject_SetHidden(param1, 0);
    sub_02062D80(param1, 1);

    param0->unk_01 = 1;

    if (param0->unk_02 != 0) {
        if (param0->unk_02 == 1) {
            param0->unk_14 = ov5_021F16D4(param1, 1);
        } else if (param0->unk_02 >= 2) {
            param0->unk_14 = ov5_021F16D4(param1, 2);
        }

        param0->unk_02 = 0;
    }
}

void sub_0205C788(UnkStruct_0205C680 *param0, MapObject *param1)
{
    LocalMapObj_SetAnimationCode(param1, MOVEMENT_ACTION_WARP_OUT);
    sub_02062DB4(param1, 1);
    MapObject_SwitchMovementType(param1, MOVEMENT_TYPE_NONE);
    sub_0205C680(param0, 1);

    param0->unk_04 = 0;
    param0->unk_06 = 0;
    param0->unk_01 = 3;
}

void sub_0205C7BC(UnkStruct_0205C680 *param0, MapObject *param1)
{
    if (param0->unk_03 == 1) {
        if (param0->unk_04 == 0) {
            param0->unk_10 = ov5_021F6094(param1);
            param0->unk_06 = 30;
            param0->unk_03 = 0;
            param0->unk_04 = 1;
        }
    }
}

void sub_0205C7E4(MapObjectManager *mapObjMan, int param1, int param2)
{
    int v0;
    MapObject *v1;

    for (v0 = param1; v0 < param2; v0++) {
        v1 = MapObjMan_LocalMapObjByIndex(mapObjMan, v0);

        if (v1 == NULL) {
            GF_ASSERT(FALSE);
        }

        MapObject_SetHidden(v1, 1);
        sub_02062D80(v1, 0);
        sub_02062DB4(v1, 1);
    }
}

void sub_0205C820(MapObjectManager *mapObjMan, UnkStruct_0205C22C *param1)
{
    MapObject *mapObj;
    UnkStruct_0205C680 *v1;

    mapObj = MapObjMan_LocalMapObjByIndex(mapObjMan, 0);

    if (mapObj == NULL) {
        GF_ASSERT(FALSE);
    }

    if (LocalMapObj_IsAnimationSet(mapObj) == 1) {
        if (CommManager_IsConnectUnionServer() || CommManager_IsConnectedUnionClientSuccess()) {
            int v2;

            for (v2 = 0; v2 < 10; v2++) {
                v1 = &param1->unk_0C[v2];

                if (v1->unk_01 != 1) {
                    continue;
                }

                mapObj = MapObjMan_LocalMapObjByIndex(mapObjMan, v2 + 1);

                if (mapObj == NULL) {
                    GF_ASSERT(FALSE);
                }

                sub_02061AD4(mapObj, v1->unk_08);
                MapObject_Face(mapObj, 1);
                LocalMapObj_SetAnimationCode(mapObj, MOVEMENT_ACTION_WARP_IN);
                MapObject_SetHidden(mapObj, 0);
                sub_02062D80(mapObj, 1);

                v1->unk_01 = 1;

                if (v1->unk_02 != 0) {
                    if (v1->unk_02 == 1) {
                        v1->unk_14 = ov5_021F16D4(mapObj, 1);
                    } else if (v1->unk_02 >= 2) {
                        v1->unk_14 = ov5_021F16D4(mapObj, 2);
                    }

                    v1->unk_02 = 0;
                }
            }

            sub_0205C7E4(mapObjMan, 11, 51);
        } else {
            sub_0205C7E4(mapObjMan, 1, 51);
        }
    }
}

void sub_0205C8DC(UnkStruct_0205C924 *param0)
{
    param0->unk_00 = String_Init(7 + 1, HEAP_ID_89);
    param0->unk_04 = NULL;
    param0->unk_08 = NULL;

    EasyChatSentence_InitWithType(&param0->unk_14, EASY_CHAT_SENTENCE_TYPE_PRE_BATTLE);

    param0->unk_10 = 0;
    param0->unk_0C = 0;
}

void sub_0205C900(UnkStruct_0205C95C *param0)
{
    int v0;

    for (v0 = 0; v0 < 30; v0++) {
        sub_0205C8DC(&param0->unk_00[v0]);
    }

    param0->unk_348 = 0;
    param0->unk_34C = 0;
}

void sub_0205C924(UnkStruct_0205C924 *param0)
{
    Heap_Free(param0->unk_00);

    if (param0->unk_04 != NULL) {
        String_Free(param0->unk_04);
    }

    if (param0->unk_08 != NULL) {
        String_Free(param0->unk_08);
    }
}

void sub_0205C944(UnkStruct_0205C95C *param0)
{
    int v0;

    for (v0 = 0; v0 < 30; v0++) {
        sub_0205C924(&param0->unk_00[v0]);
    }
}

UnkStruct_0205C95C *sub_0205C95C(enum HeapID heapID)
{
    UnkStruct_0205C95C *v0 = Heap_Alloc(heapID, sizeof(UnkStruct_0205C95C));

    sub_0205C900(v0);
    return v0;
}

void sub_0205C970(UnkStruct_0205C95C *param0)
{
    sub_0205C944(param0);
    Heap_Free(param0);
}
