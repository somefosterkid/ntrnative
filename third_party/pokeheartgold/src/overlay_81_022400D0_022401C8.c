#include "global.h"
#include "overlay_81_battle_factory_app.h"
#include "pm_string.h"
#include "save.h"
#include "pokemon_types_def.h"
#include "sprite.h"
#include "overlay_41_sprite_resource_collection.h"
#include "overlay_74_main_menu_util.h"
#include "bg_window.h"
#include "options.h"
#include "palette.h"
#include "pokemon_summary_app.h"
#include "gf_gfx_planes.h"
#include "overlay_manager.h"
#include "pokepic.h"
#include "msgdata.h"
#include "list_menu_items.h"
#include "list_menu_2d.h"

struct OverlayManager;

struct OverlayManagerTemplate;

struct BattleFactoryApp;

struct BgConfig;

struct G3DPipelineBuffers;

struct ListMenu2D;

struct ListMenu2DTemplate;

struct MsgData;

struct PaletteData;

struct Pokepic;

struct PokepicManager;

struct PokepicShadow;

struct PokepicTemplate;

struct PokepicDrawParam;

struct SpriteAnimFrame;

struct ListMenuItem;

struct MessageFormat;

struct Window;

typedef BOOL (*OverlayFunc)(OverlayManager *appMan, int *state);

typedef struct SpriteAnimFrame {
    s8 spriteFrame;
    u8 frameDelay;
    s8 xOffset;
    s8 yOffset;
} SpriteAnimFrame;

typedef void(PokemonSpriteCallback)(Pokepic *, PokepicDrawParam *);

void PokepicManager_HandleLoadImgAndOrPltt(struct PokepicManager *monSpriteMan);

void DoScheduledBgGpuUpdates(BgConfig *bgConfig);

void PaletteData_PushTransparentBuffers(PaletteData *paletteData);

void OamManager_ApplyAndResetBuffers(void);

typedef struct G3DPipelineBuffers G3DPipelineBuffers;

void GF_RunVramTransferTasks(void);

enum BattleFactoryAppState {
    STATE_FADE_IN_APP = 0,
    STATE_SETUP_APP_STRINGS,
    STATE_MON_SUMMARY,
    STATE_SELECT_INITIAL_PARTY,
    STATE_CONFIRM_PARTY_SELECTION,
    STATE_RETURN_TO_INITIAL_PARTY_SELECT,
    STATE_SELECT_MON_TO_EXCHANGE,
    STATE_CANCEL_TRADE_FROM_EXCHANGE_SELECT,
    STATE_SELECT_MON_TO_RECEIVE,
    STATE_CANCEL_TRADE_FROM_RECEIVE_SELECT,
    STATE_CHANGE_EXCHANGE_TO_RECEIVE_SELECT,
    STATE_SEND_TRADE_RESULT_COMM_MESSAGE,
    STATE_SYNC_BEFORE_EXIT,
    STATE_FADE_OUT_APP,
    STATE_SHOW_TRADE_OCCURRED_MESSAGE,
};

void ChangeState(BattleFactoryApp *app, int *state, enum BattleFactoryAppState newState);

void UpdateBackgroundPalette(BattleFactoryApp *app, enum GFBgLayer bgLayer, u8 palette, u8 width, u8 height);

void LoadMonSelectionBackground(BattleFactoryApp *app, enum GFBgLayer bgLayer);

void LoadAppStartupBackground(BattleFactoryApp *app, enum GFBgLayer bgLayer);

void LoadConveyorBackground(BattleFactoryApp *app, enum GFBgLayer bgLayer);

void LoadWheelBackground(BattleFactoryApp *app, enum GFBgLayer bgLayer);

void LoadSubScreenBackground(BattleFactoryApp *app, enum GFBgLayer bgLayer);

void ReloadMonSelectionBackground(BattleFactoryApp *app, enum GFBgLayer bgLayer);

void ReloadNoScreensBackground(BattleFactoryApp *app, enum GFBgLayer bgLayer);

void LoadSelectionConfirmBackground(BattleFactoryApp *app, enum GFBgLayer bgLayer);

void ov81_022401C8(void *data);

void ov81_022401C8(void *data) {
    BattleFactoryApp *app = data;

    if (app->monSummaryAppMan != NULL) {
        return;
    }

    PokepicManager_HandleLoadImgAndOrPltt(app->monSpriteMan);

    if (app->plttData != NULL) {
        PaletteData_PushTransparentBuffers(app->plttData);
    }

    DoScheduledBgGpuUpdates(app->bgConfig);
    GF_RunVramTransferTasks();
    OamManager_ApplyAndResetBuffers();

    OS_SetIrqCheckFlag(OS_IE_V_BLANK);
}
