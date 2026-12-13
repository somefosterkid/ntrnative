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
static void sub_0205C44C(UnkStruct_0205C22C *param0, UnionRoomManager *param1, MapObjectManager *param2, PalPad *param3);
static int sub_0205C340(UnkStruct_0205C22C *param0, int param1, WMBssDesc *param2, PalPad *param3);
static void sub_0205C51C(UnkStruct_0205C22C *param0, MapObjectManager *param1);
static void sub_0205C680(UnkStruct_0205C680 *param0, int param1);
static void sub_0205C6BC(UnkStruct_0205C680 *param0);
static void sub_0205C6E0(UnkStruct_0205C680 *param0, MapObject *param1, int param2, int param3);
static void sub_0205C788(UnkStruct_0205C680 *param0, MapObject *param1);
static void sub_0205C7BC(UnkStruct_0205C680 *param0, MapObject *param1);
static void sub_0205C7E4(MapObjectManager *param0, int param1, int param2);
static void sub_0205C444(UnkStruct_0205C680 param0[], int param1, int param2);
void sub_0205C970(UnkStruct_0205C95C *param0);
UnkStruct_0205C95C *sub_0205C95C(enum HeapID heapID);
static void sub_0205C944(UnkStruct_0205C95C *param0);
static void sub_0205C924(UnkStruct_0205C924 *param0);
static void sub_0205C900(UnkStruct_0205C95C *param0);
static void sub_0205C8DC(UnkStruct_0205C924 *param0);

UnkStruct_0205C22C *sub_0205C22C(UnionRoomManager *param0);

void sub_0205C2B0(UnkStruct_0205C22C *param0)
{
    int v0;

    for (v0 = 0; v0 < 50 + 1; v0++) {
        if (param0->unk_0C[v0].unk_01 != 0) {
            param0->unk_0C[v0].unk_00 = 3;
        }
    }
}

void sub_0205C2C8(UnkStruct_0205C22C *param0)
{
    int v0;

    for (v0 = 0; v0 < 50 + 1; v0++) {
        param0->unk_0C[v0].unk_00 = 0;
        param0->unk_0C[v0].unk_01 = 0;
        param0->unk_0C[v0].unk_02 = 0;
        param0->unk_0C[v0].unk_03 = 0;
    }
}

void sub_0205C2E0(UnkStruct_0205C22C *param0)
{
    SysTask_Done(param0->unk_04);
    sub_0205C970(param0->unk_478);
    Heap_Destroy(HEAP_ID_89);
    Heap_Free(param0);
}

void sub_0205C304(SysTask *task, void *param1);

int sub_0205C340(UnkStruct_0205C22C *param0, int param1, WMBssDesc *param2, PalPad *param3);

void sub_0205C444(UnkStruct_0205C680 param0[], int param1, int param2);

void sub_0205C44C(UnkStruct_0205C22C *param0, UnionRoomManager *param1, MapObjectManager *param2, PalPad *param3);

void sub_0205C51C(UnkStruct_0205C22C *param0, MapObjectManager *param1);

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
