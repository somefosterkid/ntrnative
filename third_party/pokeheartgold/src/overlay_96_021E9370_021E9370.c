#include "global.h"

#include "error_handling.h"
#include "overlay_96_text_list.h"

Ov96TextEntry *ov96_021E9370(Ov96TextList *list, u32 idx);

Ov96TextEntry *ov96_021E9370(Ov96TextList *list, u32 idx) {
    if (idx >= 4U) {
        GF_AssertFail();
    }
    if ((s32)idx >= list->capacity) {
        GF_AssertFail();
    }
    return &list->entries[idx];
}
