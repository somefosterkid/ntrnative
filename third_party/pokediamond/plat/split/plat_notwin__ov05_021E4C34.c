/* OpenArchive: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/heap.h"
#include "constants/narc.h"
#include "overlay005/field_effect_manager.h"

enum HeapID ov05_021E4C30(void);
NARC *NARC_New(enum NarcID narcID, enum HeapID heapID);

void OpenArchive(FieldEffectManager *fieldEffMan) {
    fieldEffMan->unk_20 = (UnkStruct_ov5_021DF8FC *) NARC_New(NARC_INDEX_DATA__MMODEL__FLDEFF, ov05_021E4C30());
}
