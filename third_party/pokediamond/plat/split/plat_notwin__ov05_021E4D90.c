/* InitAnimManagerList: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/heap.h"
#include "overworld_anim_manager.h"

#include "../notwin/ov05_021E4D90.h"

void InitAnimManagerList(UnkStruct_ov05_021E4D90 *arg0) {
    arg0->unk_24 = OverworldAnimManagerList_New(arg0->unk_04, arg0->unk_0C);
}
