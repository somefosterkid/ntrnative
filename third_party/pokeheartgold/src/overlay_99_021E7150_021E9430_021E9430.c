#include "global.h"
#include "error_handling.h"
#include "overlay_99_pokeathlon_event_record.h"

void *ov99_021E9430(PokeathlonEventRecordData *arg0, u32 arg1, s32 arg2);

void *ov99_021E9430(PokeathlonEventRecordData *arg0, u32 arg1, s32 arg2) {
    if (arg1 >= 0xAU) {
        GF_AssertFail();
    }
    if (arg2 != 0) {
        return &arg0->args->recordsLink[arg1];
    }
    return &arg0->records[arg1];
}
