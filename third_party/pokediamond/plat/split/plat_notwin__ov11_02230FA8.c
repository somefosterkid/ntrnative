/* ov11_02230FA8: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/heap.h"
#include "field_battle_data_transfer.h"
#include "struct_defs/pokemon.h"
#include "tv_segment.h"

#include "../notwin/ov11_02230FA8.h"

void ov11_02230FA8(UnkStruct_ov11_02230FA8 *arg0, Pokemon *arg1) {
    CaptureAttempt_Init(arg0->unk_9C, arg1, (s32) arg0->unk_241C, (s32) arg0->unk_241E, HEAP_ID_5);
}
