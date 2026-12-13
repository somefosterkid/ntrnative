#include "battle/terrain.h"

#include "generated/battle_terrains.h"

#include "struct_decls/battle_system.h"

#include "battle/battle_system.h"

#include "narc.h"
#include "palette.h"
#include "sprite_system.h"

#include "res/graphics/battle/sprites.naix"

extern const SpriteTemplate sTerrainSpriteTemplates[2];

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

void Terrain_Destroy(Terrain *terrain)
{
    Terrain_DeleteSprite(terrain);
    Terrain_UnloadResources(terrain);
    MI_CpuClearFast(terrain, sizeof(Terrain));
}
