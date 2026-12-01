#include "global.h"

#include "error_handling.h"
#include "overlay_99_pokeathlon_event_record.h"
#include "pokeathlon/pokeathlon_save.h"

u16 ov98_0221F01C(const Pokeathlon_RecordsSolo *, u32);

void *ov99_021E9430(PokeathlonEventRecordData *, u32, s32);

u16 ov99_021E94CC(PokeathlonEventRecordData *arg0, u16 arg1, u32 arg2, s32 arg3);

u16 ov99_021E94CC(PokeathlonEventRecordData *arg0, u16 arg1, u32 arg2, s32 arg3) {
    if (arg0 == 0) {
        GF_AssertFail();
    }
    if (arg2 >= 5U) {
        GF_AssertFail();
    }
    return ov98_0221F01C(ov99_021E9430(arg0, (u8)arg1, arg3), arg2);
}
