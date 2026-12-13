/* sub_0205A940: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (ld7-hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "generated/movement_actions.h"
#include "struct_decls/map_object.h"

#include "../notwin/sub_0205A940.h"

u32 MapObject_GetInitialX(MapObject *arg0);
u32 MapObject_GetInitialZ(MapObject *arg0);
u32 MapObject_GetXCoord(MapObject *arg0);
u32 MapObject_GetZCoord(MapObject *arg0);
void MapObject_SetFacingDirection(MapObject *arg0, u32 arg1);
void MapObject_SetNextFacingDirection(MapObject *arg0, u32 arg1);
void MapObject_SetSingleMovement(MapObject *arg0);
s32 sub_02059918(MapObject *arg0, u32 arg1);
u8 *sub_0205AAFC(void *arg0);
s32 sub_0205ACE0(MapObject *arg0);
void sub_0205AD0C(MapObject *arg0, u8 *arg1);
void sub_0205AE0C(MapObject *arg0, s32 arg1);
s32 sub_0205AFDC(u32 arg0, s32 arg1);

void sub_0205A940(MapObject *arg0, UnkStruct_sub_0205A940 *arg1)
{
    s32 sp0;
    enum MovementAction var_r1;
    s32 temp_r0;
    u8 *temp_r0_2;
    s32 temp_r6;
    s32 temp_r6_2;
    s32 temp_r6_3;
    s32 temp_r7;
    s32 var_r6;
    u32 var_r0;

    if (arg1->unk_02 == arg1->unk_04)
    {
        if (arg1->unk_06 == 0)
        {
            temp_r6 = MapObject_GetInitialX(arg0);
            if (temp_r6 == MapObject_GetXCoord(arg0))
            {
                arg1->unk_02 = (s16)(arg1->unk_02 + 1);
            }
        }
        else
        {
            temp_r6_2 = MapObject_GetInitialZ(arg0);
            if (temp_r6_2 == MapObject_GetZCoord(arg0))
            {
                arg1->unk_02 = (s16)(arg1->unk_02 + 1);
            }
        }
    }
    if (arg1->unk_02 == 3)
    {
        temp_r6_3 = MapObject_GetInitialX(arg0);
        temp_r7 = MapObject_GetInitialZ(arg0);
        sp0 = MapObject_GetXCoord(arg0);
        temp_r0 = MapObject_GetZCoord(arg0);
        if ((temp_r6_3 == sp0) && (temp_r7 == temp_r0))
        {
            arg1->unk_02 = 0;
        }
    }
    temp_r0_2 = sub_0205AAFC(arg1->unk_08);
    var_r6 = *(s32 *)(temp_r0_2 + (arg1->unk_02 * 4));
    MapObject_SetNextFacingDirection(arg0, var_r6);
    if (sub_0205ACE0(arg0) == 0)
    {
        MapObject_SetFacingDirection(arg0, var_r6);
    }
    var_r0 = sub_02059918(arg0, var_r6);
    if (1 & var_r0)
    {
        arg1->unk_02 = (s16)(arg1->unk_02 + 1);
        var_r6 = *(s32 *)(temp_r0_2 + (arg1->unk_02 * 4));
        MapObject_SetNextFacingDirection(arg0, var_r6);
        if (sub_0205ACE0(arg0) == 0)
        {
            MapObject_SetFacingDirection(arg0, var_r6);
        }
        var_r0 = sub_02059918(arg0, var_r6);
    }
    var_r1 = MOVEMENT_ACTION_WALK_NORMAL_NORTH;
    if (var_r0 != 0)
    {
        var_r1 = MOVEMENT_ACTION_WALK_ON_SPOT_NORMAL_NORTH;
    }
    sub_0205AE0C(arg0, sub_0205AFDC(var_r6, var_r1));
    if (sub_0205ACE0(arg0) == 1)
    {
        sub_0205AD0C(arg0, arg1->unk_0C);
    }
    MapObject_SetSingleMovement(arg0);
    arg1->unk_00 = 1;
}
