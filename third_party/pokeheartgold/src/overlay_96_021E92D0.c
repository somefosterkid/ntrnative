#include "global.h"

#include "pokeathlon/pokeathlon.h"

#include "error_handling.h"
#include "fashion_case.h"
#include "heap.h"
#include "obj_char_transfer.h"
#include "obj_pltt_transfer.h"
#include "unk_0200B150.h"
#include "pm_string.h"
#include "save.h"
#include "overlay_96_text_list.h"

void ov96_021E92D0(void);

void ov96_021E92D0(void) {
    OamManager_Free();
    ObjCharTransfer_Destroy();
    ObjPlttTransfer_Destroy();
}

Ov96TextList *ov96_021E92E0(enum HeapID heapId) {
    Ov96TextList *v0;
    s32 v2;
    Ov96TextList *dest;

    dest = Heap_Alloc(heapId, sizeof(Ov96TextList));
    v0 = dest;
    MI_CpuFill8(dest, 0U, sizeof(Ov96TextList));
    v2 = 0;
    do {
        v0->entries[v2].text = String_New(0x25U, heapId);
        v0->entries[v2].text2 = String_New(0xBU, heapId);
        v2 += 1;
    } while (v2 < 0xC);
    return v0;
}

void ov96_021E9320(Ov96TextList *ptr) {
    s32 v0;

    v0 = 0;
    do {
        String_Delete(ptr->entries[v0].text);
        String_Delete(ptr->entries[v0].text2);
        v0 += 1;
    } while (v0 < 0xC);
    Heap_Free(ptr);
}

Ov96TextEntry *ov96_021E9344(Ov96TextList *arg0);

Ov96TextEntry *ov96_021E9344(Ov96TextList *arg0) {
    s32 v0;

    if (arg0->count >= 4) {
        GF_AssertFail();
    }
    if (arg0->count >= arg0->capacity) {
        GF_AssertFail();
    }
    v0 = arg0->count;
    arg0->count = v0 + 1;
    return &arg0->entries[v0];
}
