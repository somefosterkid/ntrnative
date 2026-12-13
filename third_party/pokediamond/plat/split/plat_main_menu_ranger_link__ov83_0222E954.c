#include "main_menu/ranger_link.h"

#include <nitro.h>

#include "constants/charcode.h"
#include "constants/graphics.h"
#include "constants/versions.h"

#include "applications/title_screen.h"
#include "main_menu/main_menu_util.h"
#include "main_menu/ov97_02232DC8.h"
#include "main_menu/ov97_02233408.h"
#include "main_menu/struct_ov97_02232E38.h"
#include "main_menu/struct_ov97_022335A8.h"
#include "main_menu/wonder_cards_app.h"
#include "pch/global_pch.h"
#include "savedata/save_table.h"

#include "bg_window.h"
#include "font.h"
#include "game_options.h"
#include "graphics.h"
#include "gx_layers.h"
#include "heap.h"
#include "main.h"
#include "message.h"
#include "message_util.h"
#include "mystery_gift.h"
#include "network_icon.h"
#include "overlay_manager.h"
#include "pokedex.h"
#include "render_window.h"
#include "rtc.h"
#include "save_player.h"
#include "savedata.h"
#include "sound.h"
#include "sound_playback.h"
#include "sprite.h"
#include "string_gf.h"
#include "string_template.h"
#include "system.h"
#include "text.h"
#include "text_banks.h"
#include "trainer_info.h"
#include "unk_02033200.h"

#include "res/graphics/main_menu/main_menu_graphics.naix"
#include "res/text/bank/main_menu_alerts.h"
#include "res/text/bank/mystery_gift_menu.h"
#include "dpcall/GfGfxLoader_LoadScrnData.h"

FS_EXTERN_OVERLAY(game_opening);

#define BASE_TILE_STANDARD_WINDOW_FRAME 1
#define BASE_TILE_MESSAGE_BOX_FRAME     (BASE_TILE_STANDARD_WINDOW_FRAME + STANDARD_WINDOW_TILE_COUNT)
#define WINDOW_CONTENT_TILES_START      (BASE_TILE_MESSAGE_BOX_FRAME + SCROLLING_MESSAGE_BOX_TILE_COUNT)

typedef struct RangerPlatinumCharcodePair {
    u16 rangerCharcode;
    charcode_t platinumCharcode;
} RangerPlatinumCharcodePair;

enum RangerLinkMainState {
    RANGER_LINK_STATE_INIT = 0,
    RANGER_LINK_STATE_DEX_REQUIRED_ALERT,
    RANGER_LINK_STATE_CHECK_PGT_SPACE,
    RANGER_LINK_STATE_WAIT_EXIT_DELIVERY_MAN_ALERT,
    RANGER_LINK_STATE_HANDLE_WIRELESS,
    RANGER_LINK_STATE_SHOW_WONDERCARD,
    RANGER_LINK_STATE_WAIT_PLAYER_EXIT_WONDERCARD,
    RANGER_LINK_STATE_UNUSED_7,
    RANGER_LINK_STATE_UNUSED_8,
    RANGER_LINK_STATE_UNUSED_9,
    RANGER_LINK_STATE_UNUSED_10,
    RANGER_LINK_STATE_RESET_SYSTEM,
    RANGER_LINK_STATE_EXIT,
    RANGER_LINK_STATE_WAIT_SCREEN_TRANSITION,
    RANGER_LINK_STATE_UNUSED_14
};

enum RangerLinkRangerCommState {
    RANGER_COMM_STATE_INIT = 0,
    RANGER_COMM_STATE_WAIT_READY,
    RANGER_COMM_STATE_2,
    RANGER_COMM_STATE_3,
    RANGER_COMM_STATE_4,
    RANGER_COMM_STATE_UNUSED_5,
    RANGER_COMM_STATE_UNUSED_6,
    RANGER_COMM_STATE_7,
    RANGER_COMM_STATE_8,
    RANGER_COMM_STATE_9,
    RANGER_COMM_STATE_WAIT_RANGER_RESPONSE,
    RANGER_COMM_STATE_11,
    RANGER_COMM_STATE_12,
    RANGER_COMM_STATE_13,
    RANGER_COMM_STATE_14,
    RANGER_COMM_STATE_15,
    RANGER_COMM_STATE_16,
    RANGER_COMM_STATE_17,
    RANGER_COMM_STATE_18,
    RANGER_COMM_STATE_TRANSFER_COMPLETED,
    RANGER_COMM_STATE_WAIT_TRANSFER_COMPLETED,
    RANGER_COMM_STATE_UNUSED_21,
    RANGER_COMM_STATE_GOTO_CONNECTION_LOST,
    RANGER_COMM_STATE_CONNECTION_LOST,
    RANGER_COMM_STATE_UNUSED_24,
    RANGER_COMM_STATE_UNUSED_25,
    RANGER_COMM_STATE_CONNECTION_CANCELED,
    RANGER_COMM_STATE_DONE,
    RANGER_COMM_STATE_SHUTDOWN_WIRELESS_AND_REBOOT,
    RANGER_COMM_STATE_29,
    RANGER_COMM_STATE_30
};

enum RangerLinkRangerCommStatus {
    RANGER_COMM_STATUS_CONTINUE = 0,
    RANGER_COMM_STATUS_AWAITING_RANGER,
    RANGER_COMM_STATUS_UNUSED_2,
    RANGER_COMM_STATUS_UNUSED_3,
    RANGER_COMM_STATUS_TRANSFER_COMPLETED,
    RANGER_COMM_STATUS_CONNECTION_CANCELED,
};

typedef struct RangerLinkManager {
    enum HeapID heapID;
    BgConfig *bgConfig;
    SaveData *saveData;
    Pokedex *pokedex;
    TrainerInfo *trainerInfo;
    Options *options;
    Window stdWindow;
    Window messageBoxWindow;
    Window appNumberStdWindow;
    MainMenuWindow messageBox;
    MainMenuWindow manaphyEggTransferWindow;
    MainMenuWindow playerCommsDetails;
    int nextWindowBasetile;
    BOOL wirelessStarted;
    int unused_14C;
    int wirelessStatus;
    int unused_154;
    int wirelessActive;
    enum RangerLinkRangerCommState wirelessState;
    int timeout;
    int unk_164;
    int unk_168;
    u8 wirelessCommBuffer[12288];
    ApplicationManager *appMan;
    Sprite *downloadArrow;
    MysteryGift *mysteryGift;
    int unused_3178;
    int deliveryManOverloadedPrinterID;
    WonderCard manaphyEggWonderCard;
    WaitDial *waitDial;
} RangerLinkManager;

// never modified but can't be made const
extern RangerPlatinumCharcodePair sRangerPlatinumCharcodesMapping[291];

extern enum RangerLinkRangerCommState gDummyRangerLinkWirelessState; // required for matching (???), can't be made static

static void ShowPlayerCommsDetails(RangerLinkManager *param0);
void LoadBottomScreenBGGraphics(RangerLinkManager *param0);
enum RangerLinkRangerCommStatus DoRangerComm(RangerLinkManager *param0);
MysteryGift *SaveData_GetMysteryGift(SaveData *saveData);

u16 ConvertPlatinumCharcodeToRanger(charcode_t platinumCharcode);

void TrainerIDToRangerString(u16 *dest, int id);

extern u16 sRangerCharsTrainerName[TRAINER_NAME_LEN + 1];

extern u16 sRangerCharsTrainerID[10];

extern u8 Unk_ov97_0223E53C[42];

extern UnkStruct_ov97_02232E38 WirelessCommInfo;

void TrainerInfoToRangerStrings(RangerLinkManager *param0);

void InitAndLoadGraphics(RangerLinkManager *param0)
{
    GXBanks banks = {
        GX_VRAM_BG_128_A,
        GX_VRAM_BGEXTPLTT_NONE,
        GX_VRAM_SUB_BG_128_C,
        GX_VRAM_SUB_BGEXTPLTT_NONE,
        GX_VRAM_OBJ_64_E,
        GX_VRAM_OBJEXTPLTT_NONE,
        GX_VRAM_SUB_OBJ_16_I,
        GX_VRAM_SUB_OBJEXTPLTT_NONE,
        GX_VRAM_TEX_0_B,
        GX_VRAM_TEXPLTT_01_FG
    };
    GraphicsModes graphicsModes = {
        GX_DISPMODE_GRAPHICS,
        GX_BGMODE_0,
        GX_BGMODE_0,
        GX_BG0_AS_2D
    };

    GXLayers_SetBanks(&banks);

    SetAllGraphicsModes(&graphicsModes);
    MainMenuUtil_InitBGLayer(param0->bgConfig, BG_LAYER_MAIN_0, BG_SCREEN_SIZE_256x256, GX_BG_SCRBASE_0xf000 * 0x800, GX_BG_CHARBASE_0x00000 * 0x4000);
    MainMenuUtil_InitBGLayer(param0->bgConfig, BG_LAYER_MAIN_1, BG_SCREEN_SIZE_256x256, GX_BG_SCRBASE_0xf800 * 0x800, GX_BG_CHARBASE_0x04000 * 0x4000);
    MainMenuUtil_InitBGLayer(param0->bgConfig, BG_LAYER_SUB_0, BG_SCREEN_SIZE_256x256, GX_BG_SCRBASE_0x7800 * 0x800, GX_BG_CHARBASE_0x00000 * 0x4000);
    MainMenuUtil_InitBGLayer(param0->bgConfig, BG_LAYER_SUB_1, BG_SCREEN_SIZE_256x256, GX_BG_SCRBASE_0x7000 * 0x800, GX_BG_CHARBASE_0x04000 * 0x4000);

    Text_ResetAllPrinters();
    Font_LoadTextPalette(PAL_LOAD_MAIN_BG, PLTT_OFFSET(0), param0->heapID);
    LoadStandardWindowGraphics(param0->bgConfig, BG_LAYER_MAIN_0, BASE_TILE_STANDARD_WINDOW_FRAME, 1, STANDARD_WINDOW_SYSTEM, param0->heapID);

    int frameType = Options_Frame(param0->options);

    LoadMessageBoxGraphics(param0->bgConfig, BG_LAYER_MAIN_0, BASE_TILE_MESSAGE_BOX_FRAME, 2, frameType, param0->heapID);
    Graphics_LoadPalette(NARC_INDEX_GRAPHIC__MYSTERY, mystery_gift_bg_tiles_NCLR, PAL_LOAD_MAIN_BG, PLTT_OFFSET(8), PALETTE_SIZE_BYTES, param0->heapID);
    Graphics_LoadTilesToBgLayer(NARC_INDEX_GRAPHIC__MYSTERY, mystery_gift_bg_tiles_NCGR_lz, param0->bgConfig, BG_LAYER_MAIN_1, 0, 160 * TILE_SIZE_4BPP, TRUE, param0->heapID);
    GfGfxLoader_LoadScrnData(NARC_INDEX_GRAPHIC__MYSTERY, mystery_gift_bg_NSCR_lz, param0->bgConfig, BG_LAYER_MAIN_1, 0, SCREEN_WIDTH_TILES * SCREEN_HEIGHT_TILES * sizeof(u16), TRUE, param0->heapID);
    Bg_ChangeTilemapRectPalette(param0->bgConfig, BG_LAYER_MAIN_1, 0, 0, SCREEN_WIDTH_TILES, SCREEN_HEIGHT_TILES, 8);
    Bg_CopyTilemapBufferToVRAM(param0->bgConfig, BG_LAYER_MAIN_1);

    LoadBottomScreenBGGraphics(param0);
}

void LoadBottomScreenBGGraphics(RangerLinkManager *param0);

BOOL ShowDexRequiredAlert(RangerLinkManager *param0);

void ShowWindowsAndDownloadArrow(RangerLinkManager *param0);

void ShowPlayerCommsDetails(RangerLinkManager *param0);

void FreeApplicationResources(ApplicationManager *appMan);

BOOL RangerLink_Init(ApplicationManager *appMan, int *unused);

BOOL RangerLink_Main(ApplicationManager *appMan, int *state);

BOOL RangerLink_Exit(ApplicationManager *appMan, int *unused);

void CreateManaphyEggMysteryGift(RangerLinkManager *param0);

void SetTimeout(RangerLinkManager *param0, int param1);

BOOL CheckCommunicationInterrupted(RangerLinkManager *rangerLinkMan, enum RangerLinkRangerCommState *state, BOOL param2, u32 cancelKey);

enum RangerLinkRangerCommStatus DoRangerComm(RangerLinkManager *rangerLinkMan);

extern const ApplicationManagerTemplate gRangerLinkAppTemplate;
