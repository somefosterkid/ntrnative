#include "heap.h"

typedef struct UnkStruct_ov05_021F37E0_1 {
    u8 unk_00[0x5C];
    void *unk_5C;
} UnkStruct_ov05_021F37E0_1;

typedef struct UnkStruct_ov05_021F37E0 {
    enum HeapID heapID;
    int count;
    int unk_08;
    UnkStruct_ov05_021F37E0_1 *entries;
} UnkStruct_ov05_021F37E0;

void ov05_021F383C(UnkStruct_ov05_021F37E0_1 *param0);

void ov05_021F37E0(UnkStruct_ov05_021F37E0 *param0)
{
    UnkStruct_ov05_021F37E0_1 *v0;

    if (param0->count == 0) {
        return;
    }

    v0 = param0->entries;

    if (v0 == NULL) {
        return;
    }

    while (TRUE) {
        if (v0->unk_5C != NULL) {
            ov05_021F383C(v0);
        }

        v0++;

        if (--param0->count == 0) {
            break;
        }
    }

    Heap_FreeExplicit(param0->heapID, param0->entries);
}
