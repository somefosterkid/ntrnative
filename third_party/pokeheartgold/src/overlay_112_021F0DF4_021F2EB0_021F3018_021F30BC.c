#include "global.h"

#include "overlay_112_sprite_app.h"

typedef struct UnkStruct_ov112_021F30BC_Src {
    void *data;
    u32 unk4;
    u16 unk8;
    u8 unkA_0 : 5;
    u8 unkA_5 : 2;
    u8 unkA_7 : 1;
} UnkStruct_ov112_021F30BC_Src;

void ov112_021F30BC(Ov112Record *dst, UnkStruct_ov112_021F30BC_Src *src);

void ov112_021F30BC(Ov112Record *dst, UnkStruct_ov112_021F30BC_Src *src) {
    MI_CpuFill8(dst, 0, sizeof(Ov112Record));
    MI_CpuCopy8(src->data, dst->nicknameA, 0x16);
    dst->speciesA = src->unk8;
    dst->bitsA.lo = src->unkA_0;
    dst->bitsA.mid = src->unkA_5;
    dst->bitsA.hi = src->unkA_7;
    dst->unk_7C = src->unk4;
    dst->kind = 0x1a;
    dst->timestamp = -1;
}
