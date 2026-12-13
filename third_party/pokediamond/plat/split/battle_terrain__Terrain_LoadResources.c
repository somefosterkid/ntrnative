#include "battle/terrain.h"

#include "generated/battle_terrains.h"

#include "struct_decls/battle_system.h"

#include "battle/battle_system.h"

#include "narc.h"
#include "palette.h"
#include "sprite_system.h"

#include "res/graphics/battle/sprites.naix"

extern const SpriteTemplate sTerrainSpriteTemplates[2];


void Terrain_LoadResources(Terrain *terrain);

void Terrain_CreateSprite(Terrain *terrain);

void Terrain_DeleteSprite(Terrain *terrain);

void Terrain_UnloadResources(Terrain *terrain);

void Terrain_SetVisibility(Terrain *terrain, BOOL draw);

void Terrain_Init(Terrain *terrain, BattleSystem *battleSys, u16 side, int terrainType);

void Terrain_Destroy(Terrain *terrain);

// D/P: 11 terrains, resources loaded by NARC ID (no open NARC handle).
ALIGN_4 static const u16 sTerrainSpriteSource_PlayerSide[] = {
    0x5F, 0x69, 0x57, 0x6F, 0x63, 0x6D, 0x65, 0x5D, 0x61, 0x67, 0x6B
};

ALIGN_4 static const u16 sTerrainSpriteSource_EnemySide[] = {
    0x60, 0x6A, 0x5A, 0x70, 0x64, 0x6E, 0x66, 0x5E, 0x62, 0x68, 0x6C
};

ALIGN_4 static const u16 sTerrainPaletteSource[][3] = {
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
};

void Terrain_LoadResources(Terrain *terrain)
{
    SpriteSystem *spriteSys;
    SpriteManager *spriteMan;
    int charNarcIdx, charResID, cellNarcIdx, cellResID, animNarcIdx, animResID;
    int bgTimeOffset;

    spriteSys = BattleSystem_GetSpriteSystem(terrain->battleSys);
    spriteMan = BattleSystem_GetSpriteManager(terrain->battleSys);
    bgTimeOffset = BattleSystem_GetBackgroundTimeOffset(terrain->battleSys);

    if (terrain->side == 0) {
        charNarcIdx = sTerrainSpriteSource_PlayerSide[terrain->terrainType];
        charResID = 20013;
        cellNarcIdx = 0x58;
        cellResID = 20005;
        animNarcIdx = 0x59;
        animResID = 20005;
    } else {
        charNarcIdx = sTerrainSpriteSource_EnemySide[terrain->terrainType];
        charResID = 20014;
        cellNarcIdx = 0x5B;
        cellResID = 20006;
        animNarcIdx = 0x5C;
        animResID = 20006;
    }

    SpriteSystem_LoadCharResObj(spriteSys, spriteMan, NARC_INDEX_BATTLE__GRAPHIC__PL_BATT_OBJ, charNarcIdx, TRUE, NNS_G2D_VRAM_TYPE_2DMAIN, charResID);
    SpriteSystem_LoadPaletteBuffer(BattleSystem_GetPaletteData(terrain->battleSys), PLTTBUF_MAIN_OBJ, spriteSys, spriteMan, NARC_INDEX_BATTLE__GRAPHIC__PL_BATT_OBJ, sTerrainPaletteSource[terrain->terrainType][bgTimeOffset], FALSE, 1, NNS_G2D_VRAM_TYPE_2DMAIN, 20009);
    PaletteData_LoadBufferFromFileStart(BattleSystem_GetPaletteData(terrain->battleSys), NARC_INDEX_BATTLE__GRAPHIC__PL_BATT_OBJ, sTerrainPaletteSource[terrain->terrainType][bgTimeOffset], HEAP_ID_BATTLE, PLTTBUF_MAIN_BG, 0x20, 0x70);
    SpriteSystem_LoadCellResObj(spriteSys, spriteMan, NARC_INDEX_BATTLE__GRAPHIC__PL_BATT_OBJ, cellNarcIdx, TRUE, cellResID);
    SpriteSystem_LoadAnimResObj(spriteSys, spriteMan, NARC_INDEX_BATTLE__GRAPHIC__PL_BATT_OBJ, animNarcIdx, TRUE, animResID);
}
