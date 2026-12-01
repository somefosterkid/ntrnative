#include "global.h"

#include "error_handling.h"
#include "overlay_96_ov96_cb_table.h"

void ov96_0221A730(s32 *param_1);

void ov96_0221A5B8(s32 *param_1, s32 param_2);

void ov96_0221A5B8(s32 *param_1, s32 param_2) {
    if (ov96_0221D9C8[param_2] == NULL) {
        ov96_0221A730(param_1);
        return;
    }
    GF_AssertFail();
    return;
}
