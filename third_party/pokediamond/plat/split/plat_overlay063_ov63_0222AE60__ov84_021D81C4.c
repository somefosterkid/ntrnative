#include "overlay063/ov63_0222AE60.h"

#include <nitro.h>
#include <string.h>

#include "overlay064/struct_ov64_022302EC.h"

#include "heap.h"
#include "narc.h"
#include "palette.h"
#include "sprite.h"
#include "sprite_resource.h"
#include "sprite_transfer.h"
#include "sprite_util.h"

typedef struct {
    int unk_00;
    SpriteResource *unk_04[2];
    u32 unk_0C;
    int unk_10;
    SpriteResourcesHeader unk_14;
} UnkStruct_ov63_0222BB38_sub1;

typedef struct {
    SpriteResource *unk_00[4];
} UnkStruct_ov63_0222AE60_sub1;

typedef struct UnkStruct_ov63_0222BB38_t {
    const UnkStruct_ov63_0222BB38_sub1 *unk_00;
    Sprite *unk_04;
    Sprite *unk_08;
    int unk_0C;
    int unk_10;
    s16 unk_14;
    u8 padding_16[2];
} UnkStruct_ov63_0222BB38;

typedef struct {
    SpriteResource *unk_00[4];
    SpriteResourcesHeader unk_10;
} UnkStruct_ov63_0222B96C;

typedef struct UnkStruct_ov63_0222AE60_t {
    SpriteList *unk_00;
    PaletteData *unk_04;
    UnkStruct_ov63_0222BB38 *unk_08;
    u32 unk_0C;
    UnkStruct_ov63_0222BB38_sub1 unk_10[151];
    UnkStruct_ov63_0222AE60_sub1 unk_2118[3];
    UnkStruct_ov63_0222AE60_sub1 unk_2148[16];
    UnkStruct_ov63_0222B96C unk_2248;
    u32 unk_227C;
    SpriteResourceCollection *unk_2280[4];
    SpriteResource *unk_2290;
    NARC *unk_2294[2];
} UnkStruct_ov63_0222AE60;

typedef struct {
    u16 unk_00;
    u16 unk_02;
} UnkStruct_ov63_0222D9A0;

static void ov63_0222BC80(UnkStruct_ov63_0222AE60 *param0, SpriteResource *param1, u32 param2);
static void ov63_0222B374(UnkStruct_ov63_0222AE60 *param0, int param1, u32 heapID);
static void ov63_0222B404(UnkStruct_ov63_0222AE60 *param0, int param1);
static u32 ov63_0222B450(u32 param0);
static BOOL ov63_0222B47C(u32 param0, int param1);
static u32 ov63_0222B49C(int param0, u32 param1, BOOL param2);
static void ov63_0222B4CC(UnkStruct_ov63_0222AE60 *param0, u32 param1, u32 param2, int param3, u32 heapID, int param5);
static void ov63_0222B510(UnkStruct_ov63_0222AE60 *param0, u32 param1, u32 param2, int param3, u32 heapID);
static void ov63_0222B664(UnkStruct_ov63_0222AE60 *param0, u32 param1, u32 param2, int param3, u32 heapID);
static void ov63_0222B738(UnkStruct_ov63_0222AE60 *param0, u32 param1);
static void ov63_0222B76C(UnkStruct_ov63_0222AE60 *param0, u32 param1);
static void ov63_0222B7AC(UnkStruct_ov63_0222AE60 *param0, u32 param1);
static BOOL ov63_0222B7D4(const UnkStruct_ov63_0222AE60 *param0, u32 param1);
static void ov63_0222B7E8(UnkStruct_ov63_0222AE60 *param0, u32 param1, u32 heapID);
static void ov63_0222B914(UnkStruct_ov63_0222AE60 *param0);
static BOOL ov63_0222B96C(const UnkStruct_ov63_0222B96C *param0);
static void ov63_0222B97C(UnkStruct_ov63_0222AE60 *param0, u32 param1, u32 heapID);
static void ov63_0222B9EC(UnkStruct_ov63_0222AE60 *param0);
static void ov63_0222BA20(UnkStruct_ov63_0222AE60 *param0, u32 heapID);
static void ov63_0222BAB0(UnkStruct_ov63_0222AE60 *param0);
static UnkStruct_ov63_0222BB38 *ov63_0222BB00(UnkStruct_ov63_0222AE60 *param0);
BOOL ov63_0222BC70(const UnkStruct_ov63_0222BB38 *param0);
static void ov63_0222BB38(UnkStruct_ov63_0222BB38 *param0);
static void ov63_0222BB50(UnkStruct_ov63_0222BB38 *param0, int param1);
static void ov63_0222BB5C(UnkStruct_ov63_0222BB38 *param0, int param1);
static void ov63_0222BB6C(UnkStruct_ov63_0222BB38 *param0, int param1);
static void ov63_0222BB7C(UnkStruct_ov63_0222BB38 *param0, int param1);
static void ov63_0222BB90(UnkStruct_ov63_0222BB38 *param0, int param1);
static void ov63_0222BBA0(UnkStruct_ov63_0222BB38 *param0, int param1);
static void ov63_0222BBB0(UnkStruct_ov63_0222BB38 *param0, int param1);
static void ov63_0222BBC0(UnkStruct_ov63_0222BB38 *param0, int param1);
static void ov63_0222BBD0(UnkStruct_ov63_0222BB38 *param0, int param1);
static void ov63_0222BBE0(UnkStruct_ov63_0222BB38 *param0);
static void ov63_0222BBF0(UnkStruct_ov63_0222BB38 *param0);
static void ov63_0222BC00(UnkStruct_ov63_0222BB38 *param0);
static void ov63_0222BC20(UnkStruct_ov63_0222BB38 *param0);
static void ov63_0222BC30(UnkStruct_ov63_0222BB38 *param0);
static void ov63_0222BC40(UnkStruct_ov63_0222BB38 *param0);
static void ov63_0222BC50(UnkStruct_ov63_0222BB38 *param0);
void ov63_0222BC60(UnkStruct_ov63_0222BB38 *param0);

extern const u8 Unk_ov63_0222D900[4];

extern const u8 Unk_ov63_0222D910[16];

extern const UnkStruct_ov63_0222D9A0 Unk_ov63_0222D9A0[151];

extern const u8 Unk_ov63_0222D904[10];

UnkStruct_ov63_0222AE60 *ov63_0222AE60(SpriteList *param0, PaletteData *param1, u32 param2, u32 heapID);

void ov63_0222AF14(UnkStruct_ov63_0222AE60 *param0);

void ov63_0222AF94(UnkStruct_ov63_0222AE60 *param0, u32 param1, u32 param2, int param3, u32 heapID);

void ov63_0222AFD0(UnkStruct_ov63_0222AE60 *param0, u32 param1);

BOOL ov63_0222AFE4(const UnkStruct_ov63_0222AE60 *param0, u32 param1);

void ov63_0222AFF8(UnkStruct_ov63_0222AE60 *param0);

void ov63_0222B02C(UnkStruct_ov63_0222AE60 *param0, u32 param1, int param2, u32 heapID);

void ov63_0222B078(UnkStruct_ov63_0222AE60 *param0);

void ov63_0222B0A0(UnkStruct_ov63_0222AE60 *param0, u32 param1, u32 param2, u32 heapID);

void ov63_0222B0B8(UnkStruct_ov63_0222AE60 *param0);

UnkStruct_ov63_0222BB38 *ov63_0222B0C0(UnkStruct_ov63_0222AE60 *param0, const UnkStruct_ov64_022302EC *param1, u32 param2, u32 heapID);

void ov63_0222B210(UnkStruct_ov63_0222BB38 *param0);

const Sprite *ov63_0222B234(const UnkStruct_ov63_0222BB38 *param0);

void ov63_0222B238(UnkStruct_ov63_0222BB38 *param0, s16 param1, s16 param2);

void ov63_0222B278(UnkStruct_ov63_0222BB38 *param0, u16 param1);

u16 ov63_0222B284(const UnkStruct_ov63_0222BB38 *param0);

void ov63_0222B294(UnkStruct_ov63_0222BB38 *param0, BOOL param1);

BOOL ov63_0222B2B0(const UnkStruct_ov63_0222BB38 *param0);

int ov63_0222B2BC(const UnkStruct_ov63_0222BB38 *param0);

int ov63_0222B2C4(const UnkStruct_ov63_0222BB38 *param0);

void ov63_0222B2C8(UnkStruct_ov63_0222BB38 *param0, u16 param1);

u16 ov63_0222B2D4(const UnkStruct_ov63_0222BB38 *param0);

void ov63_0222B2E0(UnkStruct_ov63_0222BB38 *param0, s16 param1, s16 param2);

void ov63_0222B308(UnkStruct_ov63_0222BB38 *param0, int param1, int param2);

void ov63_0222B33C(UnkStruct_ov63_0222BB38 *param0);

void ov63_0222B374(UnkStruct_ov63_0222AE60 *param0, int param1, u32 heapID);

void ov63_0222B404(UnkStruct_ov63_0222AE60 *param0, int param1);

u32 ov63_0222B450(u32 param0);

BOOL ov63_0222B47C(u32 param0, int param1);

u32 ov63_0222B49C(int param0, u32 param1, BOOL param2);

void ov63_0222B4CC(UnkStruct_ov63_0222AE60 *param0, u32 param1, u32 param2, int param3, u32 heapID, int param5);

void ov63_0222B510(UnkStruct_ov63_0222AE60 *param0, u32 param1, u32 param2, int param3, u32 heapID);

void ov63_0222B664(UnkStruct_ov63_0222AE60 *param0, u32 param1, u32 param2, int param3, u32 heapID);

void ov63_0222B738(UnkStruct_ov63_0222AE60 *param0, u32 param1);

void ov63_0222B76C(UnkStruct_ov63_0222AE60 *param0, u32 param1);

void ov63_0222B7AC(UnkStruct_ov63_0222AE60 *param0, u32 param1);

BOOL ov63_0222B7D4(const UnkStruct_ov63_0222AE60 *param0, u32 param1);

void ov63_0222B7E8(UnkStruct_ov63_0222AE60 *param0, u32 param1, u32 heapID);

void ov63_0222B914(UnkStruct_ov63_0222AE60 *param0);

BOOL ov63_0222B96C(const UnkStruct_ov63_0222B96C *param0);

void ov63_0222B97C(UnkStruct_ov63_0222AE60 *param0, u32 param1, u32 heapID);

void ov63_0222B9EC(UnkStruct_ov63_0222AE60 *param0);

void ov63_0222BA20(UnkStruct_ov63_0222AE60 *param0, u32 heapID);

void ov63_0222BAB0(UnkStruct_ov63_0222AE60 *param0);

UnkStruct_ov63_0222BB38 *ov63_0222BB00(UnkStruct_ov63_0222AE60 *param0);

void ov63_0222BB38(UnkStruct_ov63_0222BB38 *param0);

void ov63_0222BB50(UnkStruct_ov63_0222BB38 *param0, int param1);

void ov63_0222BB5C(UnkStruct_ov63_0222BB38 *param0, int param1);

void ov63_0222BB6C(UnkStruct_ov63_0222BB38 *param0, int param1);

void ov63_0222BB7C(UnkStruct_ov63_0222BB38 *param0, int param1);

void ov63_0222BB90(UnkStruct_ov63_0222BB38 *param0, int param1);

void ov63_0222BBA0(UnkStruct_ov63_0222BB38 *param0, int param1);

void ov63_0222BBB0(UnkStruct_ov63_0222BB38 *param0, int param1);

void ov63_0222BBC0(UnkStruct_ov63_0222BB38 *param0, int param1);

void ov63_0222BBD0(UnkStruct_ov63_0222BB38 *param0, int param1);

void ov63_0222BBE0(UnkStruct_ov63_0222BB38 *param0);

void ov63_0222BBF0(UnkStruct_ov63_0222BB38 *param0);

void ov63_0222BC00(UnkStruct_ov63_0222BB38 *param0);

void ov63_0222BC20(UnkStruct_ov63_0222BB38 *param0);

void ov63_0222BC30(UnkStruct_ov63_0222BB38 *param0);

void ov63_0222BC40(UnkStruct_ov63_0222BB38 *param0);

void ov63_0222BC50(UnkStruct_ov63_0222BB38 *param0);

void ov63_0222BC60(UnkStruct_ov63_0222BB38 *param0);

BOOL ov63_0222BC70(const UnkStruct_ov63_0222BB38 *param0)
{
    if (param0->unk_04 == NULL) {
        return 1;
    }

    return 0;
}

void ov63_0222BC80(UnkStruct_ov63_0222AE60 *param0, SpriteResource *param1, u32 param2);
