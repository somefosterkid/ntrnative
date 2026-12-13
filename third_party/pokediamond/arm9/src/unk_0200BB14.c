#include "unk_0200BB14.h"

#include "global.h"

#include "game_init.h"
#include "heap.h"
#include "oam.h"
#include "palette.h"
#include "unk_02008AA4.h"
#include "unk_02008DEC.h"

extern void CharTransfer_InitWithVramModes(u32 *param0, u32 param1, u32 param2);
extern void PlttTransfer_Init(u32 param0, enum HeapID heapID);
extern void NNS_G2dInitOamManagerModule();
extern struct NNSG2dCellTransferState *CellTransfer_New(u32 param0, u32 param1);
extern void CharTransfer_ClearBuffers();
extern void sub_0201E0BC();
extern void sub_0201FFC8(struct Sprite *param0);
extern void sub_0201FDEC(struct SpriteList *param0);
extern void CellTransfer_Update();
extern void SpriteList_Delete(struct SpriteList *param0);
extern void CellTransfer_Free(struct NNSG2dCellTransferState *param0);
extern void CharTransfer_Free();
extern void PlttTransfer_Free();
extern struct Sprite *sub_0201FE94(struct UnkStruct_0200BB14_4 *param0);
extern void sub_02020130(struct Sprite *param0, u32 param1);
extern void Sprite_SetExplicitPalette(struct Sprite *param0, u32 param1);
extern u8 Sprite_GetExplicitPalette(struct Sprite *param0);
extern void CharTransfer_ResetTask(u32 param0);
extern void sub_0201E1C8(u32 param0);
extern void sub_020201E4(struct Sprite *param0, u32 param1);
extern u32 Sprite_GetActiveAnim(struct Sprite *param0);
extern void sub_020200BC(struct Sprite *param0, u32 param1);
extern void sub_020200D8(struct Sprite *param0, u32 param1);
extern u32 Sprite_IsAnimated(struct Sprite *param0);
extern void sub_02020208(struct Sprite *param0, u16 param1);
extern void sub_0202022C(struct Sprite *param0);
extern void Sprite_SetDrawFlag(struct Sprite *param0, u32 param1);
extern u8 Sprite_GetDrawFlag(struct Sprite *param0);
extern void Sprite_SetExplicitPaletteOffset(struct Sprite *param0, u32 param1);
extern u8 Sprite_GetExplicitPaletteOffset(struct Sprite *param0);
extern void Sprite_SetExplicitPriority(struct Sprite *param0, u8 param1);
extern u8 Sprite_GetExplicitPriority(struct Sprite *param0);
extern void Sprite_SetPriority(struct Sprite *param0, u32 param1);
extern u16 Sprite_GetPriority(struct Sprite *param0);
extern u32 Sprite_GetVRamType(struct Sprite *param0);
extern void sub_02020044(struct Sprite *param0, u32 *param1);
extern u32 *sub_0202011C(struct Sprite *param0);
extern void Sprite_SetAffineOverwriteMode(struct Sprite *param0, u32 param1);
extern u32 *Sprite_GetAffineScale(struct Sprite *param0);
extern void Sprite_SetAffineScale(struct Sprite *param0, s32 *param1);
extern void Sprite_SetAffineZRotation(struct Sprite *param0, u16 param1);
extern u16 Sprite_GetAffineZRotation(struct Sprite *param0);
extern void Sprite_SetFlipMode(struct Sprite *param0, u32 param1);
extern void Sprite_SetAffineTranslation(struct Sprite *param0, u32 *param1);
extern void Sprite_SetMosaicFlag(struct Sprite *param0, u32 param1);
extern void Sprite_SetExplicitOAMMode(struct Sprite *param0, u32 param1);

struct UnkStruct_0200BB14_1 *SpriteSystem_Alloc(enum HeapID heapID) {
    struct UnkStruct_0200BB14_1 *ptr = Heap_Alloc(heapID, sizeof(struct UnkStruct_0200BB14_1));
    if (ptr == NULL) {
        return NULL;
    }

    ptr->heapID = heapID;
    ptr->unk004 = 0;
    ptr->unk008 = 1;

    return ptr;
}

struct UnkStruct_0200BB14_2 *SpriteManager_New(struct UnkStruct_0200BB14_1 *param0) {
    GF_ASSERT(param0 != NULL);

    struct UnkStruct_0200BB14_2 *ptr = Heap_Alloc(param0->heapID, sizeof(struct UnkStruct_0200BB14_2));
    if (ptr == NULL) {
        return NULL;
    }

    param0->unk004++;

    for (s32 i = 0; i < 6; i++) {
        ptr->unk0c[i] = 0;
    }

    return ptr;
}

void *SpriteSystem_GetRenderer(struct UnkStruct_0200BB14_1 *param0) {
    return param0->unk010;
}

BOOL SpriteSystem_Init(struct UnkStruct_0200BB14_1 *param0, u32 *param1, u32 *param2, u32 param3) {
    GF_ASSERT(param0 != NULL);

    if (param0 == NULL) {
        return FALSE;
    }

    u32 st14[4] = { param2[0], param2[1], param2[2], param0->heapID };

    CharTransfer_InitWithVramModes(st14, param2[3], param2[4]);
    PlttTransfer_Init(param3, param0->heapID);
    NNS_G2dInitOamManagerModule();

    if (param0->unk008 == 1) {
        RenderOam_Init(param1[0],
            param1[1],
            param1[2],
            param1[3],
            param1[4],
            param1[5],
            param1[6],
            param1[7],
            param0->heapID);
    }

    param0->unk00c = CellTransfer_New(0x20, param0->heapID);
    CharTransfer_ClearBuffers();
    sub_0201E0BC();

    return TRUE;
}

BOOL SpriteSystem_InitSprites(
    struct UnkStruct_0200BB14_1 *param0, struct UnkStruct_0200BB14_2 *param1, u32 param2) {
    if (param0 == NULL || param1 == NULL) {
        return FALSE;
    }

    param1->unk00 = SpriteList_InitRendering(param2, param0->unk010, param0->heapID);

    return TRUE;
}

void Sprite_Delete2(struct Sprite *param0) {
    sub_0201FFC8(param0);
}

void SpriteSystem_DrawSprites(struct UnkStruct_0200BB14_2 *param0) {
    GF_ASSERT(param0 != NULL);

    sub_0201FDEC(param0->unk00);
}

void SpriteSystem_TransferOam() {
    ApplyAndResetOamManagerBuffer();
}

void SpriteSystem_UpdateTransfer() {
    CellTransfer_Update();
}

void sub_0200BC40(struct UnkStruct_0200BB14_2 *param0) {
    SpriteList_Delete(param0->unk00);
}

void sub_0200BC4C(struct UnkStruct_0200BB14_2 *param0) {
    if (param0->unk04 != 0) {
        SpriteResourcesHeaderList_Free(param0->unk04);
    }
}

void sub_0200BC5C(struct UnkStruct_0200BB14_2 *param0) {
    for (s32 i = 0; i < param0->unk54; i++) {
        SpriteResourceTable_Clear(SpriteResourceTable_GetArrayElement(param0->unk08, i));
    }

    Heap_Free(param0->unk08);
    SpriteTransfer_ResetCharTransferList(param0->unk24[0]);
    SpriteTransfer_ResetPlttTransferList(param0->unk24[1]);

    for (s32 i = 0; i < param0->unk54; i++) {
        SpriteResourceList_Delete(param0->unk24[i]);
        SpriteResourceCollection_Delete(param0->unk0c[i]);
    }
}

void sub_0200BCB0(struct UnkStruct_0200BB14_1 *param0) {
    CellTransfer_Free(param0->unk00c);
    CharTransfer_Free();
    PlttTransfer_Free();

    if (param0->unk008 == 1) {
        DeinitOamData();
    }
}

void sub_0200BCD0(struct UnkStruct_0200BB14_1 *param0, struct UnkStruct_0200BB14_2 *param1) {
    param0->unk004--;
    Heap_Free(param1);
}

void SpriteSystem_DestroySpriteManager(struct UnkStruct_0200BB14_1 *param0, struct UnkStruct_0200BB14_2 *param1) {
    sub_0200BC40(param1);
    sub_0200BC4C(param1);
    sub_0200BC5C(param1);
    sub_0200BCD0(param0, param1);
}

void SpriteSystem_Free(struct UnkStruct_0200BB14_1 *param0) {
    GF_ASSERT(param0->unk004 == 0);
    sub_0200BCB0(param0);
    Heap_Free(param0);
}

BOOL SpriteSystem_LoadResourceDataFromFilepaths(
    struct UnkStruct_0200BB14_1 *param0, struct UnkStruct_0200BB14_2 *param1, const char **param2) {
    s32 st14 = 6;
    const char **st10 = param2;

    if (param0 == NULL || param1 == NULL) {
        return FALSE;
    }

    if (param2[4] == 0) {
        st14 = 4;
    }

    param1->unk54 = st14;
    u32 r2 = SpriteResourceTable_Size();
    param1->unk08 = Heap_Alloc(param0->heapID, r2 * st14);

    for (s32 i = 0; i < st14; i++) {
        struct UnkStruct_02008DEC_2 *st18 = SpriteResourceTable_GetArrayElement(param1->unk08, i);
        void *st1c = AllocAndReadFile(param0->heapID, st10[i]);

        SpriteResourceTable_LoadFromBinary(st1c, st18, param0->heapID);
        Heap_Free(st1c);
    }

    for (s32 i = 0; i < st14; i++) {
        param1->unk0c[i] = SpriteResourceCollection_New(SpriteResourceTable_GetCount(SpriteResourceTable_GetArrayElement(param1->unk08, i)), i, param0->heapID);
    }

    for (s32 i = 0; i < st14; i++) {
        struct UnkStruct_02008DEC_2 *st20 = SpriteResourceTable_GetArrayElement(param1->unk08, i);
        param1->unk24[i] = SpriteResourceList_New(SpriteResourceTable_GetCount(st20), param0->heapID);
        param1->unk3c[i] = SpriteResourceCollection_Extend(param1->unk0c[i], st20, param1->unk24[i], param0->heapID);
    }

    sub_02009A90(param1->unk24[0]);
    sub_02009D34(param1->unk24[1]);
    struct UnkStruct_02008AA4_2 *r6 = AllocAndReadFile(param0->heapID, st10[6]);
    param1->unk04 = SpriteResourcesHeaderList_NewFromResdat(r6,
        param0->heapID,
        param1->unk0c[0],
        param1->unk0c[1],
        param1->unk0c[2],
        param1->unk0c[3],
        param1->unk0c[4],
        param1->unk0c[5]);
    Heap_Free(r6);

    return TRUE;
}

struct Sprite *SpriteSystem_NewSpriteFromResourceHeader(struct UnkStruct_0200BB14_1 *param0, struct UnkStruct_0200BB14_2 *param1, struct UnkStruct_0200BB14_3 *param2) {
    return sub_0200BE74(param0,
        param1,
        param2->unk00,
        param2->unk04,
        param2->unk06,
        param2->unk04,
        param2->unk0a,
        param2->unk0c,
        param2->unk10,
        param2->unk14,
        param2->unk18,
        param2->unk1c,
        param2->unk20,
        param2->unk24);
}

struct Sprite *sub_0200BE74(struct UnkStruct_0200BB14_1 *param0,
    struct UnkStruct_0200BB14_2 *param1,
    u32 param2,
    s16 param3,
    s16 param4,
    s16 param5,
    u16 param6,
    u32 param7,
    u32 param8,
    u32 param9,
    u32 param10,
    u32 param11,
    u32 param12,
    u32 param13) {
#pragma unused(param10)
#pragma unused(param11)
#pragma unused(param12)
#pragma unused(param13)

    struct UnkStruct_0200BB14_4 st0;
    st0.unk00 = param1->unk00;
    st0.unk04 = &param1->unk04->unk00[param2];

    f32 r0;
    if (param3 > 0) {
        r0 = ((f32)(param3 * 0x1000) + (f32)0.5);
    } else {
        r0 = ((f32)(param3 * 0x1000) - (f32)0.5);
    }
    st0.unk08 = (s32)r0;

    if (param4 > 0) {
        r0 = ((f32)(param4 * 0x1000) + (f32)0.5);
    } else {
        r0 = ((f32)(param4 * 0x1000) - (f32)0.5);
    }
    st0.unk0c = (s32)r0;

    if (param5 > 0) {
        r0 = ((f32)(param5 * 0x1000) + (f32)0.5);
    } else {
        r0 = ((f32)(param5 * 0x1000) - (f32)0.5);
    }
    st0.unk10 = (s32)r0;

    if (param9 == 2) {
        st0.unk0c += 0xC0000;
    }

    st0.unk14 = 0x1000;
    st0.unk18 = 0x1000;
    st0.unk1c = 0x1000;
    st0.unk20 = 0;
    st0.unk24 = param7;
    st0.unk28 = param9;
    st0.unk2c = param0->heapID;

    struct Sprite *r4 = sub_0201FE94(&st0);
    if (r4 != 0) {
        sub_02020130(r4, param6);

        Sprite_SetExplicitPalette(r4, param8);
    }

    return r4;
}

BOOL SpriteSystem_InitManagerWithCapacities(
    struct UnkStruct_0200BB14_1 *param0, struct UnkStruct_0200BB14_2 *param1, s32 *param2) {
    struct UnkStruct_0200BB14_1 *st0 = param0;
    s32 i;
    s32 st4 = 6;

    if (st0 == NULL || param1 == NULL) {
        return FALSE;
    }

    if (param2[4] == 0 || param2[5] == 0) {
        st4 = 4;
    }

    param1->unk54 = st4;

    for (i = 0; i < st4; i++) {
        param1->unk0c[i] = SpriteResourceCollection_New(param2[i], i, st0->heapID);
    }

    for (i = 0; i < st4; i++) {
        if (param2[i] != 0) {
            param1->unk24[i] = SpriteResourceList_New(param2[i], st0->heapID);
            param1->unk3c[i] = 0;

            for (s32 j = 0; j < param1->unk24[i]->unk04; j++) {
                param1->unk24[i]->unk00[j] = NULL;
            }
        }
    }

    return TRUE;
}

BOOL SpriteSystem_LoadCharResObj(enum HeapID *heapID,
    struct UnkStruct_0200BB14_2 *param1,
    NarcId param2,
    s32 param3,
    BOOL param4,
    u32 param5,
    s32 param6) {
    if (SpriteResourceCollection_IsIDUnused(param1->unk0c[0], param6) == 0) {
        return FALSE;
    }

    struct UnkStruct_02008DEC_sub *r5 = sub_02008F34(param1->unk0c[0], param2, param3, param4, param6, param5, *heapID);
    if (r5 != NULL) {
        SpriteTransfer_RequestCharAtEnd(r5);
        sub_0200C474(param1->unk24[0], r5);
        return TRUE;
    }

    GF_ASSERT(0);
    return r5 != NULL ? TRUE : FALSE;
}

s32 SpriteSystem_LoadPlttResObj(enum HeapID *heapID,
    struct UnkStruct_0200BB14_2 *param1,
    NarcId param2,
    s32 param3,
    BOOL param4,
    u32 param5,
    u32 param6,
    s32 param7) {
    if (SpriteResourceCollection_IsIDUnused(param1->unk0c[1], param7) == 0) {
        return -1;
    }

    struct UnkStruct_02008DEC_sub *r5 = sub_02008FEC(param1->unk0c[1], param2, param3, param4, param7, param6, param5, *heapID);
    if (r5 != NULL) {
        GF_ASSERT(SpriteTransfer_RequestPlttFreeSpace(r5) == 1);
        sub_0200C474(param1->unk24[1], r5);
        return (s8)SpriteTransfer_GetPlttOffset(r5, param6);
    }

    GF_ASSERT(FALSE);
    return -1;
}

u8 SpriteSystem_LoadPaletteBuffer(struct PaletteData *param0,
    u32 param1,
    enum HeapID *heapID,
    struct UnkStruct_0200BB14_2 *param3,
    NarcId param4,
    s32 param5,
    BOOL param6,
    u32 param7,
    u32 param8,
    s32 param9) {
    s32 r4 = SpriteSystem_LoadPlttResObj(heapID, param3, param4, param5, param6, param7, param8, param9);
    if (r4 != -1) {
        PaletteData_LoadBufferFromHardware(param0, param1, (u16)(r4 << 4), param7 << 5);
    }

    return (u8)r4;
}

BOOL SpriteSystem_LoadCellResObj(enum HeapID *heapID,
    struct UnkStruct_0200BB14_2 *param1,
    NarcId param2,
    s32 param3,
    BOOL param4,
    s32 param5) {
    return sub_0200C404(heapID, param1, param2, param3, param4, 2, param5);
}

BOOL SpriteSystem_LoadAnimResObj(enum HeapID *heapID,
    struct UnkStruct_0200BB14_2 *param1,
    NarcId param2,
    s32 param3,
    BOOL param4,
    s32 param5) {
    return sub_0200C404(heapID, param1, param2, param3, param4, 3, param5);
}

struct UnkStruct_0200BB14_5 *SpriteSystem_NewSprite(
    struct UnkStruct_0200BB14_1 *param0, struct UnkStruct_0200BB14_2 *param1, u32 *param2) {
    struct UnkStruct_0200BB14_4 st44;
    s32 st2c[6];

    struct UnkStruct_0200BB14_5 *ptr = Heap_Alloc(param0->heapID, sizeof(struct UnkStruct_0200BB14_5));
    if (ptr == NULL) {
        return NULL;
    }

    ptr->unk08 = Heap_Alloc(param0->heapID, sizeof(struct UnkStruct_02008AA4_1));
    if (ptr->unk08 == 0) {
        return NULL;
    }

    ptr->unk08->unk00 = Heap_Alloc(param0->heapID, sizeof(struct UnkStruct_0200BB14_sub));
    ptr->unk04 = ptr->unk08->unk00;
    if (ptr->unk08->unk00 == NULL) {
        if (ptr->unk08 != NULL) {
            Heap_Free(ptr->unk08);
        }

        return NULL;
    }

    for (s32 i = 0; i < 6; i++) {
        st2c[i] = (s32)param2[5 + i];
    }

    if (param1->unk0c[4] == 0 || param1->unk0c[5] == 0) {
        st2c[4] = -1;
        st2c[5] = -1;
    } else {
        if (st2c[4] != -1 && SpriteResourceCollection_IsIDUnused(param1->unk0c[4], st2c[4]) == 0) {
            st2c[4] = -1;
        }

        if (st2c[5] != -1 && SpriteResourceCollection_IsIDUnused(param1->unk0c[5], st2c[5]) == 0) {
            st2c[5] = -1;
        }
    }

    SpriteResourcesHeader_Init(ptr->unk04,
        st2c[0],
        st2c[1],
        st2c[2],
        st2c[3],
        st2c[4],
        st2c[5],
        param2[12],
        param2[11],
        param1->unk0c[0],
        param1->unk0c[1],
        param1->unk0c[2],
        param1->unk0c[3],
        param1->unk0c[4],
        param1->unk0c[5]);

    st44.unk00 = param1->unk00;
    st44.unk04 = ptr->unk04;
    f32 r0;
    if (((s16 *)param2)[0] > 0) {
        r0 = ((f32)(((s16 *)param2)[0] << 0xc) + (f32)0.5);
    } else {
        r0 = ((f32)(((s16 *)param2)[0] << 0xc) - (f32)0.5);
    }
    st44.unk08 = (s32)r0;

    if (((s16 *)param2)[1] > 0) {
        r0 = ((f32)(((s16 *)param2)[1] << 0xc) + (f32)0.5);
    } else {
        r0 = ((f32)(((s16 *)param2)[1] << 0xc) - (f32)0.5);
    }
    st44.unk0c = (s32)r0;

    if (((s16 *)param2)[2] > 0) {
        r0 = ((f32)(((s16 *)param2)[2] << 0xc) + (f32)0.5);
    } else {
        r0 = ((f32)(((s16 *)param2)[2] << 0xc) - (f32)0.5);
    }
    st44.unk10 = (s32)r0;

    if (param2[4] == 2) {
        st44.unk0c += 0xC0000;
    }

    st44.unk14 = 0x1000;
    st44.unk18 = 0x1000;
    st44.unk1c = 0x1000;
    st44.unk20 = 0;
    st44.unk24 = param2[2];
    st44.unk28 = param2[4];
    st44.unk2c = param0->heapID;

    ptr->unk00 = sub_0201FE94(&st44);
    ptr->unk0c = param2[12];

    if (ptr->unk00 != 0) {
        u8 r6 = Sprite_GetExplicitPalette(ptr->unk00);

        sub_02020130(ptr->unk00, ((u16 *)param2)[3]);
        Sprite_SetExplicitPalette(ptr->unk00, r6 + param2[3]);
    } else {
        GF_ASSERT(0);
    }

    return ptr;
}

NNSG2dImagePaletteProxy *SpriteManager_FindPlttResourceProxy(struct UnkStruct_0200BB14_2 *param0, s32 param1) {
    return SpriteTransfer_GetPaletteProxy(SpriteResourceCollection_Find(param0->unk0c[1], param1), 0);
}

s32 sub_0200C344(struct UnkStruct_0200BB14_2 *param0, s32 param1, u32 param2) {
    return SpriteTransfer_GetPlttOffset(SpriteResourceCollection_Find(param0->unk0c[1], param1), param2);
}

BOOL SpriteManager_UnloadCharObjById(struct UnkStruct_0200BB14_2 *param0, u32 param1) {
    return sub_0200C4F4(param0->unk0c[0], param0->unk24[0], param1);
}

BOOL SpriteManager_UnloadPlttObjById(struct UnkStruct_0200BB14_2 *param0, u32 param1) {
    return sub_0200C548(param0->unk0c[1], param0->unk24[1], param1);
}

BOOL SpriteManager_UnloadCellObjById(struct UnkStruct_0200BB14_2 *param0, u32 param1) {
    return sub_0200C4A8(param0->unk0c[2], param0->unk24[2], param1);
}

BOOL SpriteManager_UnloadAnimObjById(struct UnkStruct_0200BB14_2 *param0, u32 param1) {
    return sub_0200C4A8(param0->unk0c[3], param0->unk24[3], param1);
}

void SpriteSystem_FreeResourcesAndManager(struct UnkStruct_0200BB14_1 *param0, struct UnkStruct_0200BB14_2 *param1) {
    sub_0200BC40(param1);
    SpriteTransfer_ResetCharTransferList(param1->unk24[0]);
    SpriteTransfer_ResetPlttTransferList(param1->unk24[1]);

    for (s32 i = 0; i < param1->unk54; i++) {
        SpriteResourceList_Delete(param1->unk24[i]);
        SpriteResourceCollection_Delete(param1->unk0c[i]);
    }

    sub_0200BCD0(param0, param1);
}

void Sprite_DeleteAndFreeResources(struct UnkStruct_0200BB14_5 *param0) {
    if (param0->unk0c != 0) {
        SpriteTransfer_DeleteCharTransfer(param0->unk04->unk00);
    }

    sub_0201FFC8(param0->unk00);
    SpriteResourcesHeaderList_Free(param0->unk08);
    Heap_Free(param0);
}

BOOL sub_0200C404(enum HeapID *heapID,
    struct UnkStruct_0200BB14_2 *param1,
    NarcId param2,
    s32 param3,
    BOOL param4,
    u32 param5,
    s32 param6) {
    if (SpriteResourceCollection_IsIDUnused(param1->unk0c[param5], param6) == 0) {
        return FALSE;
    }

    struct UnkStruct_02008DEC_sub *r5 = sub_020090AC(param1->unk0c[param5], param2, param3, param4, param6, param5, *heapID);
    if (r5 != NULL) {
        BOOL r4 = sub_0200C474(param1->unk24[param5], r5);
        GF_ASSERT(r4 == TRUE);
        return r4;
    }
    GF_ASSERT(0);
    return r5 != NULL ? TRUE : FALSE;
}

BOOL sub_0200C474(struct UnkStruct_02008DEC_5 *param0, struct UnkStruct_02008DEC_sub *param1) {
    for (s32 i = 0; i < param0->unk04; i++) {
        if (param0->unk00[i] == NULL) {
            param0->unk00[i] = param1;
            param0->unk08++;
            return TRUE;
        }
    }

    return FALSE;
}

BOOL sub_0200C4A8(struct UnkStruct_02008DEC_1 *param0, struct UnkStruct_02008DEC_5 *param1, u32 param2) {
    for (s32 i = 0; i < param1->unk04; i++) {
        if (param1->unk00[i] != 0) {
            s32 r0 = SpriteResource_GetID(param1->unk00[i]);
            if (r0 == param2) {

                SpriteResourceCollection_Remove(param0, param1->unk00[i]);
                param1->unk00[i] = NULL;
                param1->unk08--;

                return TRUE;
            }
        }
    }

    return FALSE;
}

BOOL sub_0200C4F4(struct UnkStruct_02008DEC_1 *param0, struct UnkStruct_02008DEC_5 *param1, u32 param2) {
    for (s32 i = 0; i < param1->unk04; i++) {
        if (param1->unk00[i] != NULL) {
            s32 r0 = SpriteResource_GetID(param1->unk00[i]);
            if (r0 == param2) {
                CharTransfer_ResetTask(param2);

                SpriteResourceCollection_Remove(param0, param1->unk00[i]);
                param1->unk00[i] = NULL;
                param1->unk08--;

                return TRUE;
            }
        }
    }

    return FALSE;
}

BOOL sub_0200C548(struct UnkStruct_02008DEC_1 *param0, struct UnkStruct_02008DEC_5 *param1, u32 param2) {
    for (s32 i = 0; i < param1->unk04; i++) {
        if (param1->unk00[i] != 0) {
            s32 r0 = SpriteResource_GetID(param1->unk00[i]);
            if (r0 == param2) {
                sub_0201E1C8(param2);

                SpriteResourceCollection_Remove(param0, param1->unk00[i]);
                param1->unk00[i] = NULL;
                param1->unk08--;

                return TRUE;
            }
        }
    }

    return FALSE;
}

void Sprite_TickFrame(struct Sprite *param0) {
    sub_020201E4(param0, 0x1000);
}

void ManagedSprite_TickFrame(struct UnkStruct_0200BB14_5 *param0) {
    Sprite_TickFrame(param0->unk00);
}

void ManagedSprite_TickNFrames(struct UnkStruct_0200BB14_5 *param0, u32 param1) {
    sub_020201E4(param0->unk00, param1);
}

void ManagedSprite_SetAnim(struct UnkStruct_0200BB14_5 *param0, u32 param1) {
    sub_02020130(param0->unk00, param1);
}

u32 ManagedSprite_GetActiveAnim(struct UnkStruct_0200BB14_5 *param0) {
    return Sprite_GetActiveAnim(param0->unk00);
}

void sub_0200C5D8(struct Sprite *param0, u32 param1) {
    sub_020200BC(param0, param1);
}

void ManagedSprite_SetAnimateFlag(struct UnkStruct_0200BB14_5 *param0, u32 param1) {
    sub_0200C5D8(param0->unk00, param1);
}

void sub_0200C5EC(struct Sprite *param0, u32 param1) {
    sub_020200D8(param0, param1);
}

void ManagedSprite_SetAnimationSpeed(struct UnkStruct_0200BB14_5 *param0, u32 param1) {
    sub_0200C5EC(param0->unk00, param1);
}

u32 sub_0200C600(struct Sprite *param0) {
    return Sprite_IsAnimated(param0);
}

u32 ManagedSprite_IsAnimated(struct UnkStruct_0200BB14_5 *param0) {
    return sub_0200C600(param0->unk00);
}

void sub_0200C614(struct Sprite *param0, u16 param1) {
    sub_02020208(param0, param1);
}

void ManagedSprite_SetAnimationFrame(struct UnkStruct_0200BB14_5 *param0, u16 param1) {
    sub_0200C614(param0->unk00, param1);
}

void sub_0200C628(struct Sprite *param0) {
    sub_0202022C(param0);
}

void ManagedSprite_GetAnimationFrame(struct UnkStruct_0200BB14_5 *param0) {
    sub_0200C628(param0->unk00);
}

void Sprite_SetDrawFlag2(struct Sprite *param0, u32 param1) {
    Sprite_SetDrawFlag(param0, param1);
}

void ManagedSprite_SetDrawFlag(struct UnkStruct_0200BB14_5 *param0, u32 param1) {
    Sprite_SetDrawFlag2(param0->unk00, param1);
}

u8 sub_0200C650(struct Sprite *param0) {
    return Sprite_GetDrawFlag(param0);
}

u8 ManagedSprite_GetDrawFlag(struct UnkStruct_0200BB14_5 *param0) {
    return sub_0200C650(param0->unk00);
}

void Sprite_SetExplicitPalette2(struct Sprite *param0, u32 param1) {
    Sprite_SetExplicitPalette(param0, param1);
}

void ManagedSprite_SetExplicitPalette(struct UnkStruct_0200BB14_5 *param0, u32 param1) {
    Sprite_SetExplicitPalette2(param0->unk00, param1);
}

void sub_0200C678(struct Sprite *param0, u32 param1) {
    Sprite_SetExplicitPaletteOffset(param0, param1);
}

void ManagedSprite_SetExplicitPaletteOffset(struct UnkStruct_0200BB14_5 *param0, u32 param1) {
    sub_0200C678(param0->unk00, param1);
}

u8 ManagedSprite_GetExplicitPaletteOffset(struct UnkStruct_0200BB14_5 *param0) {
    return Sprite_GetExplicitPaletteOffset(param0->unk00);
}

void sub_0200C698(struct Sprite *param0, u32 param1) {
    Sprite_SetExplicitPriority(param0, (u8)param1);
}

u8 sub_0200C6A4(struct UnkStruct_0200BB14_5 *param0) {
    return Sprite_GetExplicitPriority(param0->unk00);
}

void ManagedSprite_SetExplicitPriority(struct UnkStruct_0200BB14_5 *param0, u32 param1) {
    sub_0200C698(param0->unk00, param1);
}

void sub_0200C6BC(struct Sprite *param0, u32 param1) {
    Sprite_SetPriority(param0, param1);
}

void sub_0200C6C4(struct UnkStruct_0200BB14_5 *param0, u32 param1) {
    sub_0200C6BC(param0->unk00, param1);
}

u16 sub_0200C6D0(struct Sprite *param0) {
    return Sprite_GetPriority(param0);
}

u16 ManagedSprite_GetPriority(struct UnkStruct_0200BB14_5 *param0) {
    return sub_0200C6D0(param0->unk00);
}

void Sprite_SetPositionXY(struct Sprite *param0, u32 param1, u32 param2) {
    u32 st0[3];
    st0[0] = param1 << 12;
    st0[1] = param2 << 12;
    if (Sprite_GetVRamType(param0) == 2) {
        st0[1] += 0xc0000;
    }
    st0[2] = 0;

    sub_02020044(param0, st0);
}

void ManagedSprite_SetPositionXY(struct UnkStruct_0200BB14_5 *param0, u32 param1, u32 param2) {
    Sprite_SetPositionXY(param0->unk00, param1, param2);
}

void sub_0200C720(struct Sprite *param0, u32 param1, u32 param2, u32 param3) {
    u32 st0[3];

    st0[0] = param1 << 12;
    st0[1] = param2 << 12;
    if (Sprite_GetVRamType(param0) == 2) {
        st0[1] += param3;
    }
    st0[2] = 0;

    sub_02020044(param0, st0);
}

void ManagedSprite_SetPositionXYWithSubscreenOffset(struct UnkStruct_0200BB14_5 *param0, u32 param1, u32 param2, u32 param3) {
    sub_0200C720(param0->unk00, param1, param2, param3);
}

void Sprite_GetPositionXY(struct Sprite *param0, u16 *param1, u16 *param2) {
    s32 *r4 = sub_0202011C(param0);

    param1[0] = (u16)(r4[0] / 0x1000);

    if (Sprite_GetVRamType(param0) == 2) {
        s32 r1 = r4[1] - 0xc0000;

        param2[0] = (u16)(r1 / 0x1000);

        return;
    }

    param2[0] = (u16)(r4[1] / 0x1000);
}

void ManagedSprite_GetPositionXY(struct UnkStruct_0200BB14_5 *param0, u16 *param1, u16 *param2) {
    Sprite_GetPositionXY(param0->unk00, param1, param2);
}

void sub_0200C7AC(struct Sprite *param0, u16 *param1, u16 *param2, s32 param3) {
    s32 *r4 = sub_0202011C(param0);

    param1[0] = (u16)(r4[0] / 0x1000);

    if (Sprite_GetVRamType(param0) == 2) {
        s32 r1 = r4[1] - param3;

        param2[0] = (u16)(r1 / 0x1000);

        return;
    }

    param2[0] = (u16)(r4[1] / 0x1000);
}

void Sprite_GetPositionXYWithSubscreenOffset2(struct UnkStruct_0200BB14_5 *param0, u16 *param1, u16 *param2, s32 param3) {
    sub_0200C7AC(param0->unk00, param1, param2, param3);
}

void Sprite_OffsetPositionXY(struct Sprite *param0, u32 param1, u32 param2) {
    u32 st0[3];

    u32 *r0 = sub_0202011C(param0);

    st0[0] = r0[0] + ((u32)param1 << 0xc);
    st0[1] = r0[1] + ((u32)param2 << 0xc);
    st0[2] = r0[2];

    sub_02020044(param0, st0);
}

void ManagedSprite_OffsetPositionXY(struct UnkStruct_0200BB14_5 *param0, u32 param1, u32 param2) {
    Sprite_OffsetPositionXY(param0->unk00, param1, param2);
}

void sub_0200C838(struct Sprite *param0, u32 param1) {
    Sprite_SetAffineOverwriteMode(param0, param1);
}

void ManagedSprite_SetAffineOverwriteMode(struct UnkStruct_0200BB14_5 *param0, u32 param1) {
    sub_0200C838(param0->unk00, param1);
}

void sub_0200C84C(struct Sprite *param0, f32 param1, f32 param2) {
    s32 *r4 = Sprite_GetAffineScale(param0);

    r4[0] = (s32)(param1 * 0x1000);
    r4[1] = (s32)(param2 * 0x1000);

    Sprite_SetAffineScale(param0, r4);
}

void ManagedSprite_SetAffineScale(struct UnkStruct_0200BB14_5 *param0, f32 param1, f32 param2) {
    sub_0200C84C(param0->unk00, param1, param2);
}

void sub_0200C890(struct Sprite *param0, u16 param1) {
    Sprite_SetAffineZRotation(param0, param1);
}

void ManagedSprite_SetAffineZRotation(struct UnkStruct_0200BB14_5 *param0, u16 param1) {
    sub_0200C890(param0->unk00, param1);
}

void sub_0200C8A4(struct Sprite *param0, u32 param1) {
    u16 r0 = Sprite_GetAffineZRotation(param0);
    r0 += param1;
    Sprite_SetAffineZRotation(param0, r0);
}

void ManagedSprite_OffsetAffineZRotation(struct UnkStruct_0200BB14_5 *param0, u32 param1) {
    sub_0200C8A4(param0->unk00, param1);
}

void sub_0200C8C8(struct Sprite *param0, u32 param1) {
    Sprite_SetFlipMode(param0, param1);
}

void ManagedSprite_SetFlipMode(struct UnkStruct_0200BB14_5 *param0, u32 param1) {
    sub_0200C8C8(param0->unk00, param1);
}

void ManagedSprite_SetAffineTranslation(struct UnkStruct_0200BB14_5 *param0, u32 param1, u32 param2) {
    u32 st0[3];
    st0[0] = param1 << 12;
    st0[1] = param2 << 12;
    st0[2] = 0;

    Sprite_SetAffineTranslation(param0->unk00, st0);
}

void ManagedSprite_SetMosaicFlag(struct UnkStruct_0200BB14_5 *param0, u32 param1) {
    Sprite_SetMosaicFlag(param0->unk00, param1);
}

void sub_0200C904(struct Sprite *param0, u32 param1) {
    Sprite_SetExplicitOAMMode(param0, param1);
}

void ManagedSprite_SetExplicitOamMode(struct UnkStruct_0200BB14_5 *param0, u32 param1) {
    sub_0200C904(param0->unk00, param1);
}

BOOL sub_0200C918(enum HeapID *heapID,
    struct UnkStruct_0200BB14_2 *param1,
    NarcId param2,
    s32 param3,
    BOOL param4,
    u32 param5,
    s32 param6) {
    if (SpriteResourceCollection_IsIDUnused(param1->unk0c[0], param6) == 0) {
        return FALSE;
    }

    struct UnkStruct_02008DEC_sub *r5 = sub_02008F34(param1->unk0c[0], param2, param3, param4, param6, param5, *heapID);
    if (r5 != NULL) {
        sub_02009AC4(r5);
        sub_0200C474(param1->unk24[0], r5);

        return TRUE;
    }

    GF_ASSERT(FALSE);
    return r5 != NULL ? TRUE : FALSE;
}

BOOL SpriteSystem_LoadCharResObjAtEndWithHardwareMappingType(enum HeapID *heapID,
    struct UnkStruct_0200BB14_2 *param1,
    NarcId param2,
    s32 param3,
    BOOL param4,
    u32 param5,
    s32 param6) {
    if (SpriteResourceCollection_IsIDUnused(param1->unk0c[0], param6) == 0) {
        return FALSE;
    }

    struct UnkStruct_02008DEC_sub *r5 = sub_02008F34(param1->unk0c[0], param2, param3, param4, param6, param5, *heapID);
    if (r5 != NULL) {
        SpriteTransfer_RequestCharAtEndWithHardwareMappingType(r5);
        sub_0200C474(param1->unk24[0], r5);

        return TRUE;
    }

    GF_ASSERT(FALSE);
    return r5 != NULL ? TRUE : FALSE;
}

void SpriteSystem_ReplaceCharResObj(
    enum HeapID *heapID, struct UnkStruct_0200BB14_2 *param1, NarcId param2, s32 param3, BOOL param4, s32 param5) {
    struct UnkStruct_02008DEC_sub *r6 = SpriteResourceCollection_Find(param1->unk0c[0], param5);
    sub_020090FC(param1->unk0c[0], r6, param2, param3, param4, *heapID);

    sub_02009BE8(r6);
}

void SpriteSystem_ReplacePlttResObj(
    enum HeapID *heapID, struct UnkStruct_0200BB14_2 *param1, NarcId param2, s32 param3, BOOL param4, s32 param5) {
    struct UnkStruct_02008DEC_sub *r6 = SpriteResourceCollection_Find(param1->unk0c[1], param5);
    SpriteResourceCollection_ModifyPalette(param1->unk0c[1], r6, param2, param3, param4, *heapID);

    SpriteTransfer_ReplacePlttData(r6);
}

struct SpriteList *SpriteManager_GetSpriteList(struct UnkStruct_0200BB14_2 *param0) {
    return param0->unk00;
}
