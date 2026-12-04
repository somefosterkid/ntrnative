#include "global.h"

#include "field_types_def.h"
#include "map_object.h"
#include "unk_02061284.h"

void sub_020613D0(LocalMapObject *param_1, u32 param_2, u32 param_3, u32 param_4);

void MapObject_ForceSetHeldMovement(LocalMapObject *, u32);
s32 sub_02060BB8(LocalMapObject *, u32);
int sub_020615F0(LocalMapObject *param_1, s32 param_2);

typedef struct UnkStruct_020613F8 {
    s16 state;
    s16 timer;
    s32 checkCollision;
    u32 movement;
    u32 direction;
} UnkStruct_020613F8;
u32 sub_0206234C(u32, u32);
s32 sub_02062428(LocalMapObject *);

void sub_020613B0(LocalMapObject *param_1) {
    sub_020613D0(param_1, 0xc, 0xc, 0);
    return;
}

void sub_020613C0(LocalMapObject *param_1) {
    sub_020613D0(param_1, 0xc, 0xd, 0);
    return;
}

void sub_020613D0(LocalMapObject *param_1, u32 param_2, u32 param_3, u32 param_4) {
    UnkStruct_020613F8 *puVar1;

    puVar1 = (UnkStruct_020613F8 *)sub_0205F370(param_1, sizeof(UnkStruct_020613F8));
    puVar1->checkCollision = param_4;
    puVar1->movement = param_2;
    puVar1->direction = param_3;
    sub_0205F328(param_1, 0);
    MapObject_ClearSingleMovement(param_1);
    return;
}

void sub_020613F8(LocalMapObject *param_1) {
    UnkStruct_020613F8 *psVar1;
    u32 uVar2;
    u32 uVar3;
    s32 iVar4;

    psVar1 = (UnkStruct_020613F8 *)sub_0205F394(param_1);
    switch (psVar1->state) {
    case 0:
        MapObject_ClearSingleMovement(param_1);
        MapObject_ClearEndMovement(param_1);
        uVar2 = MapObject_GetFacingDirection(param_1);
        uVar3 = sub_0206234C(uVar2, 0);
        MapObject_ForceSetHeldMovement(param_1, uVar3);
        psVar1->state = psVar1->state + 1;
        return;
    case 1:
        iVar4 = sub_02062428(param_1);
        if (iVar4 == 0) {
            return;
        }
        iVar4 = sub_02061E20(_020FD7B8, -1);
        psVar1->timer = (s16)iVar4;
        psVar1->state = psVar1->state + 1;
    case 2:
        psVar1->timer = psVar1->timer + -1;
        if (psVar1->timer == 0) {
            psVar1->state = psVar1->state + 1;
code_r0x020001fa:
            uVar2 = sub_02061E44(psVar1->direction, -1);
            MapObject_SetOrQueueFacing(param_1, uVar2);
            if ((psVar1->checkCollision == 1) && (iVar4 = sub_020615F0(param_1, uVar2), iVar4 == 0)) {
                psVar1->state = 0;
                return;
            }
            iVar4 = sub_02060BB8(param_1, uVar2);
            if (iVar4 != 0) {
                psVar1->state = 0;
                return;
            }
            uVar3 = sub_0206234C(uVar2, psVar1->movement);
            MapObject_ForceSetHeldMovement(param_1, uVar3);
            MapObject_SetSingleMovement(param_1);
            psVar1->state = psVar1->state + 1;
            goto code_r0x02000256;
        }
        break;
    case 3:
        goto code_r0x020001fa;
    case 4:
code_r0x02000256:
        iVar4 = sub_02062428(param_1);
        if (iVar4 != 0) {
            MapObject_ClearSingleMovement(param_1);
            psVar1->state = 0;
        }
        break;
    default:
        break;
    }
    return;
}
