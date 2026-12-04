#include "global.h"

#include "sprite.h"
#include "sprite_resources_header.h"
#include "constants/heap.h"
#include "bg_window.h"
#include "screen_fade_internal.h"
#include "screen_fade_fx.h"

struct Background;

struct BgConfig;

struct TextOBJ;



struct SimpleSpriteTemplate;

struct SpriteResourcesHeader;

struct UnkStruct_02012744_t;

struct UnkStruct_02012B20_t;

struct UnkStruct_02013034_t;

struct Window;

typedef struct TextOBJ TextOBJ;

typedef struct UnkStruct_02012744_t UnkStruct_02012744;

typedef struct UnkStruct_02012B20_t UnkStruct_02012B20;







typedef struct {
    const UnkStruct_02012744 *unk_00;
    const Window *unk_04;
    SpriteList *unk_08;
    const NNSG2dImagePaletteProxy *unk_0C;
    Sprite *unk_10;
    int unk_14;
    int unk_18;
    int unk_1C;
    int unk_20;
    int unk_24;
    int unk_28;
    enum HeapID heapID;
} UnkStruct_020127E8;

typedef struct {
    Sprite *unk_00;
    int unk_04;
    int unk_08;
} UnkStruct_02012CE0_sub1;

struct TextOBJ {
    UnkStruct_02012CE0_sub1 *unk_00;
    int unk_04;
    const Sprite *unk_08;
    int x;
    int y;
};

struct UnkStruct_02012744_t {
    void *unk_00[12];
    NNSG2dCellDataBank *unk_30[12];
    TextOBJ *unk_60;
    int unk_64;
};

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

struct UnkStruct_02012B20_t {
    UnkStruct_02013034 unk_00;
    int unk_14;
};



UnkStruct_02012B20 *sub_02012B20(const Window *param0, enum HeapID heapID);


BOOL sub_02012D34(UnkStruct_02012D34 *param0, UnkStruct_02013034 *param1, enum HeapID heapID);

int sub_02012DE4(int param0, int param1, enum HeapID heapID, UnkStruct_02013034 *param3);


UnkStruct_02013034 *sub_02013188(enum HeapID heapID);

Sprite *sub_02013EF0(const UnkStruct_020127E8 *param0, const UnkStruct_02013034 *param1, const NNSG2dImageProxy *param2);

Sprite *sub_02013EF0(const UnkStruct_020127E8 *param0, const UnkStruct_02013034 *param1, const NNSG2dImageProxy *param2) {
    SimpleSpriteTemplate v0;
    SpriteResourcesHeader v1;

    v1.imageProxy = param2;
    v1.charData = 0L;
    v1.plttProxy = param0->unk_0C;
    v1.cellData = param0->unk_00->unk_30[param1->unk_08];
    v1.cellAnim = 0L;
    v1.multiCellData = 0L;
    v1.multiCellAnim = 0L;
    v1.flag = 0;
    v1.priority = param0->unk_20;

    v0.spriteList = param0->unk_08;
    v0.header = &v1;
    v0.priority = param0->unk_24;
    v0.whichScreen = (NNS_G2D_VRAM_TYPE)(param0->unk_28);
    v0.heapID = param0->heapID;
    v0.position.x = 0;
    v0.position.y = 0;
    v0.position.z = 0;

    if (param0->unk_10) {
        const VecFx32 *v2;

        v2 = Sprite_GetMatrixPtr(param0->unk_10);
        v0.position = *v2;
    }

    v0.position.x += (param0->unk_18 << 12) + ((param1->unk_00 * 8) << 12);
    v0.position.y += (param0->unk_1C << 12) + ((param1->unk_04 * 8) << 12);

    return Sprite_Create(&v0);
}
