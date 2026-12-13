#include "global.h"

#include "field_types_def.h"
#include "map_object.h"
#include "unk_02061284.h"
#include "error_handling.h"
#include "math_util.h"

void MapObject_ForceSetHeldMovement(LocalMapObject *, u32);

u32 sub_02060BB8(LocalMapObject *, u32);


u32 sub_02062050(LocalMapObject *param_1);

void sub_0206207C(LocalMapObject *param_1, u8 *param_2);

u32 sub_0206234C(u32, u32);

void sub_020620F8(LocalMapObject *param_1, void *param_2);
s32 sub_02062428(LocalMapObject *mapObj);
void sub_02061AEC(LocalMapObject *param_1, u8 param_2, u8 param_3, u32 param_4);


void sub_02061C40(LocalMapObject *param_1, u8 *param_2);

u32 sub_02061D50(LocalMapObject *param_1, u8 *param_2);

void sub_02061D80(LocalMapObject *param_1);

void sub_02061D90(LocalMapObject *param_1);

void sub_02061DA0(LocalMapObject *param_1);

void sub_02061DB0(LocalMapObject *param_1);

void sub_02061DC0(LocalMapObject *param_1);

void sub_02061DD0(LocalMapObject *param_1);

void sub_02061DE0(LocalMapObject *param_1);

void sub_02061DF0(LocalMapObject *param_1);

s32 sub_02061E00(const s32 *param_1, s32 param_2);

s32 sub_02061E20(const s32 *param_1, s32 param_2);

s32 sub_02061E44(s32 param_1, s32 param_2);

const s32 *sub_02061E6C(s32 param_1) {
    const MapObjectDirectionPattern *pPattern;
    s32 iVar2;

    pPattern = _020FD838;
    iVar2 = 0;
    do {
        if (iVar2 == param_1) {
            return pPattern->directions;
        }
        pPattern = pPattern + 1;
        iVar2 = pPattern->id;
    } while (iVar2 != 0x27);
    GF_AssertFail();
    return NULL;
}
