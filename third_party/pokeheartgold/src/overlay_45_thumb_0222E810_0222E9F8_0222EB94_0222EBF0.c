#include "global.h"
#include "overlay_45_unk_struct_ov66_022336_c4.h"

#include "error_handling.h"

s32 ov45_0222FBD8(void *, s32);

BOOL ov45_0222EBF0(s32 arg0);

BOOL ov45_0222EBF0(s32 arg0) {
    if (_022577C0 == 0) {
        GF_AssertFail();
    }
    return ov45_0222FBD8(_022577C0, arg0);
}
