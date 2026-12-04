#include "global.h"

#include "heap.h"
#include "overlay_80_02239D74.h"


void *ov80_02239DD0(void *);

void *ov80_02239F48(void *);

UnkStruct_ov80_02239DB8_ptr *ov80_02239D74(void *arg0, void *arg1) {
    UnkStruct_ov80_02239DB8_ptr *dest;

    dest = Heap_Alloc(HEAP_ID_101, sizeof(UnkStruct_ov80_02239DB8_ptr));
    MI_CpuFill8(dest, 0U, sizeof(UnkStruct_ov80_02239DB8_ptr));
    dest->unk_0 = ov80_02239DD0(arg0);
    dest->unk_4 = ov80_02239F48(arg1);
    G2_SetBlendAlpha(4, 0x1F, 8, 9);
    return dest;
}

s32 ov80_02239EC4(void *);

s32 ov80_02239F94(void *);

void ov80_02239DB8(UnkStruct_ov80_02239DB8_ptr *ptr) {
    ov80_02239EC4(ptr->unk_0);
    ov80_02239F94(ptr->unk_4);
    Heap_Free(ptr);
}
