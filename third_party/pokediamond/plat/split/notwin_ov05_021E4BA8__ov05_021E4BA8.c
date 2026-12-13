#include <nitro.h>

typedef struct UnkStruct_ov05_021E4BA8 {
    u8 unk_00[0x14];
    void *unk_14;
    u8 unk_18[0x4];
    void *unk_1C;
} UnkStruct_ov05_021E4BA8;

void FinishAndFreeAnimations(UnkStruct_ov05_021E4BA8 *param0);
void ov05_021E4CDC(UnkStruct_ov05_021E4BA8 *param0);
void ov05_021E4E5C(UnkStruct_ov05_021E4BA8 *param0);
void ov05_021E4C48(UnkStruct_ov05_021E4BA8 *param0);
void ov05_021F5A5C(void *param0, void *param1);
void ResourceHeap_Free(void *param0);

void ov05_021E4BA8(UnkStruct_ov05_021E4BA8 *param0)
{
    void *v0 = param0->unk_14;

    FinishAndFreeAnimations(param0);
    ov05_021E4CDC(param0);
    ov05_021E4E5C(param0);
    ov05_021E4C48(param0);
    ov05_021F5A5C(v0, param0->unk_1C);
    ov05_021F5A5C(v0, param0);
    ResourceHeap_Free(v0);
}
