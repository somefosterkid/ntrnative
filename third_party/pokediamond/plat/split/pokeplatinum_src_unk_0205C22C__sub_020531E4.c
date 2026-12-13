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

void sub_0205C304(SysTask *param0, void *param1);
void sub_0205C44C(UnkStruct_0205C22C *param0, UnionRoomManager *param1, MapObjectManager *param2, PalPad *param3);
int sub_0205C340(UnkStruct_0205C22C *param0, int param1, WMBssDesc *param2, PalPad *param3);
void sub_020531E4(UnkStruct_0205C22C *param0, MapObjectManager *param1);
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

void sub_020531E4(UnkStruct_0205C22C *param0, MapObjectManager *param1)
{
    MapObject *v0;
    int v1, v2, v3;


    v2 = PlayerAvatar_GetXPos(param0->playerAvatar);
    v3 = PlayerAvatar_GetZPos(param0->playerAvatar);

    for (v1 = 0; v1 < 50; v1++) {
        v0 = MapObjMan_LocalMapObjByIndex(param1, v1 + 1);

        if (v0 == NULL) {
            GF_ASSERT(FALSE);
        }

        switch (param0->unk_0C[v1].unk_01) {
        case 0:
            if (LocalMapObj_IsAnimationSet(v0) == 1) {
                int v4 = param0->unk_0C[v1].unk_00;

                if ((v4 == 1) || (v4 == 2)) {
                    sub_0205339C(&param0->unk_0C[v1], v0, v2, v3);
                }
            }
            break;
        case 1:
            if (LocalMapObj_IsAnimationSet(v0) == 1) {
                if (param0->unk_0C[v1].unk_00 == 3) {
                    param0->unk_0C[v1].unk_01 = 0;
                    param0->unk_0C[v1].unk_00 = 0;
                    sub_0205333C(&param0->unk_0C[v1], 1);
                    continue;
                }

                MapObject_ClearHeldMovementIfActive(v0);
                MapObject_SetFlag19(v0, 0);

                if ((param0->unk_0C[v1].unk_00 == 1) && (param0->unk_0C[v1].unk_09 == 0)) {
                    MapObject_SwitchMovementType(v0, MOVEMENT_TYPE_WANDER_AROUND);
                    MapObject_SetMovementRangeX(v0, 1);
                    MapObject_SetMovementRangeZ(v0, 1);
                    param0->unk_0C[v1].unk_09 = 1;
                }

                param0->unk_0C[v1].unk_01 = 2;
                param0->unk_0C[v1].unk_00 = 0;
            }
            break;
        case 2:
            if (LocalMapObj_IsAnimationSet(v0) == 1) {
                sub_02053478(&param0->unk_0C[v1], v0);

                if (param0->unk_0C[v1].unk_00 == 3) {
                    sub_02053444(&param0->unk_0C[v1], v0);
                }

                sub_02053378(&param0->unk_0C[v1]);
            }
            break;
        case 3:
            if (LocalMapObj_IsAnimationSet(v0) == 1) {
                MapObject_ClearHeldMovementIfActive(v0);

                param0->unk_0C[v1].unk_01 = 4;
                param0->unk_0C[v1].unk_00 = 0;
                param0->unk_0C[v1].unk_09 = 0;

                MapObject_SetHidden(v0, 1);
                MapObject_ClearFlag18(v0, 0);
            }
            break;
        case 4:
            param0->unk_0C[v1].unk_01 = 0;
            break;
        }
    }

    sub_02053478(&param0->unk_0C[50], PlayerAvatar_GetMapObject(param0->playerAvatar));
    sub_02053378(&param0->unk_0C[50]);
}


void sub_0205C680(UnkStruct_0205C680 *param0, int param1);

void sub_0205C6BC(UnkStruct_0205C680 *param0);

void sub_0205C6E0(UnkStruct_0205C680 *param0, MapObject *param1, int param2, int param3);

void sub_0205C788(UnkStruct_0205C680 *param0, MapObject *param1);

void sub_0205C7BC(UnkStruct_0205C680 *param0, MapObject *param1);

void sub_0205C7E4(MapObjectManager *mapObjMan, int param1, int param2);

void sub_0205C820(MapObjectManager *mapObjMan, UnkStruct_0205C22C *param1);

void sub_0205C8DC(UnkStruct_0205C924 *param0);

void sub_0205C900(UnkStruct_0205C95C *param0);

void sub_0205C924(UnkStruct_0205C924 *param0);

void sub_0205C944(UnkStruct_0205C95C *param0);

UnkStruct_0205C95C *sub_0205C95C(enum HeapID heapID);

void sub_0205C970(UnkStruct_0205C95C *param0);
