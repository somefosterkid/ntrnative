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

Sprite *MainMenuUtil_InitSprite(enum DSScreen screen, Sprite *sprite, int x, int y, int animationIdx);

void MainMenuUtil_FreeSprites(void);

/*
 * This function is actually incorrect, since the games check against (1 << version)
 * to know whether the mystery gift is valid for the current game.
 * This is however only ever used to set the bitmask for the Ranger Manaphy egg,
 * and since the wonder card is never saved (only the PGT), it doesn't matter.
 */
u32 MainMenuUtil_CalcMysteryGiftVersionBit(enum Version version);

void TransferGraphicsOnVBlank(void *unused);

int CalcPlttOffsetForGiftType(enum MysteryGiftType giftType);

void LoadPokemonSprite(Pokemon *mon, enum Species species, int form, u8 *buffer, PokemonSpriteTemplate *monSpriteTemplate);

void LoadGiftBoxSprite(MainMenuUtilManager *utilMan, enum MysteryGiftType giftType, WonderCard *wonderCard);

void LoadSpriteForMonGift(MainMenuUtilManager *param0, enum MysteryGiftType giftType, WonderCard *wonderCard)
{
    MainMenuUtil_LoadSprite(NARC_INDEX_DATA__TRADELIST, 10, 0, 11, 12, DS_SCREEN_SUB);
    MainMenuUtil_SetSubScreenViewRect(0 * FX32_ONE, 256 * FX32_ONE);

    param0->mysteryGiftSprite = MainMenuUtil_InitSprite(DS_SCREEN_SUB, param0->mysteryGiftSprite, HW_LCD_WIDTH / 2, 0, 1);
    Pokemon *mon = &wonderCard->pgt.data.pokemonGiftData.pokemon;

    switch (giftType) {
    case MYST_GIFT_POKEMON:
        LoadPokemonSprite(mon, Pokemon_GetValue(mon, MON_DATA_SPECIES, NULL), Pokemon_GetValue(mon, MON_DATA_FORM, NULL), param0->monSpriteBuffer, &param0->monSpriteTemplate);
        break;
    case MYST_GIFT_EGG:
        LoadPokemonSprite(mon, SPECIES_EGG, EGG_FORM_BASE, param0->monSpriteBuffer, &param0->monSpriteTemplate);
        break;
    case MYST_GIFT_MANAPHY_EGG:
        LoadPokemonSprite(mon, SPECIES_EGG, EGG_FORM_MANAPHY, param0->monSpriteBuffer, &param0->monSpriteTemplate);
        break;
    default:
        // Should never be reached
        break;
    }
}

void LoadItemSprite(MainMenuUtilManager *utilMan, enum MysteryGiftType giftType, WonderCard *wonderCard)
{
    int item;

    switch (giftType) {
    case MYST_GIFT_ITEM:
        item = wonderCard->pgt.data.itemGiftData.item;
        break;
    case MYST_GIFT_MEMBER_CARD:
        item = ITEM_MEMBER_CARD;
        break;
    case MYST_GIFT_OAKS_LETTER:
        item = ITEM_OAKS_LETTER;
        break;
    case MYST_GIFT_AZURE_FLUTE:
        item = ITEM_AZURE_FLUTE;
        break;
    default:
        // Should never be reached
        break;
    }

    MainMenuUtil_LoadSprite(NARC_INDEX_ITEMTOOL__ITEMDATA__ITEM_ICON, Item_FileID(item, ITEM_FILE_TYPE_ICON), Item_FileID(item, ITEM_FILE_TYPE_PALETTE), Item_IconNCERFile(), Item_IconNANRFile(), DS_SCREEN_SUB);
    MainMenuUtil_SetSubScreenViewRect(0 * FX32_ONE, 256 * FX32_ONE);

    utilMan->mysteryGiftSprite = MainMenuUtil_InitSprite(DS_SCREEN_SUB, utilMan->mysteryGiftSprite, HW_LCD_WIDTH / 2, 0, 0);
}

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
