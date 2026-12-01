#include "global.h"

#include "overlay_99_pokeathlon_event_record.h"

s32 ov98_0221EFE8(u32, u32, u32);

s32 ov99_021E945C(PokeathlonEventRecordData *);

#if defined(SDK_PORT) || defined(NONMATCHING)
u16 ov99_021E94CC(void *, u16, u32, u32);
#else
u16 ov99_021E94CC(void *, u32, u32, u32);
#endif

s32 ov99_021E84EC(u32 *param_1, u32 param_2);

s32 ov99_021E84EC(u32 *param_1, u32 param_2) {
    u32 uVar1;
    u32 uVar2;

    uVar1 = ov99_021E94CC(((PokeathlonEventRecord *)param_1)->data, param_2, 0, *(u32 *)&((PokeathlonEventRecord *)param_1)->linkMode);
    uVar2 = ov99_021E945C(((PokeathlonEventRecord *)param_1)->data);
    return ov98_0221EFE8(param_2 & 0xff, uVar2, uVar1);
}
