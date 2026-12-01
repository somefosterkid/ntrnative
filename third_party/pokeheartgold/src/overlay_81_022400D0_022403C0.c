#include "global.h"

#include "bg_window.h"
#include "gf_gfx_planes.h"
#include "heap.h"
#include "overlay_81.h"
#include "palette.h"
#include "overlay_81_battle_factory_app.h"

s32 ov81_02240210(void);

s32 ov81_02240230(BgConfig *);

s32 ov81_02240698(void *, s32);

s32 ov81_02240770(void);

s32 ov81_022407A8(void *, s32);

void ov81_022403C0(void *arg0);

void ov81_022403C0(void *arg0) {
    ov81_02240210();
    ov81_02240230(((BattleFactoryApp *)arg0)->bgConfig);
    ((BattleFactoryApp *)arg0)->plttData = PaletteData_Init(HEAP_ID_100);
    PaletteData_AllocBuffers(((BattleFactoryApp *)arg0)->plttData, PLTTBUF_MAIN_OBJ, 0x200U, HEAP_ID_100);
    PaletteData_AllocBuffers(((BattleFactoryApp *)arg0)->plttData, PLTTBUF_MAIN_BG, 0x200U, HEAP_ID_100);
    ov81_02240770();
    ov81_02240728(arg0, GF_BG_LYR_SUB_2);
    ov81_02240698(arg0, 3);
    ov81_022406E0(arg0, GF_BG_LYR_MAIN_2);
    if (((u32)(*((u8 *)((u8 *)&((BattleFactoryApp *)arg0)->numPokeballs + 0x1)) << 0x1B) >> 0x1F) != 0) {
        BgSetPosTextAndCommit(((BattleFactoryApp *)arg0)->bgConfig, 6U, BG_POS_OP_SET_ROT, *((s32 *)&((BattleFactoryApp *)arg0)->conveyorXOffset));
    }
    GfGfx_EngineATogglePlanes(2U, 1U);
    GfGfx_EngineATogglePlanes(4U, 0U);
    GfGfx_EngineATogglePlanes(8U, 1U);
    ov81_022407A8(arg0, 7);
}

void ov81_0224276C(BattleFactoryAppSpriteManager *spriteMan);

void ov81_02240448(void *arg0);

void ov81_02240448(void *arg0) {
    ov81_0224276C(&((BattleFactoryApp *)arg0)->spriteMan);
}

void ov81_02240458(BgConfig *bgConfig) {
    GfGfx_EngineATogglePlanes(0x1FU, 0U);
    GfGfx_EngineBTogglePlanes(0x1FU, 0U);
    FreeBgTilemapBuffer(bgConfig, 3U);
    FreeBgTilemapBuffer(bgConfig, 2U);
    FreeBgTilemapBuffer(bgConfig, 1U);
    FreeBgTilemapBuffer(bgConfig, 4U);
    FreeBgTilemapBuffer(bgConfig, 5U);
    FreeBgTilemapBuffer(bgConfig, 6U);
    FreeBgTilemapBuffer(bgConfig, 7U);
    Heap_Free(bgConfig);
}

void ov81_022404AC(BattleFactoryApp *app, s32 *arg1, s32 arg2) {
    app->subState = 0;
    *arg1 = arg2;
}

#if defined(SDK_PORT) || defined(NONMATCHING)
#include "constants/heap.h"
#include "filesystem.h"
#include "pokemon_icon_idx.h"
#include "sprite_transfer.h"
#include "unk_02009D48.h"
#include "unk_0200A090.h"
#include "unk_0200B150.h"

void ov81_02242B90(void);
extern const u8 ov81_02243594[4];

void NNS_G2dInitOamManagerModule(void);

void ov81_0224276C(BattleFactoryAppSpriteManager *spriteMan) {
    int i;

    ov81_02242B90();
    NNS_G2dInitOamManagerModule();
    OamManager_Create(0, 0x80, 0, 0x20, 0, 0x80, 0, 0x20, HEAP_ID_100);
    spriteMan->spriteList = G2dRenderer_Init(0x20, &spriteMan->g2dRenderer, HEAP_ID_100);
    G2dRenderer_SetSubSurfaceCoords(&spriteMan->g2dRenderer, 0, FX32_CONST(512));
    for (i = 0; i < 4; i++) {
        spriteMan->resourceCollection[i] = Create2DGfxResObjMan(ov81_02243594[i], (GfGfxResType)i, HEAP_ID_100);
    }
    spriteMan->resources[1][0] = AddCharResObjFromNarc(spriteMan->resourceCollection[0], NARC_a_1_8_4, 0x28, TRUE, 1, 1, HEAP_ID_100);
    spriteMan->resources[1][1] = AddPlttResObjFromNarc(spriteMan->resourceCollection[1], NARC_a_1_8_4, 0x3E, FALSE, 1, 1, 4, HEAP_ID_100);
    spriteMan->resources[1][2] = AddCellOrAnimResObjFromNarc(spriteMan->resourceCollection[2], NARC_a_1_8_4, 0x29, TRUE, 1, GF_GFX_RES_TYPE_CELL, HEAP_ID_100);
    spriteMan->resources[1][3] = AddCellOrAnimResObjFromNarc(spriteMan->resourceCollection[3], NARC_a_1_8_4, 0x2A, TRUE, 1, GF_GFX_RES_TYPE_ANIM, HEAP_ID_100);
    spriteMan->resources[2][0] = AddCharResObjFromNarc(spriteMan->resourceCollection[0], NARC_a_1_8_4, 0x2B, TRUE, 2, 1, HEAP_ID_100);
    spriteMan->resources[2][1] = AddPlttResObjFromNarc(spriteMan->resourceCollection[1], NARC_a_1_8_4, 0x3F, FALSE, 2, 1, 1, HEAP_ID_100);
    spriteMan->resources[2][2] = AddCellOrAnimResObjFromNarc(spriteMan->resourceCollection[2], NARC_a_1_8_4, 0x2C, TRUE, 2, GF_GFX_RES_TYPE_CELL, HEAP_ID_100);
    spriteMan->resources[2][3] = AddCellOrAnimResObjFromNarc(spriteMan->resourceCollection[3], NARC_a_1_8_4, 0x2D, TRUE, 2, GF_GFX_RES_TYPE_ANIM, HEAP_ID_100);
    spriteMan->resources[0][0] = AddCharResObjFromNarc(spriteMan->resourceCollection[0], NARC_a_1_8_4, 0, TRUE, 0, 2, HEAP_ID_100);
    spriteMan->resources[0][1] = AddPlttResObjFromNarc(spriteMan->resourceCollection[1], NARC_a_1_8_4, 0x34, FALSE, 0, 2, 8, HEAP_ID_100);
    spriteMan->resources[0][2] = AddCellOrAnimResObjFromNarc(spriteMan->resourceCollection[2], NARC_a_1_8_4, 2, TRUE, 0, GF_GFX_RES_TYPE_CELL, HEAP_ID_100);
    spriteMan->resources[0][3] = AddCellOrAnimResObjFromNarc(spriteMan->resourceCollection[3], NARC_a_1_8_4, 1, TRUE, 0, GF_GFX_RES_TYPE_ANIM, HEAP_ID_100);
    spriteMan->resources[3][0] = AddCharResObjFromNarc(spriteMan->resourceCollection[0], NARC_a_1_8_4, 0x2B, TRUE, 3, 2, HEAP_ID_100);
    spriteMan->resources[3][1] = AddPlttResObjFromNarc(spriteMan->resourceCollection[1], NARC_a_1_8_4, 0x3F, FALSE, 3, 2, 1, HEAP_ID_100);
    spriteMan->resources[3][2] = AddCellOrAnimResObjFromNarc(spriteMan->resourceCollection[2], NARC_a_1_8_4, 0x2C, TRUE, 3, GF_GFX_RES_TYPE_CELL, HEAP_ID_100);
    spriteMan->resources[3][3] = AddCellOrAnimResObjFromNarc(spriteMan->resourceCollection[3], NARC_a_1_8_4, 0x2D, TRUE, 3, GF_GFX_RES_TYPE_ANIM, HEAP_ID_100);
    for (i = 0; i < 2; i++) {
        spriteMan->resources[4 + i][0] = AddCharResObjFromNarc(spriteMan->resourceCollection[0], NARC_a_1_8_4, 0x2E, TRUE, i + 4, 2, HEAP_ID_100);
        spriteMan->resources[4 + i][1] = AddPlttResObjFromNarc(spriteMan->resourceCollection[1], NARC_poketool_icongra_poke_icon, sub_02074490(), FALSE, i + 4, 2, 3, HEAP_ID_100);
        spriteMan->resources[4 + i][2] = AddCellOrAnimResObjFromNarc(spriteMan->resourceCollection[2], NARC_a_1_8_4, 0x2F, TRUE, i + 4, GF_GFX_RES_TYPE_CELL, HEAP_ID_100);
        spriteMan->resources[4 + i][3] = AddCellOrAnimResObjFromNarc(spriteMan->resourceCollection[3], NARC_a_1_8_4, 0x30, TRUE, i + 4, GF_GFX_RES_TYPE_ANIM, HEAP_ID_100);
    }
    for (i = 0; i < 6; i++) {
        SpriteTransfer_CreateCharTransferTask(spriteMan->resources[i][0]);
        SpriteTransfer_CreateExtPlttTransferTask(spriteMan->resources[i][1]);
    }
    GfGfx_EngineBTogglePlanes(0x10, 1);
    GfGfx_EngineATogglePlanes(0x10, 1);
}
#endif
