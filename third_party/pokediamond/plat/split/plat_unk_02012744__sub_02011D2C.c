#include "unk_02012744.h"

#include <nitro.h>
#include <string.h>

#include "struct_defs/struct_020127E8.h"

#include "bg_window.h"
#include "char_transfer.h"
#include "graphics.h"
#include "heap.h"
#include "sprite.h"

typedef struct {
    Sprite *unk_00;
    int unk_04;
    int unk_08;
} UnkStruct_02012CE0_sub1;

typedef struct FontOAM {
    UnkStruct_02012CE0_sub1 *unk_00;
    int unk_04;
    const Sprite *unk_08;
    int x;
    int y;
} FontOAM;

typedef struct UnkStruct_02012744_t {
    void *unk_00[12];
    NNSG2dCellDataBank *unk_30[12];
    FontOAM *unk_60;
    int unk_64;
} UnkStruct_02012744;

typedef struct {
    int unk_00;
    int unk_04;
    int unk_08;
    int unk_0C;
} UnkStruct_02012DE4;

typedef struct {
    UnkStruct_02012DE4 unk_00;
    UnkStruct_02012DE4 unk_10;
    u8 unk_20;
} UnkStruct_02012D34;

typedef struct UnkStruct_02013034_t {
    int unk_00;
    int unk_04;
    int unk_08;
    struct UnkStruct_02013034_t *unk_0C;
    struct UnkStruct_02013034_t *unk_10;
} UnkStruct_02013034;

typedef struct UnkStruct_02012B20_t {
    UnkStruct_02013034 unk_00;
    int unk_14;
} UnkStruct_02012B20;

void sub_02012CD0(FontOAM *param0);
FontOAM *sub_02012CE0(const UnkStruct_02012744 *param0);
int sub_02012D08(int param0, int param1);
int sub_02012DE4(int param0, int param1, enum HeapID heapID, UnkStruct_02013034 *param3);
void sub_02012E6C(const Window *param0, const UnkStruct_02013034 *param1, NNSG2dImageProxy *param2, int param3, int param4, enum HeapID heapID);
int sub_02012EE0(const Window *param0, const UnkStruct_02013034 *param1, NNSG2dImageProxy *param2, int param3, int param4, int param5, int param6, enum HeapID heapID);
int sub_02013034(const UnkStruct_02013034 *param0, int param1);
void sub_02013088(const UnkStruct_020127E8 *param0, const UnkStruct_02013034 *param1, const NNSG2dImageProxy *param2, FontOAM *param3);
Sprite *sub_02013100(const UnkStruct_020127E8 *param0, const UnkStruct_02013034 *param1, const NNSG2dImageProxy *param2);
void sub_020130DC(FontOAM *param0);
UnkStruct_02013034 *sub_02013188(enum HeapID heapID);
void sub_020131A4(UnkStruct_02013034 *param0);
void sub_020131B8(UnkStruct_02013034 *param0);
void sub_020131D0(UnkStruct_02013034 *param0, UnkStruct_02013034 *param1);
static void sub_02012F98(const Window *param0, char *param1, const UnkStruct_02013034 *param2, int param3, int param4);
static int sub_02012FF0(const Window *param0, const UnkStruct_02013034 *param1, char *param2, int param3, int param4, int param5, int param6);

extern const u8 Unk_020E52E4[12][2];

UnkStruct_02012744 *sub_02012744(int param0, enum HeapID heapID);

void sub_020127BC(UnkStruct_02012744 *param0);

FontOAM *sub_020127E8(const UnkStruct_020127E8 *param0);

void sub_02012870(FontOAM *param0);

int sub_02012898(const Window *param0, int param1, enum HeapID heapID);

void FontOAM_SetXY(FontOAM *fontOAM, int x, int y);

void sub_02012938(FontOAM *param0);

void FontOAM_GetXY(const FontOAM *fontOAM, int *x, int *y);

void sub_020129D0(FontOAM *param0, BOOL draw);

void sub_02012A00(FontOAM *param0, u8 param1);

void sub_02012A30(FontOAM *param0, u32 param1);

void sub_02012A60(FontOAM *param0, u32 param1);

void sub_02012A90(FontOAM *param0, u32 param1);

void sub_02012AC0(FontOAM *param0, u32 param1);

void sub_02012AF0(FontOAM *param0, GXOamMode param1);

UnkStruct_02012B20 *sub_02012B20(const Window *param0, enum HeapID heapID);

void sub_02012B48(UnkStruct_02012B20 *param0);

int sub_02012B58(const UnkStruct_02012B20 *param0, int param1);

FontOAM *sub_02012B60(const UnkStruct_020127E8 *param0, const UnkStruct_02012B20 *param1);

void sub_02012BD8(FontOAM *param0);

void sub_02012BE0(FontOAM *param0, const UnkStruct_02012B20 *param1, const Window *param2, enum HeapID heapID);

void sub_02012C60(
    const Window *window,
    int width,
    int height,
    int x,
    int y,
    char *output);

void sub_02012CD0(FontOAM *param0);

FontOAM *sub_02012CE0(const UnkStruct_02012744 *param0);

int sub_02012D08(int param0, int param1);

BOOL sub_02012D34(UnkStruct_02012D34 *param0, UnkStruct_02013034 *param1, enum HeapID heapID);

int sub_02012DE4(int param0, int param1, enum HeapID heapID, UnkStruct_02013034 *param3);

void sub_02012E6C(const Window *param0, const UnkStruct_02013034 *param1, NNSG2dImageProxy *param2, int param3, int param4, enum HeapID heapID)
{
    UnkStruct_02013034 *v0;
    int v1;
    int v2;
    GXOBJVRamModeChar v3;

    if (param4 == NNS_G2D_VRAM_TYPE_2DMAIN) {
        v3 = GX_GetOBJVRamModeChar();
    } else {
        v3 = GXS_GetOBJVRamModeChar();
    }

    v2 = CharTransfer_GetBlockSize(v3);
    v1 = 0;
    v0 = param1->unk_0C;

    while (v0 != param1) {
        NNS_G2dInitImageProxy(param2 + v1);
        param3 = sub_02012EE0(param0, v0, param2 + v1, v2, v3, param3, param4, heapID);
        v0 = v0->unk_0C;
        v1++;
    }
}

int sub_02012EE0(const Window *param0, const UnkStruct_02013034 *param1, NNSG2dImageProxy *param2, int param3, int param4, int param5, int param6, enum HeapID heapID)
{
    char *v0;
    int v1;
    int v2 = Unk_020E52E4[param1->unk_08][0];
    int v3 = Unk_020E52E4[param1->unk_08][1];
    v1 = v2;
    v1 *= v3;

    if (v1 < param3) {
        v1 = param3;
    }

    v1 *= 32;
    v0 = Heap_AllocAtEnd(heapID, v1);

    sub_02012C60(param0, v2, v3, param1->unk_00, param1->unk_04, v0);
    DC_FlushRange(v0, v1);

    if (param6 == NNS_G2D_VRAM_TYPE_2DMAIN) {
        GX_LoadOBJ(v0, param5, v1);
        param2->vramLocation.baseAddrOfVram[NNS_G2D_VRAM_TYPE_2DMAIN] = param5;
        param2->attr.mappingType = GX_GetOBJVRamModeChar();
    } else {
        GXS_LoadOBJ(v0, param5, v1);
        param2->vramLocation.baseAddrOfVram[NNS_G2D_VRAM_TYPE_2DSUB] = param5;
        param2->attr.mappingType = GXS_GetOBJVRamModeChar();
    }

    param2->attr.sizeS = NNS_G2D_1D_MAPPING_CHAR_SIZE;
    param2->attr.sizeT = NNS_G2D_1D_MAPPING_CHAR_SIZE;
    param2->attr.fmt = GX_TEXFMT_PLTT16;
    param2->attr.bExtendedPlt = 0;
    param2->attr.plttUse = GX_TEXPLTTCOLOR0_TRNS;
    param2->attr.mappingType = param4;

    Heap_Free(v0);

    return param5 + v1;
}

void sub_02012F98(const Window *param0, char *param1, const UnkStruct_02013034 *param2, int param3, int param4);

int sub_02012FF0(const Window *param0, const UnkStruct_02013034 *param1, char *param2, int param3, int param4, int param5, int param6);

int sub_02013034(const UnkStruct_02013034 *param0, int param1)
{
    UnkStruct_02013034 *v0;
    int v1;
    GXOBJVRamModeChar v2;
    int v3;
    int v4;
    int v5, v6;

    if (param1 == NNS_G2D_VRAM_TYPE_2DMAIN) {
        v2 = GX_GetOBJVRamModeChar();
    } else {
        v2 = GXS_GetOBJVRamModeChar();
    }

    v1 = CharTransfer_GetBlockSize(v2);
    v3 = 0;
    v0 = param0->unk_0C;

    while (v0 != param0) {
        v5 = Unk_020E52E4[v0->unk_08][0];
        v6 = Unk_020E52E4[v0->unk_08][1];
        v4 = v5 * v6;

        if (v4 < v1) {
            v4 = v1;
        }

        v3 += v4 * 32;
        v0 = v0->unk_0C;
    }

    return v3;
}

void sub_02013088(const UnkStruct_020127E8 *param0, const UnkStruct_02013034 *param1, const NNSG2dImageProxy *param2, FontOAM *param3)
{
    UnkStruct_02013034 *v0;
    int v1 = 0;
    v0 = param1->unk_0C;

    while (v0 != param1) {
        param3->unk_00[v1].unk_00 = sub_02013100(param0, v0, param2 + v1);
        GF_ASSERT(param3->unk_00[v1].unk_00);

        param3->unk_00[v1].unk_04 = v0->unk_00 * 8;
        param3->unk_00[v1].unk_08 = v0->unk_04 * 8;

        v0 = v0->unk_0C;
        v1++;
    }
}

void sub_020130DC(FontOAM *param0)
{
    int v0;

    for (v0 = 0; v0 < param0->unk_04; v0++) {
        Sprite_Delete(param0->unk_00[v0].unk_00);
    }
}

Sprite *sub_02013100(const UnkStruct_020127E8 *param0, const UnkStruct_02013034 *param1, const NNSG2dImageProxy *param2)
{
    SpriteListTemplate v0;
    SpriteResourcesHeader v1;

    v1.imageProxy = param2;
    v1.charData = NULL;
    v1.paletteProxy = param0->unk_0C;
    v1.cellBank = param0->unk_00->unk_30[param1->unk_08];
    v1.cellAnimBank = NULL;
    v1.multiCellBank = NULL;
    v1.multiCellAnimBank = NULL;
    v1.isVRamTransfer = 0;
    v1.priority = param0->unk_20;

    v0.list = param0->unk_08;
    v0.resourceData = &v1;
    v0.priority = param0->unk_24;
    v0.vramType = param0->unk_28;
    v0.heapID = param0->heapID;
    v0.position.x = 0;
    v0.position.y = 0;
    v0.position.z = 0;

    if (param0->unk_10) {
        const VecFx32 *v2;

        v2 = Sprite_GetPosition(param0->unk_10);
        v0.position = *v2;
    }

    v0.position.x += (param0->unk_18 << FX32_SHIFT) + ((param1->unk_00 * 8) << FX32_SHIFT);
    v0.position.y += (param0->unk_1C << FX32_SHIFT) + ((param1->unk_04 * 8) << FX32_SHIFT);

    return SpriteList_Add(&v0);
}

UnkStruct_02013034 *sub_02013188(enum HeapID heapID)
{
    UnkStruct_02013034 *v0 = Heap_AllocAtEnd(heapID, sizeof(UnkStruct_02013034));
    GF_ASSERT(v0);

    v0->unk_0C = NULL;
    v0->unk_10 = NULL;

    return v0;
}

void sub_020131A4(UnkStruct_02013034 *param0)
{
    GF_ASSERT(param0);
    Heap_Free(param0);
}

void sub_020131B8(UnkStruct_02013034 *param0)
{
    UnkStruct_02013034 *v0;
    UnkStruct_02013034 *v1;

    v0 = param0->unk_0C;

    while (v0 != param0) {
        v1 = v0->unk_0C;
        sub_020131A4(v0);
        v0 = v1;
    }
}

void sub_020131D0(UnkStruct_02013034 *param0, UnkStruct_02013034 *param1)
{
    param0->unk_0C = param1->unk_0C;
    param0->unk_10 = param1;
    param1->unk_0C->unk_10 = param0;
    param1->unk_0C = param0;
}

void sub_020131E0(FontOAM *param0, const Sprite *param1);
