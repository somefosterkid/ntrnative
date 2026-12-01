#include "global.h"

#include "heap.h"
#include "link_battle_comm_state.h"
#include "overlay_12_field_battle_dto.h"
#include "save_palpad.h"
#include "unk_02035900.h"

s32 sub_02037190(void);

s32 sub_02075554(void *, void *, void *);

BOOL sub_0207527C(LinkBattleCommState *arg0);

BOOL sub_0207527C(LinkBattleCommState *arg0) {
    s32 var_r0;
    s32 var_r4;
#if defined(SDK_PORT) || defined(NONMATCHING)
    SavePalPad **var_r5;
#else
    LinkBattleCommState *var_r5;
#endif
    FieldBattleDTO *temp_r4;

    if (sub_02037190() != 0x108) {
        return 0;
    }
    temp_r4 = arg0->dto;
#if defined(SDK_PORT) || defined(NONMATCHING)
    if (0x80 & temp_r4->battleType) {
        var_r0 = sub_0203769C() * 2;
    } else {
        var_r0 = sub_0203769C();
    }
    sub_02075554(temp_r4->trainerInfo[var_r0], temp_r4->palPad, arg0->sendBuffer);
    var_r4 = 0;
    var_r5 = arg0->palPad;
    do {
        *var_r5 = Heap_Alloc(HEAP_ID_BATTLE, 0x88U);
        var_r4 += 1;
        var_r5++;
    } while (var_r4 < 4);
#else
    if (0x80 & temp_r4->battleType) {
        var_r0 = sub_0203769C() * 8;
    } else {
        var_r0 = sub_0203769C() * 4;
    }
    sub_02075554(*(void **)((u8 *)temp_r4->trainerInfo + var_r0), temp_r4->palPad, arg0->sendBuffer);
    var_r4 = 0;
    var_r5 = arg0;
    do {
        *(void **)((u8 *)var_r5 + 0x10) = Heap_Alloc(HEAP_ID_BATTLE, 0x88U);
        var_r4 += 1;
        var_r5 = (void *)((u8 *)var_r5 + 4);
    } while (var_r4 < 4);
#endif
    return 1;
}
