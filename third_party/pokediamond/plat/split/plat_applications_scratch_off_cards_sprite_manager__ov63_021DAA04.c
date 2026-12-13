#include "applications/scratch_off_cards/sprite_manager.h"

#include <nitro.h>

#include "char_transfer.h"
#include "gx_layers.h"
#include "pltt_transfer.h"
#include "render_oam.h"
#include "sprite.h"
#include "sprite_resource.h"
#include "sprite_transfer.h"
#include "sprite_util.h"
#include "vram_transfer.h"

void InitCharPlttTransferBuffers(void);
void InitPokemonSpriteResources(ScratchOffCardsAppSpriteManager *spriteMan, int resourceID, int resourceID2, enum NNS_G2D_VRAM_TYPE vRamType);
static void InitCardSpriteResources(ScratchOffCardsAppSpriteManager *spriteMan, int unused);
void InitBoxSpriteResources(ScratchOffCardsAppSpriteManager *spriteMan, int unused);
void InitWinPopupSpriteResources(ScratchOffCardsAppSpriteManager *spriteMan, int unused);

extern const u8 sCapacities[4];

void ScratchOffCardsApp_InitSpriteManager(ScratchOffCardsAppSpriteManager *spriteMan);

void InitCardSpriteResources(ScratchOffCardsAppSpriteManager *spriteMan, int unused);

void InitPokemonSpriteResources(ScratchOffCardsAppSpriteManager *spriteMan, int resourceID, int resourceID2, enum NNS_G2D_VRAM_TYPE vRamType);

void InitBoxSpriteResources(ScratchOffCardsAppSpriteManager *spriteMan, int unused);

void InitWinPopupSpriteResources(ScratchOffCardsAppSpriteManager *spriteMan, int unused);

Sprite *ScratchOffCardsApp_InitSprite(ScratchOffCardsAppSpriteManager *spriteMan, u32 resourceID, u32 animID, u32 resourcePriority, u32 priority, u8 onSubScreen);

void ScratchOffCardsApp_FreeSprites(ScratchOffCardsAppSpriteManager *spriteMan)
{
    for (u8 i = 0; i < 5; i++) {
        SpriteTransfer_ResetCharTransfer(spriteMan->resources[i][SPRITE_RESOURCE_CHAR]);
        SpriteTransfer_ResetPlttTransfer(spriteMan->resources[i][SPRITE_RESOURCE_PLTT]);
    }

    for (u8 i = 0; i < MAX_SPRITE_RESOURCE_GEN4; i++) {
        SpriteResourceCollection_Delete(spriteMan->resourceCollections[i]);
    }

    SpriteList_Delete(spriteMan->spriteList);
    RenderOam_Free();
    CharTransfer_Free();
    PlttTransfer_Free();
}

void InitCharPlttTransferBuffers(void);

extern u8 sBoxSpritePalettes[8];

void ScratchOffCardsApp_UpdateBoxPalettes(ScratchOffCardsAppSpriteManager *spriteMan, int index);
