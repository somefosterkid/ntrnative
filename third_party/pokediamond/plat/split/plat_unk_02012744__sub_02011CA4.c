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

static void sub_02012CD0(FontOAM *param0);
static FontOAM *sub_02012CE0(const UnkStruct_02012744 *param0);
int sub_02012D08(int param0, int param1);
int sub_02012DE4(int param0, int param1, enum HeapID heapID, UnkStruct_02013034 *param3);
static void sub_02012E6C(const Window *param0, const UnkStruct_02013034 *param1, NNSG2dImageProxy *param2, int param3, int param4, enum HeapID heapID);
static int sub_02012EE0(const Window *param0, const UnkStruct_02013034 *param1, NNSG2dImageProxy *param2, int param3, int param4, int param5, int param6, enum HeapID heapID);
static int sub_02013034(const UnkStruct_02013034 *param0, int param1);
static void sub_02013088(const UnkStruct_020127E8 *param0, const UnkStruct_02013034 *param1, const NNSG2dImageProxy *param2, FontOAM *param3);
static Sprite *sub_02013100(const UnkStruct_020127E8 *param0, const UnkStruct_02013034 *param1, const NNSG2dImageProxy *param2);
static void sub_020130DC(FontOAM *param0);
static UnkStruct_02013034 *sub_02013188(enum HeapID heapID);
static void sub_020131A4(UnkStruct_02013034 *param0);
static void sub_020131B8(UnkStruct_02013034 *param0);
static void sub_020131D0(UnkStruct_02013034 *param0, UnkStruct_02013034 *param1);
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

int sub_02012DE4(int param0, int param1, enum HeapID heapID, UnkStruct_02013034 *param3)
{
    UnkStruct_02012DE4 v0;
    UnkStruct_02012D34 v1;
    int v2;
    int v3;

    GF_ASSERT(param0);
    GF_ASSERT(param1);

    v3 = 0;

    v1.unk_00.unk_00 = 0;
    v1.unk_00.unk_04 = 0;
    v1.unk_00.unk_08 = param0;
    v1.unk_00.unk_0C = param1;
    v1.unk_20 = 0;

    v0.unk_04 = 0;
    v0.unk_08 = param0;

    while (v1.unk_00.unk_0C != 0) {
        v2 = sub_02012D08(v1.unk_00.unk_08, v1.unk_00.unk_0C);

        v0.unk_00 = v1.unk_00.unk_00 + Unk_020E52E4[v2][1];
        v0.unk_0C = v1.unk_00.unk_0C - Unk_020E52E4[v2][1];
        v1.unk_00.unk_0C = Unk_020E52E4[v2][1];

        do {
            v3++;
        } while (sub_02012D34(&v1, param3, heapID) == 0);

        v1.unk_00 = v0;
    }

    return v3;
}

void sub_02012E6C(const Window *param0, const UnkStruct_02013034 *param1, NNSG2dImageProxy *param2, int param3, int param4, enum HeapID heapID);

int sub_02012EE0(const Window *param0, const UnkStruct_02013034 *param1, NNSG2dImageProxy *param2, int param3, int param4, int param5, int param6, enum HeapID heapID);

void sub_02012F98(const Window *param0, char *param1, const UnkStruct_02013034 *param2, int param3, int param4);

int sub_02012FF0(const Window *param0, const UnkStruct_02013034 *param1, char *param2, int param3, int param4, int param5, int param6);

int sub_02013034(const UnkStruct_02013034 *param0, int param1);

void sub_02013088(const UnkStruct_020127E8 *param0, const UnkStruct_02013034 *param1, const NNSG2dImageProxy *param2, FontOAM *param3);

void sub_020130DC(FontOAM *param0);

Sprite *sub_02013100(const UnkStruct_020127E8 *param0, const UnkStruct_02013034 *param1, const NNSG2dImageProxy *param2);

UnkStruct_02013034 *sub_02013188(enum HeapID heapID);

void sub_020131A4(UnkStruct_02013034 *param0);

void sub_020131B8(UnkStruct_02013034 *param0);

void sub_020131D0(UnkStruct_02013034 *param0, UnkStruct_02013034 *param1);

void sub_020131E0(FontOAM *param0, const Sprite *param1);
