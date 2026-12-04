#include "global.h"

#include "field_types_def.h"
#include "follow_mon.h"
#include "map_object.h"
#include "unk_struct_02069_ca8.h"

void MapObject_ForceSetHeldMovement(LocalMapObject *, u32);

BOOL sub_02062428(LocalMapObject *);

u32 sub_02065C48(LocalMapObject *param_1, UnkStruct_02069CA8 *param_2);

u32 sub_02065C48(LocalMapObject *param_1, UnkStruct_02069CA8 *param_2) {
    u8 uVar1;
    s32 iVar2;
    iVar2 = sub_02062428(param_1);
    if (iVar2 == 1) {
        param_2->unk_02 = param_2->unk_02 + 1;
        if (2 <= ((u8)param_2->unk_02)) {
            MapObject_ClearSingleMovement(param_1);
            param_2->unk_00 = 0;
            param_2->unk_03 = 0;
            uVar1 = 0xfff9;
            param_2->unk_0A = param_2->unk_0A & ((char)uVar1);
            return 0;
        }
        uVar1 = sub_02069ED4(param_1);
        MapObject_ForceSetHeldMovement(param_1, uVar1);
    }
    param_2->unk_03 = param_2->unk_03 + 1;
    return 0;
}
