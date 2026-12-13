#include "battle_anim/script_funcs_stat_change.h"

#include <nitro.h>

#include "constants/battle.h"
#include "constants/battle/battle_anim.h"
#include "constants/graphics.h"

#include "battle_anim/battle_anim_system.h"
#include "battle_anim/battle_anim_util.h"

#include "bg_window.h"
#include "graphics.h"
#include "palette.h"
#include "sprite_system.h"
#include "sys_task_manager.h"
#include "dpcall/GfGfxLoader_LoadScrnData.h"

// -------------------------------------------------------------------
// Stat Change
// -------------------------------------------------------------------
typedef struct StatChangeConfig {
    enum NarcID narcID;
    int memberTableIndex;
    int mode;
    s16 stepX;
    s16 stepY;
    s16 offsetX;
    s16 offsetY;
    u16 overlayAlpha;
    u16 otherAlpha;
} StatChangeConfig;

typedef struct StatChangeContext {
    StatChangeConfig config;
    BattleAnimScriptFuncCommon common;
    ManagedSprite *attackerSprite;
    ManagedSprite *attackerSprite2;
    ManagedSprite *attackerPartnerSprite;
    u8 timer;
} StatChangeContext;

enum StatChangeState {
    STAT_CHANGE_STATE_LOAD_BG = 0,
    STAT_CHANGE_STATE_SET_BLENDING,
    STAT_CHANGE_STATE_SCROLL,
    STAT_CHANGE_STATE_FADE_OUT
};

#define STAT_CHANGE_DEFAULT_BG_PRIORITY    2
#define STAT_CHANGE_OVERLAY_MOVE_FRAMES    20
#define STAT_CHANGE_OVERLAY_TARGET_ALPHA   0
#define STAT_CHANGE_OTHER_TARGET_ALPHA     16
#define STAT_CHANGE_STEP_X                 0
#define STAT_CHANGE_STEP_Y                 3
#define STAT_CHANGE_OVERLAY_START_ALPHA    12
#define STAT_CHANGE_OTHER_START_ALPHA      4
#define STAT_CHANGE_VAR_MEMBER_TABLE_INDEX 0
#define STAT_CHANGE_VAR_MODE               1

enum {
    STAT_CHANGE_MEMBER_TILES,
    STAT_CHANGE_MEMBER_PALETTE,
    STAT_CHANGE_MEMBER_TILEMAP,
    STAT_CHANGE_MEMBER_UNKNOWN,
    STAT_CHANGE_MEMBER_COUNT,
};

extern const int sStatChangeNarcMemberTable[4][STAT_CHANGE_MEMBER_COUNT];

void StatChangeConfig_SetStepSize(StatChangeConfig *config, s16 stepX, s16 stepY);

void StatChangeConfig_SetInitAlpha(StatChangeConfig *config, u16 overlayAlpha, u16 otherAlpha);

void StatChangeContext_LoadBg(StatChangeContext *ctx, enum BgLayer bgLayer)
{
    enum HeapID heapID = BattleAnimSystem_GetHeapID(ctx->common.battleAnimSys);
    int bgPriority = BattleAnimSystem_GetBgPriority(ctx->common.battleAnimSys, BATTLE_ANIM_BG_POKEMON);

    Bg_SetPriority(bgLayer, bgPriority);
    Graphics_LoadTilesToBgLayer(
        ctx->config.narcID,
        sStatChangeNarcMemberTable[ctx->config.memberTableIndex][STAT_CHANGE_MEMBER_TILES],
        ctx->common.bgConfig,
        bgLayer,
        0,
        0,
        TRUE,
        heapID);
    PaletteData_LoadBufferFromFileStart(
        ctx->common.paletteData,
        ctx->config.narcID,
        sStatChangeNarcMemberTable[ctx->config.memberTableIndex][STAT_CHANGE_MEMBER_PALETTE],
        heapID,
        PLTTBUF_MAIN_BG,
        PALETTE_SIZE_BYTES,
        PLTT_DEST(BATTLE_BG_PALETTE_MON_SPRITE));
    Bg_ClearTilemap(ctx->common.bgConfig, bgLayer);
    GfGfxLoader_LoadScrnData(
        ctx->config.narcID,
        sStatChangeNarcMemberTable[ctx->config.memberTableIndex][STAT_CHANGE_MEMBER_TILEMAP],
        ctx->common.bgConfig,
        bgLayer,
        0,
        0,
        TRUE,
        heapID);
}

void BattleAnimTask_StatChange(SysTask *task, void *param);

void StatChangeConfig_Init(BattleAnimSystem *system, StatChangeConfig *config);

void BattleAnimScriptFunc_StatChangeCommon(BattleAnimSystem *system, StatChangeConfig *config);

void BattleAnimScriptFunc_StatChangeUp(BattleAnimSystem *system);

void BattleAnimScriptFunc_StatChangeDown(BattleAnimSystem *system);

void BattleAnimScriptFunc_StatChangeHeal(BattleAnimSystem *system);

void BattleAnimScriptFunc_StatChangeMetal(BattleAnimSystem *system);
