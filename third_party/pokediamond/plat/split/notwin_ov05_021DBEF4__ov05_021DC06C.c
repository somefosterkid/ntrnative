#include <nitro.h>

#include "heap.h"

typedef struct UnkStruct_ov05_021DC06C_1 {
    void *unk_00;
    u16 unk_04;
    u16 unk_06;
    u8 unk_08[0x10];
} UnkStruct_ov05_021DC06C_1;

typedef struct UnkStruct_ov05_021DC06C {
    u8 unk_00[0x10];
    UnkStruct_ov05_021DC06C_1 unk_10[1];
} UnkStruct_ov05_021DC06C;

void ov05_021DC06C(UnkStruct_ov05_021DC06C *param0, int param1)
{
    if (param0 == NULL) {
        return;
    }

    if (param0->unk_10[param1].unk_00 != NULL) {
        Heap_Free(param0->unk_10[param1].unk_00);
        param0->unk_10[param1].unk_00 = NULL;
    }

    param0->unk_10[param1].unk_04 = 0;
    param0->unk_10[param1].unk_06 = 0;
}
