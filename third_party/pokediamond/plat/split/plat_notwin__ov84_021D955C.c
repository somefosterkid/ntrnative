/* ov84_021D955C: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "heap.h"

#include "../notwin/ov84_end_credits.h"

Sprite *ov84_021D82AC(DpEndCreditsApp *app);

DpEndCreditsCityScene *ov84_021D955C(DpEndCreditsApp *app, BgConfig *bgConfig) {
    DpEndCreditsCityScene *temp_r0;

    temp_r0 = Heap_Alloc(0x4BU, sizeof(DpEndCreditsCityScene));
    if (temp_r0 != NULL) {
        temp_r0->app = app;
        temp_r0->bgConfig = bgConfig;
        temp_r0->unk_64 = 0;
        temp_r0->unk_68 = 0;
        temp_r0->unk_4C = ov84_021D82AC(app);
        temp_r0->unk_50 = NULL;
        temp_r0->unk_08 = NULL;
        temp_r0->unk_0C = NULL;
        temp_r0->unk_48 = NULL;
        temp_r0->unk_54 = 0;
        temp_r0->unk_5C = 0;
    }
    return temp_r0;
}
