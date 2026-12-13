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

void Terrain_CreateSprite(Terrain *terrain)
{
    SpriteSystem *spriteSys;
    SpriteManager *spriteMan;
    const SpriteTemplate *spriteTemplate;

    spriteSys = BattleSystem_GetSpriteSystem(terrain->battleSys);
    spriteMan = BattleSystem_GetSpriteManager(terrain->battleSys);
    spriteTemplate = &sTerrainSpriteTemplates[terrain->side];

    terrain->managedSprite = SpriteSystem_NewSprite(spriteSys, spriteMan, spriteTemplate);
    Sprite_TickFrame(terrain->managedSprite->sprite);
}

void Terrain_DeleteSprite(Terrain *terrain)
{
    if (terrain->managedSprite == NULL) {
        return;
    }

    Sprite_DeleteAndFreeResources(terrain->managedSprite);
    terrain->managedSprite = NULL;
}

void Terrain_UnloadResources(Terrain *terrain)
{
    SpriteManager *spriteMan;
    int charResourceID, cellResourceID, animResourceID;

    spriteMan = BattleSystem_GetSpriteManager(terrain->battleSys);

    if (terrain->side == 0) {
        charResourceID = 20013;
        cellResourceID = 20005;
        animResourceID = 20005;
    } else {
        charResourceID = 20014;
        cellResourceID = 20006;
        animResourceID = 20006;
    }

    SpriteManager_UnloadCharObjById(spriteMan, charResourceID);
    SpriteManager_UnloadPlttObjById(spriteMan, 20009);
    SpriteManager_UnloadCellObjById(spriteMan, cellResourceID);
    SpriteManager_UnloadAnimObjById(spriteMan, animResourceID);
}

void Terrain_SetVisibility(Terrain *terrain, BOOL draw)
{
    if (terrain->managedSprite == NULL) {
        return;
    }

    ManagedSprite_SetDrawFlag(terrain->managedSprite, draw);
}

void Terrain_Init(Terrain *terrain, BattleSystem *battleSys, u16 side, int terrainType);

void Terrain_Destroy(Terrain *terrain);
