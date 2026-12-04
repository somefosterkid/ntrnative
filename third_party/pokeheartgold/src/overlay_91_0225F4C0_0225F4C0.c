#include "global.h"
struct UnkStruct_ov115_02261ADC;

#include "filesystem.h"
#include "gf_3d_vramman.h"
#include "heap.h"
#include "overlay_91.h"
#include "overlay_91_unk_struct_ov115_02260d78.h"
#include "overlay_91_unk_struct_ov115_02261_adc.h"

void ov91_0225F434(void);

s32 ov91_0225FD2C(void *, s32, s32, enum HeapID);

static void ov91_0225F4C0(UnkStruct_ov115_02261ADC *arg0, s32 arg1, s32 arg2, enum HeapID heapID) {
    *((GF3DVramMan * *)&arg0->unk_18) = GF_3DVramMan_Create(heapID, 0, 1, 0, 4, ov91_0225F434);
    ov91_0225FD2C(arg0, arg1, arg2, heapID);
}

s32 ov91_0225FDC8(UnkStruct_ov115_02261ADC *param0);

void ov91_0225F4F8(struct UnkStruct_ov115_02261ADC *arg0);

void ov91_0225F4F8(UnkStruct_ov115_02261ADC *arg0) {
    ov91_0225FDC8(arg0);
    GF_3DVramMan_Delete(*((GF3DVramMan * *)&arg0->unk_18));
}

void *ov90_02258BD4(struct SpriteList *, enum HeapID);

s32 ov91_0225D628(void *, void *, s32, s32, enum HeapID);

void ov91_0225D8F0(UnkStruct_ov115_022617E8 *, UnkStruct_ov115_02261ADC *, const UnkStruct_ov115_02262F50 *, s32, s32, NARC *, enum HeapID);

s32 ov91_0225DBD0(void *, s32, s32, enum HeapID);

void ov91_0225F414(void);

void ov91_0225F878(UnkStruct_ov115_02261ADC *, enum HeapID);

void ov91_0225FA9C(UnkStruct_ov115_02261ADC *, enum HeapID);

void ov91_0225FB80(UnkStruct_ov115_02261ADC *, NARC *, enum HeapID);

void ov91_0225FCD8(UnkStruct_ov115_02261ADC *, enum HeapID);

void ov91_0225FDE0(BgConfig **, NARC *, s32, enum HeapID);

void ov91_0225FF00(UnkStruct_ov115_02263DF8 *, NARC *, enum HeapID, NNSFndAllocator *);

void ov91_022604F4(UnkStruct_ov115_02261ADC *, NARC *, enum HeapID);

void ov91_02260C48(UnkStruct_ov115_02261ADC *, UnkStruct_ov115_02264BA0 *, s32, enum HeapID);

void ov91_02260D14(UnkStruct_ov115_02261ADC *, UnkStruct_ov115_02264C90 *, s32, enum HeapID);

void ov91_02260F50(UnkStruct_ov115_02264FA0 *, UnkStruct_ov115_02261ADC *, NARC *, s32, s32, enum HeapID, NNSFndAllocator *);

void ov91_022613AC(UnkStruct_ov115_022653CC *, u8);

void ov91_02261580(UnkStruct_ov115_02265788 *, UnkStruct_ov115_02261ADC *, NARC *, enum HeapID);

void ov91_0225F508(UnkStruct_ov115_02260D78 *arg0, enum HeapID heapID);

void ov91_0225F508(UnkStruct_ov115_02260D78 *arg0, enum HeapID heapID) {
    NARC *narc;

    HeapExp_FndInitAllocator(&arg0->unk_1AB4.unk_6BBC, heapID, 0x20);
    ov91_0225F414();
    ov91_0225F4C0(&arg0->unk_1AB4, arg0->unk_10, arg0->unk_14, heapID);
    ov91_0225F878(&arg0->unk_1AB4, heapID);
    ov91_0225FA9C(&arg0->unk_1AB4, heapID);
    ov91_0225FCD8(&arg0->unk_1AB4, heapID);
    narc = NARC_New(NARC_a_1_8_9, heapID);
    ov91_0225FB80(&arg0->unk_1AB4, narc, heapID);
    ov91_02260F50(&arg0->unk_1AB4.unk_204, &arg0->unk_1AB4, narc, arg0->unk_10, arg0->unk_14, heapID, &arg0->unk_1AB4.unk_6BBC);
    ov91_0225FF00(&arg0->unk_1AB4.unk_524, narc, heapID, &arg0->unk_1AB4.unk_6BBC);
    ov91_022604F4(&arg0->unk_1AB4, narc, heapID);
    ov91_02260C48(&arg0->unk_1AB4, &arg0->unk_1AB4.unk_6A34, arg0->unk_14, heapID);
    ov91_02260D14(&arg0->unk_1AB4, &arg0->unk_1AB4.unk_6A3C, arg0->unk_14, heapID);
    ov91_0225FDE0(&arg0->unk_1AB4.unk_00, narc, arg0->unk_14, heapID);
    ov91_0225D8F0(&arg0->unk_1AB4.unk_4E8, &arg0->unk_1AB4, arg0->unk_877C, arg0->unk_10, arg0->unk_14, narc, heapID);
    ov91_0225DBD0(&arg0->unk_1AB4, arg0->unk_10, arg0->unk_14, heapID);
    ov91_0225D628(&arg0->unk_1AB4.unk_3E8, &arg0->unk_1AB4, arg0->unk_10, arg0->unk_14, heapID);
    ov91_022613AC(&arg0->unk_1AB4.unk_758, arg0->unk_14);
    ov91_02261580(&arg0->unk_1AB4.unk_6B1C, &arg0->unk_1AB4, narc, heapID);
    NARC_Delete(narc);
    arg0->unk_1AB4.unk_754 = ov90_02258BD4(arg0->unk_1AB4.unk_1C, heapID);
}
