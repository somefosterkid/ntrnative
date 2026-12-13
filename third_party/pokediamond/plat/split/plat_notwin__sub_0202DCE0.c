/* CommInfo_FinishReading: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/sub_0202DCE0.h"

extern UnkStruct_sub_0202DCE0 *UNK_021C59E4;

void CommInfo_FinishReading(void) {
    if (UNK_021C59E4 != NULL) {
        UNK_021C59E4->unk_3A0 = 1;
    }
}
