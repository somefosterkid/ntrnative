/* sub_0202D27C: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c+hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "nitro/wm/common/wm.h"

#include "../notwin/sub_0202D27C.h"

extern UnkStruct_sub_0202D27C_1 UNK_021C59D8;

void sub_0202D27C(void *wm_callback) {
    WMCallback *callback = wm_callback;

    if (callback->errcode == WM_ERRCODE_SUCCESS) {
        UNK_021C59D8.unk_04->unk_1344 = 1;
    }
}
