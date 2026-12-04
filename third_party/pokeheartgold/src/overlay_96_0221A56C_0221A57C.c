#include "global.h"

#include "error_handling.h"
#include "overlay_96_ov96_cb_table.h"
#include "overlay_96_text_list.h"

Ov96TextEntry *ov96_021E94EC(s32 *, u32);

void ov96_0221A57C(void *arg0, s32 arg1);

void ov96_0221A57C(void *arg0, s32 arg1) {
    Ov96_CbFn v1;
    u8 v2;
    Ov96TextEntry *v0;

    v1 = ov96_0221D9C8[arg1];
    if (v1 != NULL) {
        v2 = 0;
        do {
            v0 = ov96_021E94EC(arg0, v2);
            v0->score = v1((u16)v0->value);
            v2 += 1;
        } while ((u32)v2 < 4U);
        return;
    }
    GF_AssertFail();
}
