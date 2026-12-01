#include "global.h"
#include "error_handling.h"
#include "overlay_99_pokeathlon_event_record.h"

void *ov99_021E9430(PokeathlonEventRecordData *arg0, u32 arg1, s32 arg2);

s32 ov99_021E94FC(PokeathlonEventRecordData *arg0, u32 arg1, s32 arg2);

s32 ov99_021E94FC(PokeathlonEventRecordData *arg0, u32 arg1, s32 arg2) {
    return ((Pokeathlon_RecordsSolo *)ov99_021E9430(arg0, arg1, arg2))->unk_28;
}

PlayerProfile *ov99_021E9508(PokeathlonEventRecordData *arg0);

PlayerProfile *ov99_021E9508(PokeathlonEventRecordData *arg0) {
    if (arg0 == NULL) {
        GF_AssertFail();
    }
    return arg0->args->profile;
}
