#include "unk_02008AA4.h"

#include "global.h"

#include "GX_vramcnt.h"
#include "heap.h"
#include "oam.h"
#include "unk_02008DEC.h"
#include "unk_0200BB14.h"

extern void sub_0202134C(void *, u32);
extern struct SpriteList *SpriteList_New(struct UnkStruct_0201FCB0 *);
extern void SetRenderSurfaceViewRect(void *, u32 *);
extern void CharTransfer_ReserveVramRange(u32, u32, u32);
extern void PlttTransfer_MarkReservedSlots(u32, u32);

void SpriteResourcesHeader_Init(struct UnkStruct_0200BB14_sub *param0,
    s32 param1,
    s32 param2,
    s32 param3,
    s32 param4,
    s32 param5,
    s32 param6,
    u32 param7,
    u32 param8,
    struct UnkStruct_02008DEC_1 *param9,
    struct UnkStruct_02008DEC_1 *param10,
    struct UnkStruct_02008DEC_1 *param11,
    struct UnkStruct_02008DEC_1 *param12,
    struct UnkStruct_02008DEC_1 *param13,
    struct UnkStruct_02008DEC_1 *param14) {
    struct UnkStruct_02008DEC_sub *r7;
    struct UnkStruct_02008DEC_sub *st14;
    struct UnkStruct_02008DEC_sub *st10;

    struct UnkStruct_02008DEC_sub *stc = NULL;
    struct UnkStruct_02008DEC_sub *r4 = NULL;
    struct UnkStruct_02008DEC_sub *st8 = NULL;

    GF_ASSERT(param9);
    GF_ASSERT(param10);
    GF_ASSERT(param12);
    GF_ASSERT(param11);
    GF_ASSERT(param0);

    r7 = SpriteResourceCollection_Find(param9, param1);
    GF_ASSERT(r7);

    st14 = SpriteResourceCollection_Find(param10, param2);
    GF_ASSERT(st14);

    st10 = SpriteResourceCollection_Find(param11, param3);
    GF_ASSERT(st10);

    if (param12 != 0 && param4 != -1) {
        stc = SpriteResourceCollection_Find(param12, param4);
        GF_ASSERT(stc);
    }

    if (param13 != 0) {
        if (param5 != -1) {
            r4 = SpriteResourceCollection_Find(param13, param5);
        }

        if (param6 != -1) {
            st8 = SpriteResourceCollection_Find(param14, param6);
        }
    }

    NNSG2dImageProxy *r6;
    if (param7 != 0) {
        r6 = sub_02009C80(r7, st10);
        GF_ASSERT(r6);

        param0->unk04 = sub_02009544(r7);
    } else {
        r6 = sub_02009C5C(r7);
        GF_ASSERT(r6);

        param0->unk04 = 0;
    }

    param0->unk08 = SpriteTransfer_GetPaletteProxy(st14, r6);
    param0->unk00 = r6;
    param0->unk0C = sub_02009574(st10);

    if (stc != 0) {
        param0->unk10 = sub_0200958C(stc);
    } else {
        param0->unk10 = 0;
    }

    if (r4 != 0) {
        param0->unk14 = sub_020095A4(r4);
        param0->unk18 = sub_020095BC(st8);
    } else {
        param0->unk14 = 0;
        param0->unk18 = 0;
    }

    param0->unk1C = param7;
    param0->unk20 = (u8)param8;
}

struct UnkStruct_02008AA4_1 *SpriteResourcesHeaderList_NewFromResdat(struct UnkStruct_02008AA4_2 *param0,
    enum HeapID heapID,
    struct UnkStruct_02008DEC_1 *param2,
    struct UnkStruct_02008DEC_1 *param3,
    struct UnkStruct_02008DEC_1 *param4,
    struct UnkStruct_02008DEC_1 *param5,
    struct UnkStruct_02008DEC_1 *param6,
    struct UnkStruct_02008DEC_1 *param7) {

    s32 r4 = 0;
    while (param0[r4].unk00 != -2) {
        r4++;
    }

    struct UnkStruct_02008AA4_1 *r6 = Heap_Alloc(heapID, sizeof(struct UnkStruct_02008AA4_1));
    r6->unk00 = Heap_Alloc(heapID, r4 * sizeof(struct UnkStruct_0200BB14_sub));
    r6->unk04 = r4;

    for (int r7 = 0; r7 < r6->unk04; r7++) {
        SpriteResourcesHeader_Init(&r6->unk00[r7],
            param0[r7].unk00,
            param0[r7].unk04,
            param0[r7].unk08,
            param0[r7].unk0C,
            param0[r7].unk10,
            param0[r7].unk14,
            param0[r7].unk18,
            param0[r7].unk1C,
            param2,
            param3,
            param4,
            param5,
            param6,
            param7);
    }

    return r6;
}

void SpriteResourcesHeaderList_Free(struct UnkStruct_02008AA4_1 *param0) {
    GF_ASSERT(param0);

    if (param0->unk00 != NULL) {
        Heap_Free(param0->unk00);
    }
    Heap_Free(param0);
}

struct SpriteList *SpriteList_InitRendering(u32 param0, void *param1, u32 param2) {
    sub_0202134C(param1, 0xFFFFF000);

    struct UnkStruct_0201FCB0 st10;
    u32 st0[4];

    st0[0] = 0;
    st0[1] = 0;
    st0[2] = 0xFF000;
    st0[3] = 0xC0000;
    RenderOam_InitSurface(param1 + 0x98, st0, 1, param1);

    st0[0] = 0;
    st0[1] = 0xC0000;
    st0[2] = 0xFF000;
    st0[3] = 0xC0000;

    RenderOam_InitSurface(param1 + 0xe0, st0, 2, param1);

    st10.unk0 = param0;
    st10.unk4 = param1;
    st10.unk8 = param2;

    return SpriteList_New(&st10);
}

void sub_02008D04(void *param0, u32 param1, u32 param2) {
    u32 st0[4];
    st0[0] = param1;
    st0[2] = 0xFF000;
    st0[3] = 0xC0000;
    st0[1] = param2;
    SetRenderSurfaceViewRect(param0 + 0x98, st0);
}

void SetSubScreenViewRect(void *param0, u32 param1, u32 param2) {
    u32 st0[4];
    st0[0] = param1;
    st0[2] = 0xFF000;
    st0[3] = 0xC0000;
    st0[1] = param2;
    SetRenderSurfaceViewRect(param0 + 0xe0, st0);
}

void ReserveVramForWirelessIconChars(u32 param0, u32 param1) {
    switch (param1) {
    case 0x10:
        if (GX_GetBankForOBJ() == 0x40 || GX_GetBankForOBJ() == 0x20) {
            CharTransfer_ReserveVramRange(0x3E00, 0x200, param0);
            return;
        }

        CharTransfer_ReserveVramRange(0x7E00, 0x200, param0);
        return;
    case 0x00100010:
        CharTransfer_ReserveVramRange(0xfe00, 0x200, param0);
        return;
    case 0x00200010:
        if (GX_GetBankForOBJ() == 0x30 || GX_GetBankForOBJ() == 0x50) {
            CharTransfer_ReserveVramRange(0x13E00, 0x200, param0);
            return;
        }
        CharTransfer_ReserveVramRange(0x1FE00, 0x200, param0);
        return;
    }

    GF_AssertFail();
}

void ReserveSlotsForWirelessIconPalette(u32 param0) {
    PlttTransfer_MarkReservedSlots(0xC000, param0);
}
