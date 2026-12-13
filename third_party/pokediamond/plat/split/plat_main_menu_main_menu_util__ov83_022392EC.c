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
    BgConfig *bgConfig;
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

extern MainMenuUtilManager sMainMenuUtilManager;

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

void LoadPokemonSprite(Sprite *sprite, Pokemon *mon, enum Species species, int form, u8 *buffer, PokemonSpriteTemplate *monSpriteTemplate);

void LoadGiftBoxSprite(MainMenuUtilManager *utilMan, enum MysteryGiftType giftType, WonderCard *wonderCard);

void LoadSpriteForMonGift(MainMenuUtilManager *param0, enum MysteryGiftType giftType, WonderCard *wonderCard);

void LoadItemSprite(MainMenuUtilManager *utilMan, enum MysteryGiftType giftType, WonderCard *wonderCard);

void LoadMysteryGiftPalettes(MainMenuUtilManager *utilMan);

void MainMenuUtil_LoadGiftSprite(BgConfig *bgConfig, WonderCard *wonderCard);

void MainMenuUtil_EncryptWonderCard(MysteryGiftEventData *eventData, WonderCard *wonderCard, enum HeapID heapID)
{

    MATHCRC16Table *crcTable = Heap_Alloc(heapID, sizeof(MATHCRC16Table));
    MATH_CRC16InitTable(crcTable);

    u16 headerCRC = MATH_CalcCRC16(crcTable, &eventData->header, sizeof(MysteryGiftEventHeader));
    Heap_Free(crcTable);

    u16 key[4];
    OS_GetMacAddress((u8 *)key);

    key[3] = key[1];
    key[1] = headerCRC;
    u16 magic = WONDER_CARD_ENCRYPTION_MAGIC;

    for (int i = 0; i < 4; i++) {
        key[i] = key[i] ^ magic;
        magic = key[i];
    }

    CRYPTORC4Context *cryptoCtx = Heap_Alloc(heapID, sizeof(CRYPTORC4Context));

    CRYPTO_RC4Init(cryptoCtx, key, sizeof(key));
    CRYPTO_RC4Encrypt(cryptoCtx, &eventData->wonderCard, sizeof(WonderCard), wonderCard);

    Heap_Free(cryptoCtx);
}

void MainMenuUtil_DecryptReceivedWonderCard(MysteryGiftEventData *eventData, WonderCard *wonderCard, enum HeapID heapID)
{
    MATHCRC16Table *crcTable = Heap_Alloc(heapID, sizeof(MATHCRC16Table));
    MATH_CRC16InitTable(crcTable);

    u16 headerCRC = MATH_CalcCRC16(crcTable, &eventData->header, sizeof(MysteryGiftEventHeader));
    Heap_Free(crcTable);

    u16 key[4];
    const WMBssDesc *bssDesc = sub_02033F3C(0); // Network ID 0 is the sending console
    memcpy(key, bssDesc->bssid, WM_SIZE_BSSID); // BSSID = MAC address of the sending console

    key[3] = key[1];
    key[1] = headerCRC;
    u16 magic = WONDER_CARD_ENCRYPTION_MAGIC;

    for (int i = 0; i < 4; i++) {
        key[i] = key[i] ^ magic;
        magic = key[i];
    }

    CRYPTORC4Context *cryptoCtx = Heap_Alloc(heapID, sizeof(CRYPTORC4Context));

    CRYPTO_RC4Init(cryptoCtx, key, sizeof(key));
    CRYPTO_RC4Encrypt(cryptoCtx, &eventData->wonderCard, sizeof(WonderCard), wonderCard);

    Heap_Free(cryptoCtx);
}

void MainMenuUtil_ListMenuCursorCB(ListMenu *listMenu, u32 index, u8 onInit)
{
    switch (onInit) {
    case FALSE:
        Sound_PlayEffect(SE_CONFIRM_sseq_3);
        break;
    case TRUE:
        break;
    }
}

void TerminateOnGBACartRemoved(void)
{
    if (PAD_DetectFold() == FALSE && CTRDG_IsAgbCartridge() == FALSE) {
        CTRDG_TerminateForPulledOut();
    }
}

void MainMenuUtil_ToggleTerminateOnGBACartRemoved(BOOL enable)
{
    if (enable == TRUE) {
        OS_DisableIrq();
        OS_SetIrqFunction(OS_IE_CARTRIDGE, TerminateOnGBACartRemoved);
        OS_EnableIrqMask(OS_IE_CARTRIDGE);
        OS_EnableIrq();
    } else {
        OS_DisableIrqMask(OS_IE_CARTRIDGE);
    }
}

void GBACartRemovedIrqStub(void)
{
    return;
}

void MainMenuUtil_UnsetGBACartIRQFunc(void)
{
    OS_DisableIrq();
    OS_SetIrqFunction(OS_IE_CARTRIDGE, GBACartRemovedIrqStub);
    OS_EnableIrqMask(OS_IE_CARTRIDGE);
    OS_EnableIrq();
}

void MainMenuUtil_InitSaving(SaveData *saveData);

enum SaveResult MainMenuUtil_SaveState(void);

void MainMenuUtil_ContinueSaving(void);

void MainMenuUtil_CancelSave(void);

int MainMenuUtil_GetSavingStatus(void);
