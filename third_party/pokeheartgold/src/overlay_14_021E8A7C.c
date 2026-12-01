#include "global.h"

#include "heap.h"
#include "pokemon_summary_args.h"
#include "pokemon_storage_system.h"
#include "overlay_14_box_funcs.h"

s32 ov14_021E8A7C(UnkStruct_ov14_boxapp *arg0) {
    u8 v1;
    PokemonSummaryArgs *v0;

    v0 = arg0->summaryArgs;
    if (arg0->unk26[1] == 0) {
        v1 = v0->partySlot;
        if ((u32) arg0->unk21 < 0x1EU) {
            arg0->unk21 = v1;
        } else {
            arg0->unk21 = (u8)(v1 + 0x1E);
        }
    }
    if (((u32) arg0->unk21 < 0x1EU) && (v0->unk38 == 1)) {
        PCStorage_SetBoxModified(arg0->storage, arg0->unk1F);
    }
    Heap_Free(arg0->summaryArgs);
    return 0;
}
