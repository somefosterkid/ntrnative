#include "heap.h"

typedef struct UnkStruct_ov05_021F2160_2 {
    u8 unk_00[0x28];
} UnkStruct_ov05_021F2160_2;

typedef struct UnkStruct_ov05_021F2160_1 {
    u32 unk_00;
    UnkStruct_ov05_021F2160_2 *unk_04;
} UnkStruct_ov05_021F2160_1;

typedef struct UnkStruct_ov05_021F2160 {
    u8 unk_00[0xE4];
    UnkStruct_ov05_021F2160_2 *unk_E4;
    u8 unk_E8[0xC];
    UnkStruct_ov05_021F2160_1 *unk_F4;
} UnkStruct_ov05_021F2160;

void ov05_021F2160(UnkStruct_ov05_021F2160 *param0, int param1)
{
    UnkStruct_ov05_021F2160_2 *v0;
    UnkStruct_ov05_021F2160_1 *v1;

    v0 = Heap_Alloc(HEAP_ID_FIELD1, sizeof(UnkStruct_ov05_021F2160_2) * param1);
    param0->unk_E4 = v0;
    GF_ASSERT(v0 != NULL);

    v1 = Heap_Alloc(HEAP_ID_FIELD1, sizeof(UnkStruct_ov05_021F2160_1) * param1);
    param0->unk_F4 = v1;
    GF_ASSERT(v1 != NULL);

    do {
        v1->unk_00 = 0xFFFF;
        v1->unk_04 = v0;
        v1++;
        v0++;
    } while (--param1);
}
