#include <nitro.h>
#include <string.h>

#include "notwin/ov63_game_opening_dp.h"

#include "gx_layers.h"
#include "math_util.h"
#include "render_oam.h"
#include "sprite.h"
#include "sprite_resource.h"
#include "sprite_transfer.h"
#include "sprite_util.h"

typedef struct {
    u8 unk_00;
    u8 unk_01;
    Sprite *unk_04;
    SysTask *unk_08;
} UnkStruct_ov77_021D6ADC;

struct UnkStruct_ov77_021D6734_t {
    int unk_00;
    UnkStruct_ov77_021D6ADC *unk_04;
};

extern const u8 ov63_021DBE28[4];
extern const int ov63_021DBF64[];
extern const u16 ov63_021DBFA0[16];

UnkStruct_ov77_021D6ADC *ov63_021DB2C8(UnkStruct_ov77_021D6ADC *param0, const int param1);
void ov63_021DB424(SysTask *param0, void *param1);
void ov63_021DAD18(UnkStruct_ov63_021DA6E8 *param0, int param1, int param2);
void ov63_021DB398(UnkStruct_ov77_021D6734 *param0, const u8 param1);

void ov63_021DA640(void);
void ov63_021DA6E8(UnkStruct_ov63_021DA6E8 *param0);
void ov63_021DAC24(UnkStruct_ov63_021DA6E8 *param0, int param1, BOOL param2);
void ov63_021DAC38(UnkStruct_ov63_021DA6E8 *param0, int param1, fx32 param2, fx32 param3);
BOOL ov63_021DACC0(UnkStruct_ov63_021DA6E8 *param0);

void ov63_021DA6E8(UnkStruct_ov63_021DA6E8 *param0)
{
    int i;

    GX_SetOBJVRamModeChar(GX_OBJVRAMMODE_CHAR_1D_32K);
    ov63_021DA640();
    NNS_G2dInitOamManagerModule();
    RenderOam_Init(0, 128, 0, 32, 0, 128, 0, 32, HEAP_ID_76);

    param0->unk_00.spriteList = SpriteList_InitRendering(25, &param0->unk_00.g2dRenderer, HEAP_ID_76);
    SetSubScreenViewRect(&param0->unk_00.g2dRenderer, 0, FX32_CONST(256));

    for (i = 0; i < 4; i++) {
        param0->unk_00.resourceCollections[i] = SpriteResourceCollection_New(ov63_021DBE28[i], i, HEAP_ID_76);
    }

    param0->unk_00.resources[0][0] = SpriteResourceCollection_AddTiles(param0->unk_00.resourceCollections[0], 128, 38, FALSE, 0, NNS_G2D_VRAM_TYPE_2DMAIN, HEAP_ID_76);
    param0->unk_00.resources[1][0] = SpriteResourceCollection_AddTiles(param0->unk_00.resourceCollections[0], 128, 39, FALSE, 1, NNS_G2D_VRAM_TYPE_2DMAIN, HEAP_ID_76);
    param0->unk_00.resources[2][0] = SpriteResourceCollection_AddTiles(param0->unk_00.resourceCollections[0], 128, 40, FALSE, 2, NNS_G2D_VRAM_TYPE_2DMAIN, HEAP_ID_76);
    param0->unk_00.resources[3][0] = SpriteResourceCollection_AddTiles(param0->unk_00.resourceCollections[0], 128, 41, FALSE, 3, NNS_G2D_VRAM_TYPE_2DMAIN, HEAP_ID_76);
    param0->unk_00.resources[4][0] = SpriteResourceCollection_AddTiles(param0->unk_00.resourceCollections[0], 128, 42, FALSE, 4, NNS_G2D_VRAM_TYPE_2DSUB, HEAP_ID_76);

    param0->unk_00.resources[0][1] = SpriteResourceCollection_AddPalette(param0->unk_00.resourceCollections[1], 128, 33, FALSE, 0, NNS_G2D_VRAM_TYPE_2DMAIN, 1, HEAP_ID_76);
    param0->unk_00.resources[1][1] = SpriteResourceCollection_AddPalette(param0->unk_00.resourceCollections[1], 128, 34, FALSE, 1, NNS_G2D_VRAM_TYPE_2DMAIN, 1, HEAP_ID_76);
    param0->unk_00.resources[2][1] = SpriteResourceCollection_AddPalette(param0->unk_00.resourceCollections[1], 128, 35, FALSE, 2, NNS_G2D_VRAM_TYPE_2DMAIN, 1, HEAP_ID_76);
    param0->unk_00.resources[3][1] = SpriteResourceCollection_AddPalette(param0->unk_00.resourceCollections[1], 128, 36, FALSE, 3, NNS_G2D_VRAM_TYPE_2DMAIN, 1, HEAP_ID_76);
    param0->unk_00.resources[4][1] = SpriteResourceCollection_AddPalette(param0->unk_00.resourceCollections[1], 128, 37, FALSE, 4, NNS_G2D_VRAM_TYPE_2DSUB, 1, HEAP_ID_76);

    param0->unk_00.resources[0][2] = SpriteResourceCollection_Add(param0->unk_00.resourceCollections[2], 128, 43, FALSE, 0, SPRITE_RESOURCE_CELL, HEAP_ID_76);
    param0->unk_00.resources[1][2] = SpriteResourceCollection_Add(param0->unk_00.resourceCollections[2], 128, 44, FALSE, 1, SPRITE_RESOURCE_CELL, HEAP_ID_76);
    param0->unk_00.resources[2][2] = SpriteResourceCollection_Add(param0->unk_00.resourceCollections[2], 128, 45, FALSE, 2, SPRITE_RESOURCE_CELL, HEAP_ID_76);
    param0->unk_00.resources[3][2] = SpriteResourceCollection_Add(param0->unk_00.resourceCollections[2], 128, 46, FALSE, 3, SPRITE_RESOURCE_CELL, HEAP_ID_76);
    param0->unk_00.resources[4][2] = SpriteResourceCollection_Add(param0->unk_00.resourceCollections[2], 128, 47, FALSE, 4, SPRITE_RESOURCE_CELL, HEAP_ID_76);

    param0->unk_00.resources[0][3] = SpriteResourceCollection_Add(param0->unk_00.resourceCollections[3], 128, 48, FALSE, 0, SPRITE_RESOURCE_ANIM, HEAP_ID_76);
    param0->unk_00.resources[1][3] = SpriteResourceCollection_Add(param0->unk_00.resourceCollections[3], 128, 49, FALSE, 1, SPRITE_RESOURCE_ANIM, HEAP_ID_76);
    param0->unk_00.resources[2][3] = SpriteResourceCollection_Add(param0->unk_00.resourceCollections[3], 128, 50, FALSE, 2, SPRITE_RESOURCE_ANIM, HEAP_ID_76);
    param0->unk_00.resources[3][3] = SpriteResourceCollection_Add(param0->unk_00.resourceCollections[3], 128, 51, FALSE, 3, SPRITE_RESOURCE_ANIM, HEAP_ID_76);
    param0->unk_00.resources[4][3] = SpriteResourceCollection_Add(param0->unk_00.resourceCollections[3], 128, 52, FALSE, 4, SPRITE_RESOURCE_ANIM, HEAP_ID_76);

    for (i = 0; i < 5; i++) {
        SpriteTransfer_RequestChar(param0->unk_00.resources[i][0]);
        SpriteTransfer_RequestPlttWholeRange(param0->unk_00.resources[i][1]);
    }

    GXLayers_EngineAToggleLayers(GX_PLANEMASK_OBJ, 1);
}

void ov63_021DAC24(UnkStruct_ov63_021DA6E8 *param0, int param1, BOOL param2);

void ov63_021DAC38(UnkStruct_ov63_021DA6E8 *param0, int param1, fx32 param2, fx32 param3);

BOOL ov63_021DACC0(UnkStruct_ov63_021DA6E8 *param0);

void ov63_021DAD18(UnkStruct_ov63_021DA6E8 *param0, int param1, int param2);

void ov63_021DB398(UnkStruct_ov77_021D6734 *param0, const u8 param1);
