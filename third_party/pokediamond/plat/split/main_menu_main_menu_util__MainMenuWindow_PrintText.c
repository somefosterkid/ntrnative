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

int MainMenuWindow_PrintText(MainMenuWindow *window, int textEntryID)
{
    MainMenuUtilManager *utilMan = &sMainMenuUtilManager;
    int printerID;

    if (textEntryID != -1 && window->textEntryID != textEntryID) {
        window->textEntryID = textEntryID;

        if (window->clearBeforePrinting == TRUE) {
            Window_FillTilemap(window->window, window->backgroundColorIdx);
        }

        if (window->textEntryID != -1) {
            StringTemplate *strTemplate;
            MessageLoader *msgLoader = MessageLoader_Init(MSG_LOADER_LOAD_ON_DEMAND, NARC_INDEX_MSGDATA__PL_MSG, window->textBank, utilMan->heapID);

            if (window->strTemplate == NULL) {
                strTemplate = StringTemplate_Default(utilMan->heapID);
            } else {
                strTemplate = window->strTemplate;
            }

            String *string = MessageUtil_ExpandedString(strTemplate, msgLoader, window->textEntryID, utilMan->heapID);

            if (window->textRightAligned == FALSE) {
                printerID = Text_AddPrinterWithParamsAndColor(window->window, window->font, string, window->textXOffset, window->textYOffset, window->renderDelay, window->textColor, NULL);
            } else {
                int textWidth = Font_CalcStringWidth(window->font, string, Font_GetAttribute(window->font, FONTATTR_LETTER_SPACING));
                int windowWidth = Window_GetWidth(window->window) * TILE_WIDTH_PIXELS - textWidth;
                printerID = Text_AddPrinterWithParamsAndColor(window->window, window->font, string, windowWidth, window->textYOffset, window->renderDelay, window->textColor, NULL);

                window->textRightAligned = FALSE;
            }

            String_Free(string);

            if (window->strTemplate == NULL) {
                StringTemplate_Free(strTemplate);
            }

            MessageLoader_Free(msgLoader);
        }
    }

    window->renderDelay = TEXT_SPEED_NO_TRANSFER;
    return printerID;
}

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
