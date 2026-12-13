#include "main_menu/main_menu_util.h"

#include <crypto.h>
#include <nitro.h>
#include <string.h>

#include "constants/forms.h"
#include "constants/graphics.h"
#include "constants/narc.h"
#include "constants/versions.h"
#include "generated/items.h"

#include "main_menu/mystery_gift_app.h"

#include "assert.h"
#include "bg_window.h"
#include "char_transfer.h"
#include "character_sprite.h"
#include "font.h"
#include "graphics.h"
#include "gx_layers.h"
#include "heap.h"
#include "item.h"
#include "list_menu.h"
#include "message.h"
#include "message_util.h"
#include "mystery_gift.h"
#include "overlay_manager.h"
#include "pltt_transfer.h"
#include "pokemon.h"
#include "render_oam.h"
#include "render_window.h"
#include "savedata.h"
#include "screen_fade.h"
#include "sound_playback.h"
#include "sprite.h"
#include "sprite_resource.h"
#include "sprite_transfer.h"
#include "sprite_util.h"
#include "string_gf.h"
#include "string_template.h"
#include "system.h"
#include "text.h"
#include "unk_02033200.h"
#include "vram_transfer.h"

#include "res/graphics/main_menu/main_menu_graphics.naix"

#define WONDER_CARD_ENCRYPTION_MAGIC 0xD679

typedef struct MainMenuUtilManager MainMenuUtilManager;
typedef void (*MainMenuUtilVBlankFuncPtr)(MainMenuUtilManager *utilMan);

struct MainMenuUtilManager {
    BOOL initialized;
    enum HeapID heapID;
    int screenFadeQueuedState;
    BOOL fadeToWhite;
    int savingStatus;
    SaveData *saveData;
    void *unused_1C;
    int unused_20;
    BOOL unused_24[4];
    MainMenuSpriteManager spriteManager;
    Sprite *mysteryGiftSprite;
    int giftSpriteDelay;
    fx32 bottomScreenTopY;
    u8 monSpriteBuffer[MON_SPRITE_FRAME_MAX_SIZE_BYTES];
    PokemonSpriteTemplate monSpriteTemplate;
    MainMenuUtilVBlankFuncPtr onVBlank;
};

void TransferGraphicsOnVBlank(void *unused);

#if defined(SDK_PORT) || defined(NONMATCHING)
extern MainMenuUtilManager sMainMenuUtilManager __asm__("dp_main_menu_main_menu_util_sMainMenuUtilManager");
#else
extern MainMenuUtilManager sMainMenuUtilManager;
#endif

void MainMenuUtil_Init(enum HeapID heapID);

void *MainMenuUtil_InitAppAndFadeToBlack(ApplicationManager *appMan, enum HeapID heapID, int appDataSize, enum HeapSize heapSize);

void MainMenuUtil_InitBGLayer(BgConfig *bgConfig, enum BgLayer bgLayer, u8 screenSize, u32 screenBase, u32 charBase);

void MainMenuUtil_SetFadeToWhite(BOOL enable);

void MainMenuUtil_StartScreenFadeToState(enum FadeType fadeType, int destState, int *state, int waitState);

void MainMenuUtil_CheckScreenFadeDone(int *state);

void MainMenuUtil_InitWindow(MainMenuWindow *mainMenuWindow, Window *window, int textPalette, enum TextBank textBank, int baseTile, int framePalette);

void MainMenuWindow_SetDimensionsAndBasetile(MainMenuWindow *window, int width, int height, int baseTile);

void MainMenuWindow_SetScrollableAndFont(MainMenuWindow *window, BOOL scrollable, enum Font font);

void MainMenuWindow_SetTextOffsets(MainMenuWindow *window, int xOffset, int yOffset);

int MainMenuWindow_PrintText(MainMenuWindow *window, int textEntryID);

int MainMenuUtil_ShowWindowAtPos(BgConfig *param0, MainMenuWindow *window, int xPos, int yPos, int textEntryID);

int MainMenuWindow_GetSize(MainMenuWindow *window);

void MainMenuUtil_InitCharPlttTransferBuffers(void);

BOOL MainMenuUtil_CheckSpriteLoaderInit(void);

void MainMenuUtil_InitSpriteLoader(void);

MainMenuSpriteManager *MainMenuUtil_GetSpriteManager(void);

void MainMenuUtil_LoadSprite(enum NarcID narcID, int tilesID, int plttID, int cellID, int animID, enum DSScreen screen);

void MainMenuUtil_SetSubScreenViewRect(fx32 x, fx32 y);

void MainMenuUtil_UpdateSprites(void);

void MainMenuUtil_UpdateSpritesForAnimStatus(enum MysteryGiftAnimationStatus animStatus);

Sprite *MainMenuUtil_InitSprite(enum DSScreen screen, Sprite *sprite, int x, int y, int animationIdx)
{
    MainMenuUtilManager *utilMan = &sMainMenuUtilManager;

    if (sprite == NULL) {
        AffineSpriteListTemplate template;

        template.list = utilMan->spriteManager.spriteList;
        template.resourceData = &utilMan->spriteManager.resourceHeaders[screen];
        template.position.z = 0;
        template.affineScale.x = FX32_ONE;
        template.affineScale.y = FX32_ONE;
        template.affineScale.z = FX32_ONE;
        template.affineZRotation = 0;
        template.position.x = FX32_ONE * x;
        template.position.y = FX32_ONE * y;
        template.priority = 10;
        template.vramType = screen == DS_SCREEN_MAIN ? NNS_G2D_VRAM_TYPE_2DMAIN : NNS_G2D_VRAM_TYPE_2DSUB;
        template.heapID = utilMan->heapID;

        if (template.vramType == NNS_G2D_VRAM_TYPE_2DSUB) {
            template.position.y += utilMan->bottomScreenTopY;
        }

        sprite = SpriteList_AddAffine(&template);
    }

    Sprite_SetAnimateFlag(sprite, TRUE);
    Sprite_SetExplicitPriority(sprite, 0);
    Sprite_SetAnim(sprite, animationIdx);
    Sprite_SetDrawFlag(sprite, TRUE);

    return sprite;
}

void MainMenuUtil_FreeSprites(void)
{
    MainMenuUtilManager *utilMan = &sMainMenuUtilManager;
    MainMenuSpriteManager *spriteMan = &utilMan->spriteManager;

    if (utilMan->mysteryGiftSprite) {
        Sprite_Delete(utilMan->mysteryGiftSprite);
        utilMan->mysteryGiftSprite = NULL;
    }

    if (spriteMan->resources[DS_SCREEN_MAIN][SPRITE_RESOURCE_CHAR]) {
        SpriteTransfer_ResetCharTransfer(spriteMan->resources[DS_SCREEN_MAIN][SPRITE_RESOURCE_CHAR]);
    }

    if (spriteMan->resources[DS_SCREEN_SUB][SPRITE_RESOURCE_CHAR]) {
        SpriteTransfer_ResetCharTransfer(spriteMan->resources[DS_SCREEN_SUB][SPRITE_RESOURCE_CHAR]);
    }

    if (spriteMan->resources[DS_SCREEN_MAIN][SPRITE_RESOURCE_PLTT]) {
        SpriteTransfer_ResetPlttTransfer(spriteMan->resources[DS_SCREEN_MAIN][SPRITE_RESOURCE_PLTT]);
    }

    if (spriteMan->resources[DS_SCREEN_SUB][SPRITE_RESOURCE_PLTT]) {
        SpriteTransfer_ResetPlttTransfer(spriteMan->resources[DS_SCREEN_SUB][SPRITE_RESOURCE_PLTT]);
    }

    for (int i = 0; i < SPRITE_RESOURCE_MAX; i++) {
        SpriteResourceCollection_Delete(spriteMan->resourceCollections[i]);
        spriteMan->resourceCollections[i] = NULL;
    }

    SpriteList_Delete(spriteMan->spriteList);
    spriteMan->spriteList = NULL;

    RenderOam_Free();
    CharTransfer_Free();
    PlttTransfer_Free();

    SetVBlankCallback(NULL, NULL);
}

/*
 * This function is actually incorrect, since the games check against (1 << version)
 * to know whether the mystery gift is valid for the current game.
 * This is however only ever used to set the bitmask for the Ranger Manaphy egg,
 * and since the wonder card is never saved (only the PGT), it doesn't matter.
 */
u32 MainMenuUtil_CalcMysteryGiftVersionBit(enum Version version);

void TransferGraphicsOnVBlank(void *unused);

int CalcPlttOffsetForGiftType(enum MysteryGiftType giftType);

void LoadPokemonSprite(Sprite *sprite, Pokemon *mon, enum Species species, int form, u8 *buffer, PokemonSpriteTemplate *monSpriteTemplate);

void LoadGiftBoxSprite(MainMenuUtilManager *utilMan, enum MysteryGiftType giftType, WonderCard *wonderCard);

void LoadSpriteForMonGift(MainMenuUtilManager *param0, enum MysteryGiftType giftType, WonderCard *wonderCard);

void LoadItemSprite(MainMenuUtilManager *utilMan, enum MysteryGiftType giftType, WonderCard *wonderCard);

void LoadMysteryGiftPalettes(MainMenuUtilManager *utilMan);

void MainMenuUtil_LoadGiftSprite(BgConfig *bgConfig, WonderCard *wonderCard);

void MainMenuUtil_EncryptWonderCard(MysteryGiftEventData *eventData, WonderCard *wonderCard, enum HeapID heapID);

void MainMenuUtil_DecryptReceivedWonderCard(MysteryGiftEventData *eventData, WonderCard *wonderCard, enum HeapID heapID);

void MainMenuUtil_ListMenuCursorCB(ListMenu *listMenu, u32 index, u8 onInit);

void TerminateOnGBACartRemoved(void);

void MainMenuUtil_ToggleTerminateOnGBACartRemoved(BOOL enable);

void GBACartRemovedIrqStub(void);

void MainMenuUtil_UnsetGBACartIRQFunc(void);

void MainMenuUtil_InitSaving(SaveData *saveData);

enum SaveResult MainMenuUtil_SaveState(void);

void MainMenuUtil_ContinueSaving(void);

void MainMenuUtil_CancelSave(void);

int MainMenuUtil_GetSavingStatus(void);
