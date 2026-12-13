#include "type_icon.h"

#include "constants/narc.h"
#include "generated/move_classes.h"
#include "generated/pokemon_contest_types.h"
#include "generated/pokemon_types.h"

#include "palette.h"
#include "sprite_system.h"

#include "res/graphics/battle/sprites.naix"

// clang-format off
extern ALIGN_4 const u32 sMoveTypeIconIndex[];

extern ALIGN_4 const u8 sMoveTypeIconPaletteIndex[];

extern ALIGN_4 const u32 sMoveCategoryIconIndex[];

extern ALIGN_4 const u8 sMoveCategoryIconPaletteIndex[];
// clang-format on

u32 TypeIcon_GetChar(enum PokemonType moveType);

u32 TypeIcon_GetPlttSrc(void);

u32 TypeIcon_GetCell(void);

u32 TypeIcon_GetAnim(void);

u8 TypeIcon_GetPltt(enum PokemonType moveType);

enum NarcID TypeIcon_GetNARC(void);

void TypeIcon_LoadChar(SpriteSystem *spriteSys, SpriteManager *spriteMan, NNS_G2D_VRAM_TYPE vramType, enum PokemonType moveType, u32 resourceID);

void TypeIcon_LoadPlttSrc(SpriteSystem *spriteSys, SpriteManager *spriteMan, NNS_G2D_VRAM_TYPE vramType, u32 resourceID);

void TypeIcon_LoadPltt(PaletteData *paletteData, enum PaletteBufferID bufferID, SpriteSystem *spriteSys, SpriteManager *spriteMan, NNS_G2D_VRAM_TYPE vramType, u32 resourceID);

void TypeIcon_LoadAnim(SpriteSystem *spriteSys, SpriteManager *spriteMan, u32 cellResourceID, u32 animResourceID);

void TypeIcon_UnloadChar(SpriteManager *spriteMan, u32 resourceID);

void TypeIcon_UnloadPlttSrc(SpriteManager *spriteMan, u32 resourceID);

void TypeIcon_UnloadAnim(SpriteManager *spriteMan, u32 cellResourceID, u32 animResourceID);

ManagedSprite *TypeIcon_NewTypeIconSprite(SpriteSystem *spriteSys, SpriteManager *spriteMan, enum PokemonType moveType, const SpriteTemplate *spriteTemplate);

void TypeIcon_DeleteSprite(ManagedSprite *managedSprite);

u32 CategoryIcon_GetChar(enum MoveClass moveCat);

u8 CategoryIcon_GetPltt(enum MoveClass moveCat);

enum NarcID CategoryIcon_GetNARC(void)
{
    return NARC_INDEX_BATTLE__GRAPHIC__PL_BATT_OBJ;
}

void CategoryIcon_LoadChar(SpriteSystem *spriteSys, SpriteManager *spriteMan, NNS_G2D_VRAM_TYPE vramType, enum MoveClass moveCat, u32 resourceID)
{
    SpriteSystem_LoadCharResObj(spriteSys, spriteMan, CategoryIcon_GetNARC(), CategoryIcon_GetChar(moveCat), TRUE, vramType, resourceID);
}

void CategoryIcon_UnloadChar(SpriteManager *spriteMan, u32 resourceID)
{
    SpriteManager_UnloadCharObjById(spriteMan, resourceID);
}

void CategoryIcon_DeleteSprite(ManagedSprite *managedSprite)
{
    Sprite_DeleteAndFreeResources(managedSprite);
}
