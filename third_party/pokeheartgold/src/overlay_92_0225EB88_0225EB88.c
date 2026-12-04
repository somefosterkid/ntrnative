#include "global.h"

#include "heap.h"
#include "overlay_92.h"
#include "overlay_92_unk_struct_ov116_02262a8c.h"

void ov92_0225EBE0(UnkStruct_ov116_02262A8C *param0);

UnkStruct_ov116_02262A8C *ov92_0225EB88(int arg0, u32 arg1, UnkStruct_ov116_022649E4 *arg2) {
    UnkStruct_ov116_02262A8C *v0;

    v0 = Heap_Alloc(HEAP_ID_113, sizeof(UnkStruct_ov116_02262A8C));
    memset(v0, 0, sizeof(UnkStruct_ov116_02262A8C));
    v0->unk_04 = arg0;
    v0->unk_00 = arg1;
    v0->unk_08 = 0;
    v0->unk_0C = 0;
    v0->unk_14 = arg2;
    v0->unk_2874 = 0;
    v0->unk_20C4.unk_00 = v0->unk_279C.unk_0C;
    v0->unk_20C4.unk_04 = &v0->unk_279C.unk_0C;
    v0->unk_279C.unk_B4 = 0;
    ov92_0225EBE0(v0);
    return v0;
}
