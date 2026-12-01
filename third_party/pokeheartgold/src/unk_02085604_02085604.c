#include "global.h"
#include "unk_struct_02089688.h"

void sub_02085604(UnkStruct_02089688 *arg0, s32 arg1);

void sub_02085604(UnkStruct_02089688 *arg0, s32 arg1) {
    s32 v0;
    s32 v1;

    arg0->unk_2D8 = arg0->unk_2D4;
    arg0->unk_2D4 = arg1;
    arg0->unk_2DC = 0;
    arg0->unk_2E0 = 0;
    arg0->unk_2E4 = 0;
    arg0->unk_2E8 = 0;
    v0 = arg0->unk_2D4;
#if defined(SDK_PORT) || defined(NONMATCHING)
    if (v0 != 0) {
        s32 i = v0 - 1;
        arg0->unk_2DC = arg0->unk_2AA[i][0];
        arg0->unk_2E0 = arg0->unk_2AA[i][1];
    }
    v1 = arg0->unk_2D8;
    if (v1 != 0) {
        s32 i = v1 - 1;
        arg0->unk_2E4 = arg0->unk_2AA[i][0];
        arg0->unk_2E8 = arg0->unk_2AA[i][1];
    }
#else
    if (v0 != 0) {
        arg0->unk_2DC = *(u16 *)((u8 *)((u8 *)arg0 + ((v0 - 1) * 4)) + 0x2AA);
        arg0->unk_2E0 = *(u16 *)((u8 *)((u8 *)arg0 + ((arg0->unk_2D4 - 1) * 4)) + 0x2AC);
    }
    v1 = arg0->unk_2D8;
    if (v1 != 0) {
        arg0->unk_2E4 = *(u16 *)((u8 *)((u8 *)arg0 + ((v1 - 1) * 4)) + 0x2AA);
        arg0->unk_2E8 = *(u16 *)((u8 *)((u8 *)arg0 + ((arg0->unk_2D8 - 1) * 4)) + 0x2AC);
    }
#endif
}
