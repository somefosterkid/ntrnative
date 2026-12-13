/* ov49_02254920: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/poketch/poketch_button.h"
#include "heap.h"
#include "overlay005/bdhc.h"

#include "../notwin/ov49_0225489C.h"

void ov49_02254A78(s32);

void ov49_02254920(UnkStruct_ov49_02254920 *arg0) {
    PoketchButtonManager_Free(arg0->unk_70);
    ov49_02254A78(arg0->unk_68);
    Heap_Free(arg0);
}
