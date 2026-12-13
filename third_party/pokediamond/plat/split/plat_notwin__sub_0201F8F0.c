/* Billboard_TryRequestVRAMTransfer: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "billboard_vram_transfer.h"

#include "../notwin/sub_0201F86C.h"

void Billboard_TryRequestVRAMTransfer(UnkStruct_sub_0201F8F0 *arg0) {
    if (arg0->unk_A8 == 2) {
        BillboardVRAMTransfer_Request(arg0->unk_A4, arg0->unk_AC);
    }
}
