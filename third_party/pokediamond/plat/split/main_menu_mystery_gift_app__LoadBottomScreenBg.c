#include "main_menu/mystery_gift_app.h"

#include <nitro.h>
#include <string.h>

#include "constants/graphics.h"
#include "constants/narc.h"
#include "constants/savedata/savedata.h"
#include "constants/string.h"
#include "generated/text_banks.h"

#include "applications/title_screen.h"
#include "main_menu/distribution_cartridge.h"
#include "main_menu/main_menu_util.h"
#include "main_menu/ov97_0222D04C.h"
#include "main_menu/ov97_02232054.h"
#include "main_menu/ov97_02238534.h"
#include "main_menu/ov97_02238D74.h"
#include "main_menu/wonder_cards_app.h"
#include "savedata/save_table.h"

#include "bg_window.h"
#include "brightness_controller.h"
#include "comm_manager.h"
#include "communication_system.h"
#include "font.h"
#include "game_options.h"
#include "graphics.h"
#include "gx_layers.h"
#include "heap.h"
#include "list_menu.h"
#include "main.h"
#include "math_util.h"
#include "message.h"
#include "message_util.h"
#include "mystery_gift.h"
#include "network_icon.h"
#include "overlay_manager.h"
#include "pokemon.h"
#include "render_window.h"
#include "rtc.h"
#include "save_player.h"
#include "savedata.h"
#include "screen_fade.h"
#include "sound.h"
#include "sound_playback.h"
#include "sprite.h"
#include "sprite_resource.h"
#include "sprite_transfer.h"
#include "sprite_util.h"
#include "string_gf.h"
#include "string_list.h"
#include "string_template.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "system.h"
#include "system_data.h"
#include "text.h"
#include "unk_02033200.h"
#include "unk_020363E8.h"

#include "res/graphics/main_menu/main_menu_graphics.naix"
#include "res/text/bank/mystery_gift_menu.h"
#include "res/text/bank/unk_0695.h"
#include "dpcall/GfGfxLoader_LoadScrnData.h"

#define HEAP_ID_MYSTERY_GIFT_APP HEAP_ID_86 /* m3c: this plat snapshot numbers these heaps */
#define HEAP_ID_WONDER_CARDS_APP HEAP_ID_87
#define HEAP_ID_NETWORK_ICON HEAP_ID_91

FS_EXTERN_OVERLAY(game_opening);
FS_EXTERN_OVERLAY(main_menu);

#define EVENT_LOCATION_MOVIES_START     3
#define EVENT_LOCATION_MOVIES_END       14
#define EVENT_LOCATION_POKEMON_EVENT_09 64
#define EVENT_LOCATION_POKEMON_EVENT_16 71

#define MG_BACKGROUND_TILESET_SIZE   (10 * 16)
#define MG_BACKGROUND_TILEMAP_WIDTH  (HW_LCD_WIDTH / 8)
#define MG_BACKGROUND_TILEMAP_HEIGHT (HW_LCD_HEIGHT / 8)

#define NUM_MYSTERY_GIFT_PARTICLES 80

#define HIDE_DOWNLOADING_ARROW -1

#define FOUND_GIFT_CARTRIDGE 19
#define FOUND_GIFT_WIFI      27

// Make sure to update the NUM_TILES constants below if you change the size of these windows.
#define MAIN_MG_MENU_MSG_BOX_WIDTH    27
#define MAIN_MG_MENU_MSG_BOX_HEIGHT   4
#define MAIN_MG_MENU_WIDTH            16
#define MAIN_MG_MENU_MAX_HEIGHT       (2 * NELEMS(sMysteryGiftMenuOptions))
#define RECEPTION_METHODS_MENU_WIDTH  16
#define RECEPTION_METHODS_MENU_HEIGHT (2 * NELEMS(sMysteryGiftReceiveOptions))
#define YES_NO_MENU_WIDTH             6
#define YES_NO_MENU_HEIGHT            4

// Integer literals in these macros are used where the actual dimensions of the window above don't match the number of tiles allocated to them
#define NUM_TILES_MAIN_MG_MENU_MSG_BOX   (26 * 6)
#define NUM_TILES_MAIN_MG_MENU           (16 * MAIN_MG_MENU_MAX_HEIGHT)
#define NUM_TILES_RECEPTION_METHODS_MENU (17 * RECEPTION_METHODS_MENU_HEIGHT)
#define NUM_TILES_YES_NO_MENU            (YES_NO_MENU_WIDTH * YES_NO_MENU_HEIGHT)

#define BASE_TILE_MESSAGE_BOX_FRAME      1
#define BASE_TILE_MG_WINDOW_FRAME        (BASE_TILE_MESSAGE_BOX_FRAME + SCROLLING_MESSAGE_BOX_TILE_COUNT)
#define BASE_TILE_MAIN_APP_MENU_MSG_BOX  (BASE_TILE_MG_WINDOW_FRAME + STANDARD_WINDOW_TILE_COUNT)
#define BASE_TILE_MAIN_APP_MENU          (BASE_TILE_MAIN_APP_MENU_MSG_BOX + NUM_TILES_MAIN_MG_MENU_MSG_BOX)
#define BASE_TILE_RECEPTION_METHODS_MENU (BASE_TILE_MAIN_APP_MENU + NUM_TILES_MAIN_MG_MENU)
#define BASE_TILE_YES_NO_MENU            (BASE_TILE_RECEPTION_METHODS_MENU + NUM_TILES_RECEPTION_METHODS_MENU)
#define BASE_TILE_WONDERCARD_TITLE       (BASE_TILE_YES_NO_MENU + NUM_TILES_YES_NO_MENU)
#define BASE_TILE_WIFI_COMM_ERROR_WINDOW 100

enum MysteryGiftAnimBrightnessFadeDirection {
    FADE_TOWARDS_NORMAL,
    FADE_TOWARDS_BLACK,
    FADE_TOWARDS_WHITE
};

enum MysteryGiftMenuOption {
    MG_MENU_RECEIVE_GIFT,
    MG_MENU_CHECK_CARD,
    MG_MENU_EXIT,
};

enum MysteryGiftReceptionMethod {
    RECEPTION_METHOD_NONE = 0,
    RECEIVE_FROM_FRIEND,
    RECEIVE_FROM_GBA_CARTRIDGE,
    RECEIVE_FROM_LOCAL_WIRELESS,
    RECEIVE_FROM_WIFI,
    NUM_RECEPTION_METHODS = RECEIVE_FROM_WIFI,
};

enum MysteryGiftCanReceiveStatus {
    MYSTERY_GIFT_CAN_RECEIVE,
    MYSTERY_GIFT_CANT_RECEIVE_WRONG_VERSION,
    MYSTERY_GIFT_CANT_RECEIVE_ALREADY_RECEIVED,
    MYSTERY_GIFT_CANT_RECEIVE_NO_PGT_SLOT,
    MYSTERY_GIFT_CANT_RECEIVE_NO_WC_SLOT,
    MYSTERY_GIFT_CAN_RECEIVE_FROM_FRIEND,
};

enum WirelessDistributionSearchState {
    WIRELESS_DISTRIBUTION_STATE_INIT = 37,
    WIRELESS_DISTRIBUTION_STATE_38,
    WIRELESS_DISTRIBUTION_STATE_39,
    WIRELESS_DISTRIBUTION_STATE_40,
    WIRELESS_DISTRIBUTION_STATE_41,
    WIRELESS_DISTRIBUTION_STATE_42,
    WIRELESS_DISTRIBUTION_STATE_43,
    WIRELESS_DISTRIBUTION_STATE_44,
    WIRELESS_DISTRIBUTION_STATE_45,
    WIRELESS_DISTRIBUTION_STATE_46,
    WIRELESS_DISTRIBUTION_STATE_47,
    WIRELESS_DISTRIBUTION_STATE_48,
};

enum MysteryGiftAnimationStage {
    MG_ANIMATION_STAGE_SETUP = 0,
    MG_ANIMATION_STAGE_FADE_BG_BLACK,
    MG_ANIMATION_STAGE_PARTICLES_GATHERING,
    MG_ANIMATION_STAGE_SETUP_IMPLOSION,
    MG_ANIMATION_STAGE_IMPLODE,
    MG_ANIMATION_STAGE_FLASH_WHITE,
    MG_ANIMATION_STAGE_MOVE_TO_BOTTOM_SCREEN,
    MG_ANIMATION_STAGE_SPIRAL_OUT,
    MG_ANIMATION_STAGE_FADE_BG_WHITE,
    MG_ANIMATION_STAGE_RETURN_BG_NORMAL,
    MG_ANIMATION_STAGE_DONE = 255,
};

enum ParticleAnimationType {
    PARTICLE_ANIMATION_TYPE_ORBIT_0 = 0,
    PARTICLE_ANIMATION_TYPE_ORBIT_1,
    PARTICLE_ANIMATION_TYPE_ORBIT_2,
    PARTICLE_ANIMATION_TYPE_ORBIT_3,

    PARTICLE_ANIMATION_TYPE_SPIRAL_OUT_0 = 4,
    PARTICLE_ANIMATION_TYPE_SPIRAL_OUT_1,

    PARTICLE_ANIMATION_TYPE_RUSH_TO_CENTER = 255,
};

typedef enum MysteryGiftAppState (*StateTransitionFuncPtr)(ApplicationManager *);

typedef struct StateTransitionMenuOptionTemplate {
    int textEntryId;
    StateTransitionFuncPtr stateTransitionFuncPtr;
} StateTransitionMenuOptionTemplate;

typedef struct MysteryGiftParticle {
    int unused_00;
    int timeSinceCenterReached;
    BOOL animationDone;
    Sprite *sprite;
    VecFx32 animationCenter;
    fx32 speedToCenter;
    fx32 centerZoneRadius;
    int inFinalAnimationPhase;
    int angleAroundCenter;
    int animationType;
    int apparitionDelay;
    int movementAngle;
    int speed;
    int spiralOutAcceleration;
    int horizontalSpeed;
    int verticalSpeed;
    SysTask *animationSysTask;
} MysteryGiftParticle;

typedef struct MysteryGiftAnimationManager {
    int animationStage;
    int unused_04;
    s8 blendBrightness;
    MainMenuSpriteManager *spriteMan;
    SpriteResourcesHeader spriteResourcesHeaders[DS_SCREEN_MAX];
    SpriteResource *spriteResources[DS_SCREEN_MAX][SPRITE_RESOURCE_MAX];
    MysteryGiftParticle topScreenSmallParticles[NUM_MYSTERY_GIFT_PARTICLES];
    MysteryGiftParticle bottomScreenSmallParticles[NUM_MYSTERY_GIFT_PARTICLES];
    MysteryGiftParticle topScreenLargeParticle;
    MysteryGiftParticle bottomScreenLargeParticle;
    enum MysteryGiftAnimationStatus *animationStatusPtr;
} MysteryGiftAnimationManager;

enum MysteryGiftAppState ShowMysteryGiftReceptionMethodsMenu(ApplicationManager *appMan);
enum MysteryGiftAppState ExitToWonderCardsApp(ApplicationManager *appMan);
enum MysteryGiftAppState ExitToTitleScreen(ApplicationManager *appMan);
enum MysteryGiftAppState AskConfirmWireless_FriendOrGBA(ApplicationManager *appMan);
enum MysteryGiftAppState AskConfirmWireless_WirelessDistribution(ApplicationManager *appMan);
enum MysteryGiftAppState AskConfirmConnectToWFC(ApplicationManager *appMan);
enum MysteryGiftAppState ReturnToMysteryGiftMenu(ApplicationManager *appMan);
enum MysteryGiftAppState SetupFriendOrGBADistribution(ApplicationManager *appMan);
enum MysteryGiftAppState ReturnToReceptionMethodChoiceAfterRefusingWireless(ApplicationManager *appMan);
enum MysteryGiftAppState SendGiftRequestIfCanReceive(ApplicationManager *appMan);
enum MysteryGiftAppState ReturnToReceptionMethodChoiceAfterRefusingGift(ApplicationManager *appMan);
enum MysteryGiftAppState InitWFCConnection(ApplicationManager *appMan);
enum MysteryGiftAppState StartSearchLocalWirelessDistribution(ApplicationManager *appMan);
enum MysteryGiftAppState CheckPlayerCanReceive_WirelessDistribution(ApplicationManager *appMan);
enum MysteryGiftAppState DisconnectLocalWireless(ApplicationManager *appMan);

void MakeStateChangeListMenuFromEntryTemplates(ApplicationManager *appMan, StateTransitionMenuOptionTemplate *entries, int numEntries, Window *window, u32 msgBoxEntryId);
void ShowMysteryGiftMenuOptions(ApplicationManager *appMan, int windowBaseTile, u32 textEntryId);
void ShowMessageBox(ApplicationManager *appMan, Window *window, u32 entryId);
void ov97_022302D4(void);
void ov97_02230224(MysteryGiftAppData *appData);
void UpdateLocalWirelessDistributionState(MysteryGiftAppData *appData);
int ShowMessageBoxIntoStateTransition(ApplicationManager *appMan, Window *window, int textEntryId, enum MysteryGiftAppState nextState);
void RunParticleAnimationFrame(SysTask *sysTask, MysteryGiftParticle *particle);
void MysteryGiftApp_SetApplicationManager(ApplicationManager *appMan);

#if defined(SDK_PORT) || defined(NONMATCHING)
extern ApplicationManager *sApplicationManager __asm__("dp_main_menu_mystery_gift_app_sApplicationManager");
#else
extern ApplicationManager *sApplicationManager;
#endif

extern StateTransitionMenuOptionTemplate sMysteryGiftMenuOptions[];

extern StateTransitionMenuOptionTemplate sMysteryGiftReceiveOptions[4];

extern StateTransitionMenuOptionTemplate sStartWirelessCommsOptions_FriendOrGBA[2];

extern StateTransitionMenuOptionTemplate sConfirmReceiveGiftOptions[2];

extern StateTransitionMenuOptionTemplate sConfirmConnectToWFCOptions[2];

// Gets optimized out if declared static.
extern StateTransitionMenuOptionTemplate sUnusedYesNoOptions[2];

extern StateTransitionMenuOptionTemplate sStartWirelessCommsOption_WirelessDistribution[2];

extern StateTransitionMenuOptionTemplate sConfirmReceiveGiftOptions_WirelessDistribution[2];

extern ListMenuTemplate sMysteryGiftAppListMenuTemplate;

#if defined(SDK_PORT) || defined(NONMATCHING)
extern int sWirelessDistribState __asm__("dp_main_menu_mystery_gift_app_sWirelessDistribState");
#else
extern int sWirelessDistribState;
#endif
#if defined(SDK_PORT) || defined(NONMATCHING)
extern int Unk_ov97_0223F1B4 __asm__("dp_main_menu_mystery_gift_app_Unk_ov97_0223F1B4");
#else
extern int Unk_ov97_0223F1B4;
#endif
#if defined(SDK_PORT) || defined(NONMATCHING)
extern void *Unk_ov97_0223F1AC __asm__("dp_main_menu_mystery_gift_app_Unk_ov97_0223F1AC");
#else
extern void *Unk_ov97_0223F1AC;
#endif

void ToggleWaitDial(MysteryGiftAppData *appData, BOOL show);

void MysteryGiftApp_ToggleWaitDial(MysteryGiftAppData *appData, BOOL show);

void FreeApplicationResources(ApplicationManager *appMan);

void LoadDownloadArrowSpriteResources(MysteryGiftAppData *appData);

void SetDownloadArrowAnim(MysteryGiftAppData *appData, int animID);

void EraseStdFrameIfInUse(Window *window, u8 skipTransfer);

void EraseMsgBoxIfInUse(Window *window, u8 skipTransfer);

enum MysteryGiftAppState SetupFriendOrGBADistribution(ApplicationManager *appMan);

enum MysteryGiftAppState SendGiftRequestIfCanReceive(ApplicationManager *appMan);

WonderCard *GetReceivedWonderCard(ApplicationManager *appMan);

BOOL ShouldPlayAnimation(WonderCard *wonderCard);

void MainCallbackSaveGame(MysteryGiftAppData *appData);

void SaveReceivedGift(ApplicationManager *appMan);

void ShowConfirmReceiveGiftMenu(ApplicationManager *appMan, BOOL hideMsgBox);

enum MysteryGiftAppState ReturnToReceptionMethodChoiceAfterRefusingWireless(ApplicationManager *appMan);

enum MysteryGiftAppState AskConfirmWireless_FriendOrGBA(ApplicationManager *appMan);

enum MysteryGiftAppState AskConfirmConnectToWFC(ApplicationManager *appMan);

enum MysteryGiftAppState AskConfirmWireless_WirelessDistribution(ApplicationManager *appMan);

void ShowConfirmReceiveGiftMenu_LocalWireless(ApplicationManager *appMan);

enum MysteryGiftAppState ReturnToReceptionMethodChoiceAfterRefusingGift(ApplicationManager *appMan);

enum MysteryGiftAppState StartSearchLocalWirelessDistribution(ApplicationManager *appMan);

enum MysteryGiftAppState CheckPlayerCanReceive_WirelessDistribution(ApplicationManager *appMan);

enum MysteryGiftAppState DisconnectLocalWireless(ApplicationManager *appMan);

enum MysteryGiftAppState InitWFCConnection(ApplicationManager *appMan);

enum MysteryGiftAppState ReturnToMysteryGiftMenu(ApplicationManager *appMan);

enum MysteryGiftAppState ShowMysteryGiftReceptionMethodsMenu(ApplicationManager *appMan);

enum MysteryGiftAppState ExitToWonderCardsApp(ApplicationManager *appMan);

enum MysteryGiftAppState ExitToTitleScreen(ApplicationManager *appMan);

void InitBgLayer(BgConfig *bgConfig, int bgLayer, u32 screenBase, u32 charBase);

void SetupGraphics(BgConfig *bgConfig);

void LoadBottomScreenBg(BgConfig *bgConfig)
{
    Graphics_LoadPalette(NARC_INDEX_GRAPHIC__MYSTERY, mystery_gift_bg_tiles_NCLR, PAL_LOAD_SUB_BG, PLTT_OFFSET(8), PALETTE_SIZE_BYTES, HEAP_ID_MYSTERY_GIFT_APP);
    Graphics_LoadTilesToBgLayer(NARC_INDEX_GRAPHIC__MYSTERY, mystery_gift_bg_tiles_NCGR_lz, bgConfig, BG_LAYER_SUB_1, 0, MG_BACKGROUND_TILESET_SIZE * TILE_SIZE_4BPP, TRUE, HEAP_ID_MYSTERY_GIFT_APP);
    GfGfxLoader_LoadScrnData(NARC_INDEX_GRAPHIC__MYSTERY, mystery_gift_bg_NSCR_lz, bgConfig, BG_LAYER_SUB_1, 0, MG_BACKGROUND_TILEMAP_WIDTH * MG_BACKGROUND_TILEMAP_HEIGHT * 2, TRUE, HEAP_ID_MYSTERY_GIFT_APP);
    Bg_ChangeTilemapRectPalette(bgConfig, BG_LAYER_SUB_1, 0, 0, MG_BACKGROUND_TILEMAP_WIDTH, MG_BACKGROUND_TILEMAP_HEIGHT, 8);
    Bg_CopyTilemapBufferToVRAM(bgConfig, BG_LAYER_SUB_1);
}

void LoadBothScreensBg(BgConfig *bgConfig)
{
    Graphics_LoadPalette(NARC_INDEX_GRAPHIC__MYSTERY, mystery_gift_bg_tiles_NCLR, PAL_LOAD_MAIN_BG, PLTT_OFFSET(8), PALETTE_SIZE_BYTES, HEAP_ID_MYSTERY_GIFT_APP);
    Graphics_LoadTilesToBgLayer(NARC_INDEX_GRAPHIC__MYSTERY, mystery_gift_bg_tiles_NCGR_lz, bgConfig, BG_LAYER_MAIN_1, 0, MG_BACKGROUND_TILESET_SIZE * TILE_SIZE_4BPP, TRUE, HEAP_ID_MYSTERY_GIFT_APP);
    GfGfxLoader_LoadScrnData(NARC_INDEX_GRAPHIC__MYSTERY, mystery_gift_bg_NSCR_lz, bgConfig, BG_LAYER_MAIN_1, 0, MG_BACKGROUND_TILEMAP_WIDTH * MG_BACKGROUND_TILEMAP_HEIGHT * 2, TRUE, HEAP_ID_MYSTERY_GIFT_APP);
    Bg_ChangeTilemapRectPalette(bgConfig, BG_LAYER_MAIN_1, 0, 0, MG_BACKGROUND_TILEMAP_WIDTH, MG_BACKGROUND_TILEMAP_HEIGHT, 8);
    Bg_CopyTilemapBufferToVRAM(bgConfig, BG_LAYER_MAIN_1);

    LoadBottomScreenBg(bgConfig);
}

void MakeStateChangeListMenuFromEntryTemplates(ApplicationManager *appMan, StateTransitionMenuOptionTemplate *entries, int numEntries, Window *window, u32 msgBoxEntryId);

void ShowMysteryGiftMenuOptions(ApplicationManager *appMan, int windowBaseTile, u32 textEntryId);

void ShowMessageBox(ApplicationManager *appMan, Window *window, u32 entryId);

void ShowWonderCardTitle(ApplicationManager *appMann, Window *window, charcode_t *title);

void ProcessStateTransitionMenuInput(ApplicationManager *appMan, enum MysteryGiftAppState *state, StateTransitionFuncPtr onCancel);

BOOL ShowAppMainMenu(ApplicationManager *appMan, MysteryGiftAppData *appData);

void SearchForWiFiDistributionEvent(ApplicationManager *appMan, enum MysteryGiftAppState *state);

void MysteryGiftApp_ShowWiFiCommError(MysteryGiftAppData *appData);

int ShowMessageBoxForCanReceiveStatus(ApplicationManager *appMan);

static inline int WaitUntilMsgBoxPrinterFinished(ApplicationManager *appMan, int nextState)
{
    return ShowMessageBoxIntoStateTransition(appMan, NULL, 0, nextState);
}

int ShowMessageBoxIntoStateTransition(ApplicationManager *appMan, Window *window, int textEntryId, enum MysteryGiftAppState nextState);

void FreeMultiplayerCommResources(MysteryGiftAppData *appData);

int MysteryGiftApp_Init(ApplicationManager *appMan, int *unused);

void LoadParticleSpriteResources(MysteryGiftAnimationManager *animMan);

Sprite *InitParticleSprite(MysteryGiftAnimationManager *animMan, int vramType);

void SetupTopScreenLargeParticle(MysteryGiftAnimationManager *animMan);

void SetupBottomScreenLargeParticle(MysteryGiftAnimationManager *animMan);

void DeleteTopScreenLargeParticle(MysteryGiftAnimationManager *animMan);

void DeleteBottomScreenLargeParticle(MysteryGiftAnimationManager *animMan);

void UpdateAllParticleSpritesAnimations(MysteryGiftAnimationManager *animMan);

void InitAllTopScreenParticlesSprite(MysteryGiftAnimationManager *animMan);

void InitSomeTopScreenParticlesSprite(MysteryGiftAnimationManager *animMan);

void InitAllBottomScreenParticlesSprite(MysteryGiftAnimationManager *animMan);

void DeleteTopScreenSmallParticles(MysteryGiftAnimationManager *animMan);

void DeleteBottomScreenSmallParticles(MysteryGiftAnimationManager *animMan);

void SetupTopScreenParticlesForGather(MysteryGiftAnimationManager *animMan);

void SetupTopScreenParticlesForImplosion(MysteryGiftAnimationManager *animMan);

void SetupBottomScreenSmallParticlesForSpiralOut(MysteryGiftAnimationManager *animMan);

BOOL CalcVecTowardsCenter(s16 centerX, s16 centerY, f32 particleX, f32 particleY, f32 *outX, f32 *outY, f32 length, s16 minDistanceToCenter);

void RunParticleAnimationFrame(SysTask *sysTask, MysteryGiftParticle *particle);

void SetTopScreenBlendBrightness(MysteryGiftAnimationManager *animMan);

void SetBottomScreenBlendBrightness(MysteryGiftAnimationManager *animMan);

void SetBothScreensBlendBrightness(MysteryGiftAnimationManager *animMan);

void MakeBlackTransparent(void);

BOOL FadeBothScreensBlendBrightness(MysteryGiftAnimationManager *animMan, enum MysteryGiftAnimBrightnessFadeDirection direction, s8 speed);

BOOL FadeTopScreenBlendBrightness(MysteryGiftAnimationManager *animMan, enum MysteryGiftAnimBrightnessFadeDirection direction, s8 speed);

void SetupTopScreenParticlesAnimation(MysteryGiftAnimationManager *animMan);

void RunMysteryGiftAnimationFrame(SysTask *sysTask, MysteryGiftAnimationManager *animMan);

BOOL MysteryGiftApp_Main(ApplicationManager *appMan, enum MysteryGiftAppState *state);

ApplicationManager *MysteryGiftApp_GetApplicationManager(void);

void MysteryGiftApp_SetApplicationManager(ApplicationManager *param0);

extern const ApplicationManagerTemplate gWonderCardsAppTemplate;

int MysteryGiftApp_Exit(ApplicationManager *appMan, int *unused);

void ov97_02230224(MysteryGiftAppData *param0);

void ov97_02230280(int param0);

void ov97_022302D4(void);

void UpdateLocalWirelessDistributionState(MysteryGiftAppData *appData);

extern const ApplicationManagerTemplate gMysteryGiftAppTemplate;
