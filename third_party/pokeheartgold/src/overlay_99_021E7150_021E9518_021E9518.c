#include "global.h"

#include "error_handling.h"
#include "pm_string.h"
#include "overlay_99_pokeathlon_event_record.h"

String *ov99_021E9518(PokeathlonEventRecordData *arg0, s32 arg1, s32 arg2);

String *ov99_021E9518(PokeathlonEventRecordData *arg0, s32 arg1, s32 arg2) {
    if (arg0 == NULL) {
        GF_AssertFail();
    }
    CopyU16ArrayToString(arg0->name, (const u16 *)(arg0->args->recordsLink[arg1].unk_28 + 8 + (0x18 * arg2)));
    return arg0->name;
}
