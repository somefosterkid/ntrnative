#include "battle/terrain.h"

#include "generated/battle_terrains.h"

#include "struct_decls/battle_system.h"

#include "battle/battle_system.h"

#include "narc.h"
#include "palette.h"
#include "sprite_system.h"

#include "res/graphics/battle/sprites.naix"

const SpriteTemplate sTerrainSpriteTemplates[] = {
    {
        .x = 336,
        .y = 136,
        .z = 0,
        .animIdx = 0,
        .priority = 1000,
        .plttIdx = 0,
        .vramType = NNS_G2D_VRAM_TYPE_2DMAIN,
        .resources = {
            0x4E2D,
            0x4E29,
            0x4E25,
            0x4E25,
            0xFFFFFFFF,
            0xFFFFFFFF,
        },
        .bgPriority = 3,
        .vramTransfer = FALSE,
    },
    {
        .x = -80,
        .y = 88,
        .z = 0,
        .animIdx = 0,
        .priority = 1000,
        .plttIdx = 0,
        .vramType = NNS_G2D_VRAM_TYPE_2DMAIN,
        .resources = {
            0x4E2E,
            0x4E29,
            0x4E26,
            0x4E26,
            0xFFFFFFFF,
            0xFFFFFFFF,
        },
        .bgPriority = 3,
        .vramTransfer = FALSE,
    },
};

// clang-format off
extern ALIGN_4 const u16 sTerrainSpriteSource_PlayerSide[TERRAIN_MAX];

extern ALIGN_4 const u16 sTerrainSpriteSource_EnemySide[TERRAIN_MAX];

extern ALIGN_4 const u16 sTerrainPaletteSource[TERRAIN_MAX][3];
// clang-format on

void Terrain_LoadResources(Terrain *terrain);

void Terrain_CreateSprite(Terrain *terrain);

void Terrain_DeleteSprite(Terrain *terrain);

void Terrain_UnloadResources(Terrain *terrain);

void Terrain_SetVisibility(Terrain *terrain, BOOL draw);

void Terrain_Init(Terrain *terrain, BattleSystem *battleSys, u16 side, int terrainType);

void Terrain_Destroy(Terrain *terrain);
