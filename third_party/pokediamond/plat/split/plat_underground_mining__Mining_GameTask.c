#include "pch/global_pch.h"
#include "underground/mining.h"

#include <nitro.h>
#include <string.h>

#include "constants/field/map.h"
#include "constants/field/map_matrix.h"
#include "constants/field_base_tiles.h"
#include "generated/trainer_score_events.h"
#include "generated/traps.h"

#include "field/field_system.h"
#include "field/field_system_sub2_t.h"
#include "overlay005/hblank_system.h"
#include "underground/manager.h"
#include "underground/menus.h"
#include "underground/player.h"
#include "underground/secret_bases.h"
#include "underground/spheres.h"
#include "underground/text_printer.h"
#include "underground/top_screen.h"
#include "underground/traps.h"

#include "bg_window.h"
#include "brightness_controller.h"
#include "char_transfer.h"
#include "comm_player_manager.h"
#include "communication_information.h"
#include "communication_system.h"
#include "coordinates.h"
#include "field_system.h"
#include "field_task.h"
#include "game_records.h"
#include "graphics.h"
#include "gx_layers.h"
#include "heap.h"
#include "journal.h"
#include "map_matrix.h"
#include "math_util.h"
#include "menu.h"
#include "narc.h"
#include "network_icon.h"
#include "pltt_transfer.h"
#include "pokedex.h"
#include "render_oam.h"
#include "render_window.h"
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
#include "sys_task.h"
#include "sys_task_manager.h"
#include "system.h"
#include "system_flags.h"
#include "system_vars.h"
#include "terrain_collision_manager.h"
#include "text.h"
#include "trainer_info.h"
#include "tv_segment.h"
#include "underground.h"
#include "vars_flags.h"
#include "vram_transfer.h"

#include "res/graphics/mining/animations/animations.naix"
#include "res/graphics/mining/interface/interface.naix"
#include "res/graphics/mining/objects/objects.naix"
#include "res/graphics/trap_effects/trap_effects.naix"

void UndergroundTextPrinter_SetBackgroundDP(UndergroundTextPrinter *textPrinter, BgConfig *bgConfig);

#include "res/text/bank/underground_common.h"

#define MAX_BURIED_OBJECTS 8
#define MAX_BURIED_ITEMS   4

#define INITIAL_WALL_INTEGRITY 196

#define MINING_GAME_WIDTH  13
#define MINING_GAME_HEIGHT 10

#define MINING_BASE_TILE_SCROLLING_MESSAGE_BOX (512 - SCROLLING_MESSAGE_BOX_TILE_COUNT)
#define MINING_BASE_TILE_MESSAGE_WINDOW        (MINING_BASE_TILE_SCROLLING_MESSAGE_BOX - 73 - MESSAGE_WINDOW_TILE_COUNT)

#define MINING_BASE_TILE_HAMMER_BUTTON_UNPRESSED  18
#define MINING_BASE_TILE_HAMMER_BUTTON_TRANSITION 24
#define MINING_BASE_TILE_HAMMER_BUTTON_PRESSED    30

#define MINING_BASE_TILE_PICKAXE_BUTTON_UNPRESSED  36
#define MINING_BASE_TILE_PICKAXE_BUTTON_TRANSITION 42
#define MINING_BASE_TILE_PICKAXE_BUTTON_PRESSED    48

#define MINING_BASE_TILE_CRACK_ROW_1 11
#define MINING_BASE_TILE_CRACK_ROW_2 65
#define MINING_BASE_TILE_CRACK_ROW_3 119
#define MINING_BASE_TILE_CRACK_ROW_4 173

#define CRACK_START_TILEMAP_INDEX_ROW_1 25
#define CRACK_START_TILEMAP_INDEX_ROW_2 57
#define CRACK_START_TILEMAP_INDEX_ROW_3 89
#define CRACK_START_TILEMAP_INDEX_ROW_4 121

#define ITEM_SHINE_ANIM_FRAME_DELAY 0xFE
#define ITEM_SHINE_ANIM_END         0xFF

#define BUTTON_ROW_GAP_LENGTH 54

#define SIDEBAR_TOUCH_START 2

#define DIRT_TILES_OFFSET 1
#define DIRT_TILES_W      16
#define DIRT_TILES_H      2
#define DIRT_TILES_COUNT  (DIRT_TILES_W * DIRT_TILES_H)

enum MiningButton {
    MINING_BUTTON_HAMMER = 0,
    MINING_BUTTON_PICKAXE,
};

enum MiningAnimation {
    MINING_ANIM_PICKAXE_SWING = 0,
    MINING_ANIM_HAMMER_SWING,
    MINING_ANIM_HIT_ROCK_IMPACT,
    MINING_ANIM_PICKAXE_IMPACT,
    MINING_ANIM_HAMMER_IMPACT,
    MINING_ANIM_ITEM_HIT_SPARKLE,
    MINING_ANIM_HAMMER_BUTTON_PRESSED,
    MINING_ANIM_PICKAXE_BUTTON_PRESSED,
    MINING_ANIM_ITEM_DUG_UP_SPARKLES_1,
    MINING_ANIM_ITEM_DUG_UP_SPARKLES_2,
    MINING_ANIM_ITEM_DUG_UP_SPARKLES_3,
};

enum MiningSprite {
    MINING_SPRITE_TOOL = 0,
    MINING_SPRITE_CRACK_END,
    MINING_SPRITE_BUTTON_PRESS_EFFECT,
    MINING_SPRITE_IMPACT,
    MINING_SPRITE_ITEM_HIT_SPARKLE,
    MINING_SPRITE_ITEM_DUG_UP_SPARKLES_1,
    MINING_SPRITE_ITEM_DUG_UP_SPARKLES_2,
    MINING_SPRITE_ITEM_DUG_UP_SPARKLES_3,
    MINING_SPRITE_COUNT,
};

enum MiningGameState {
    MINING_STATE_INIT = 0,
    MINING_STATE_FADE_OUT_START,
    MINING_STATE_WAIT_FOR_FADE_OUT_START,
    MINING_STATE_DESTROY_NETWORK_ICON,
    MINING_STATE_INIT_GAME,
    MINING_STATE_INIT_GRAPHICS,
    MINING_STATE_FADE_IN_START,
    MINING_STATE_WAIT_FOR_FADE_IN_START,
    MINING_STATE_WAIT,
    MINING_STATE_PRINT_MESSAGE,
    MINING_STATE_WAIT_2,
    MINING_STATE_PRINT_TUTORIAL,
    MINING_STATE_WAIT_FOR_TUTORIAL,
    MINING_STATE_MAIN,
    MINING_STATE_EVERYTHING_DUG,
    MINING_STATE_WAIT_FOR_TEXT,
    MINING_STATE_PRINT_DUG_UP_ITEM,
    MINING_STATE_PROCESS_DUG_UP_ITEM,
    MINING_STATE_FADE_OUT_END,
    MINING_STATE_FREE,
    MINING_STATE_FADE_IN_END,
    MINING_STATE_END,
    MINING_STATE_COLLAPSE_SHAKE,
    MINING_STATE_COLLAPSE_FADE_OUT,
    MINING_STATE_COLLAPSE_WAIT_FOR_FADE,
    MINING_STATE_CHANGE_BRIGHTNESS,
    MINING_STATE_PRINT_COLLAPSE_MESSAGE,
    MINING_STATE_UNUSED_27,
};

typedef struct MiningButtonRectangle {
    u8 startX;
    u8 startY;
    u8 endX;
    u8 endY;
} MiningButtonRectangle;

typedef struct MiningSpotRadarResult {
    u16 x;
    u16 z;
    u8 netID; // also stores normal radar index in high bits
} MiningSpotRadarResult;

typedef struct MiningGameContext {
    int state;
    u8 padding[4];
    int timer;
    int itemCount;
    FieldSystem *fieldSystem;
    int soundEffectTimer;
    void *nclrBuffers[MAX_BURIED_ITEMS];
    NNSG2dPaletteData *buriedItemPalettes[MAX_BURIED_ITEMS];
    int itemShineAnimIndices[MAX_BURIED_ITEMS];
    int sizeOfCurrentSphere;
    int textTimer;
    u8 dugUpAllItems;
} MiningGameContext;

typedef struct MiningSpot {
    u16 x;
    u16 z;
    u8 alwaysFF;
    u8 saveDataIndex;
} MiningSpot;

typedef struct MiningObject {
    void *shape;
    u16 oddTIDWeight;
    u16 evenTIDWeight;
    u16 oddTIDNatDexWeight;
    u16 evenTIDNatDexWeight;
    u8 width;
    u8 height;
    u8 itemID;
    u16 spriteNARCIndex;
    u16 paletteNARCIndex;
} MiningObject;

typedef struct BuriedObject {
    MiningObject *miningObject;
    u8 itemID;
    u8 x;
    u8 y;
    u8 unused;
    u8 isDugUp;
} BuriedObject;

typedef struct TreasureRadarContext {
    MiningSpotRadarResult results[MAX_MINING_SPOTS];
    u8 index;
    u16 timer;
} TreasureRadarContext;

typedef struct MiningEnv {
    FieldSystem *fieldSystem;
    BgConfig *bgConfig;
    MATHRandContext32 rand;
    SpriteList *spriteList;
    G2dRenderer g2DRenderer;
    SpriteResourceCollection *spriteResourceCollection[MAX_SPRITE_RESOURCE_GEN4];
    SpriteResource *spriteResources[MAX_SPRITE_RESOURCE_GEN4 * 2];
    u8 padding[36];
    SpriteResourcesHeader resourceData[2];
    Sprite *sprites[MINING_SPRITE_COUNT];
    MiningSpot miningSpots[MAX_MINING_SPOTS];
    Menu *confirmStartMiningMenu;
    MiningSpot *currentUsedMiningSpots[MAX_CONNECTED_PLAYERS];
    u8 isPlayerMining[MAX_CONNECTED_PLAYERS];
    BuriedObject buriedObjects[MAX_BURIED_OBJECTS];
    u8 treasureRadarIndex[MAX_CONNECTED_PLAYERS];
    SysTask *treasureRadarTask;
    SysTask *confirmStartMiningTask;
    SysTask *miningGameTask;
    TreasureRadarContext *treasureRadarContext;
    MiningSpotRadarResult normalRadarResults[MAX_NORMAL_RADAR_BLIPS];
    u8 normalRadarTimer[MAX_CONNECTED_PLAYERS];
    u8 padding2[4];
    u8 miningMessagesQueued[MAX_CONNECTED_PLAYERS];
    u8 linkTouchX[MAX_CONNECTED_PLAYERS];
    u8 linkTouchY[MAX_CONNECTED_PLAYERS];
    u8 buriedObjectGrid[MINING_GAME_HEIGHT][MINING_GAME_WIDTH];
    u8 dirtLayers[MINING_GAME_HEIGHT][MINING_GAME_WIDTH];
    int printerID;
    u8 pickaxeSelected;
    u8 sidebarTouchState;
    u8 buttonSelected;
    u8 wallIntegrity;
    u8 shakeTimer;
    s8 screenShakeX;
    s8 screenShakeY;
    u8 spriteResourceIndex;
    u8 spawnedTrapIndex;
} MiningEnv;

typedef struct MiningLinkInput {
    u8 touchX;
    u8 touchY;
} MiningLinkInput;

typedef struct MiningLinkInputWithNetID {
    u8 netID;
    u8 touchX;
    u8 touchY;
} MiningLinkInputWithNetID;

void Mining_DrawWallCrack(BgConfig *bgConfig);
void Mining_SpawnMiningSpotsAndTraps(MATHRandContext16 *rand, int unused);
MiningSpot *Mining_FindEmptyMiningSpotSlot(void);
MiningSpot *Mining_GetMiningSpotAtCoordinates(u16 x, u16 z);
void Mining_ConfirmStartMiningTask(SysTask *sysTask, void *unused);
void Mining_StartGameTask(FieldSystem *fieldSystem);
void Mining_GenerateGameLayout(BgConfig *bgConfig, int unused, MiningGameContext *ctx);
void Mining_DrawBuriedObjects(int buriedObjectCount, BgConfig *bgConfig, int unused, MiningGameContext *ctx);
void Mining_RandomizeDirtLayers(BgConfig *bgConfig);
void Mining_DrawDirt(BgConfig *bgConfig);
BOOL Mining_MainGameLoop(MiningGameContext *ctx);
void Mining_InitButtons(BgConfig *bgConfig);
BOOL Mining_PrintNextDugUpItem(MiningGameContext *ctx);
BOOL Mining_ProcessNextDugUpItem(MiningGameContext *ctx);
void Mining_InitSpriteResources(void);
void Mining_InitSprites(void);
void Mining_InitCharPlttTransferBuffers(void);
void Mining_VBlankCallback(void *data);
void Mining_SendTreasureRadarResults(void);
MiningSpot *Mining_AddNewMiningSpot(int x, int z);
void Mining_DrawUncoveredItemShines(MiningGameContext *ctx);
void Mining_QueueScreenShake(BgConfig *bgConfig);
void Mining_SendNormalRadarResults(void);
void Mining_LoadSavedMiningSpots(void);

extern MiningEnv *sMiningEnv;

extern u8 sRareBoneShape[6][3];

extern u8 sRareBoneShape90deg[3][6];

extern u8 sRockTShape[2][3];

extern u8 sRockTShape90deg[3][2];

extern u8 sRockTShape180deg[2][3];

extern u8 sRockTShape270deg[3][2];

extern u8 sRockZShape[2][3];

extern u8 sRockZShape90deg[3][2];

extern u8 sRockSShape[2][3];

extern u8 sRockSShape90deg[3][2];

extern u8 sHelixFossilShape[4][4];

extern u8 sHelixFossilShape90deg[4][4];

extern u8 sThunderstoneShape[3][3];

extern u8 sOldAmberShape[4][4];

extern u8 sOldAmberShape90deg[4][4];

extern u8 sDomeFossilShape[4][5];

extern u8 sWaterStoneShape[3][3];

extern u8 sMoonStoneShape[2][4];

extern u8 sMoonStoneShape90deg[4][2];

extern u8 sClawFossilShape[5][4];

extern u8 sClawFossilShape90deg[4][5];

extern u8 sClawFossilShape180deg[5][4];

extern u8 sClawFossilShape270deg[4][5];

extern u8 sSunStoneShape[3][3];

extern u8 sStarPieceReviveShape[3][3];

extern u8 sLeafStoneShape90deg[3][4];

extern u8 sLeafStoneShape[4][3];

extern u8 sRootFossilShape[5][5];

extern u8 sRootFossilShape90deg[5][5];

extern u8 sRootFossilShape180deg[5][5];

extern u8 sRootFossilShape270deg[5][5];

extern u8 sRedShardShape[3][3];
extern u8 sBlueShardShape[3][3];
extern u8 sYellowShardShape[3][4];
extern u8 sGreenShardShape[3][4];

extern u8 sHeartScaleShape[2][2];

extern u8 sArmorFossilShape[4][5];

extern u8 sSkullFossilShape[4][4];

extern u8 sLightClayShape[4][4];

extern u8 sIcyRockShape[4][4];

extern u8 sHeatRockShape[3][4];

extern u8 sSmoothRockShape[4][4];

extern u8 sDampRockShape[3][4];

extern MiningObject sMiningObjects[85];

extern const WindowTemplate sYesNoWindowTemplate;


void Mining_FreeGameResources(MiningGameContext *ctx);

void Mining_GameTask(SysTask *sysTask, void *data)
{
    MiningGameContext *ctx = data;
    FieldSystem *fieldSystem = ctx->fieldSystem;

    switch (ctx->state) {
    case MINING_STATE_INIT:
        SecretBases_SetEntranceGraphicsEnabled(FALSE);
        Spheres_DisableBuriedSphereSparkles();
        CommPlayerMan_Disable();
        SecretBases_DisableBaseEntranceGraphics();
        ctx->state++;
        break;
    case MINING_STATE_FADE_OUT_START:
        UndergroundTopScreen_EndTask(fieldSystem->ugTopScreenCtx);
        StartScreenFade(FADE_SUB_THEN_MAIN, FADE_TYPE_CIRCLE_OUT, FADE_TYPE_TOP_HALF_CIRCLE_OUT, COLOR_BLACK, 6, 1, HEAP_ID_FIELD1);
        ctx->state++;
        break;
    case MINING_STATE_WAIT_FOR_FADE_OUT_START:
        if (IsScreenFadeDone()) {
            if (fieldSystem->ugTopScreenCtx == NULL) {
                FieldSystem_FlagNotRunningFieldMap(fieldSystem);
                ctx->state++;
            }
        }
        break;
    case MINING_STATE_DESTROY_NETWORK_ICON:
        if (!FieldSystem_HasParentProcess(fieldSystem)) {
            NetworkIcon_Destroy();
            ctx->state++;
        }
        break;
    case MINING_STATE_INIT_GAME:
        Mining_InitGame(ctx);
        ctx->state++;
        break;
    case MINING_STATE_INIT_GRAPHICS:
        Mining_InitGraphics();
        ctx->state++;
        break;
    case MINING_STATE_FADE_IN_START:
        NetworkIcon_Init();
        StartScreenFade(FADE_MAIN_ONLY, FADE_TYPE_CIRCLE_IN, FADE_TYPE_CIRCLE_IN, COLOR_BLACK, 6, 1, HEAP_ID_MINING);
        GXLayers_EngineAToggleLayers(GX_PLANEMASK_BG0, TRUE);
        GXLayers_EngineAToggleLayers(GX_PLANEMASK_BG1, TRUE);
        GXLayers_EngineAToggleLayers(GX_PLANEMASK_BG2, TRUE);
        GXLayers_EngineAToggleLayers(GX_PLANEMASK_BG3, TRUE);
        ctx->state++;
        break;
    case MINING_STATE_WAIT_FOR_FADE_IN_START:
        if (IsScreenFadeDone()) {
            ctx->timer = 0;
            Sound_PlayEffect(SEQ_SE_DP_UG_006_sseq); // Platinum: SEQ_SE_PL_UG_006
            ctx->state = MINING_STATE_WAIT;
        }
        break;
    case MINING_STATE_WAIT:
        ctx->timer++;

        if (ctx->timer > 20) {
            ctx->state = MINING_STATE_PRINT_MESSAGE;
        }
        break;
    case MINING_STATE_PRINT_MESSAGE:
        UndergroundTextPrinter_SetSingleDigitNumber(UndergroundMan_GetCommonTextPrinter(), 0, ctx->itemCount);
        sMiningEnv->printerID = UndergroundTextPrinter_PrintTextInstant(UndergroundMan_GetCommonTextPrinter(), UndergroundCommon_Text_SomethingPingedInWall, FALSE, NULL);
        ctx->timer = 0;
        ctx->state++;
        break;
    case MINING_STATE_WAIT_2:
        ctx->timer++;

        if (ctx->timer > 80) {
            Underground *underground = SaveData_GetUnderground(FieldSystem_GetSaveData(sMiningEnv->fieldSystem));

            UndergroundTextPrinter_EraseMessageBoxWindow(UndergroundMan_GetCommonTextPrinter());

            if (Underground_HasPlayerNeverMined(underground)) {
                ctx->state++;
            } else {
                ctx->state = MINING_STATE_MAIN;
            }
        }
        break;
    case MINING_STATE_PRINT_TUTORIAL:
        sMiningEnv->printerID = UndergroundTextPrinter_PrintText(UndergroundMan_GetCommonTextPrinter(), UndergroundCommon_Text_MiningTutorial, FALSE, NULL);
        ctx->timer = 0;
        ctx->state++;
        break;
    case MINING_STATE_WAIT_FOR_TUTORIAL:
        if (!Text_IsPrinterActive(sMiningEnv->printerID)) {
            if (gSystem.touchPressed || JOY_NEW(PAD_BUTTON_A)) {
                UndergroundTextPrinter_EraseMessageBoxWindow(UndergroundMan_GetCommonTextPrinter());
                ctx->state++;
            }
        }
        break;
    case MINING_STATE_MAIN:
        Mining_MainGameLoop(ctx);
        Mining_QueueScreenShake(sMiningEnv->bgConfig);
        Mining_DrawUncoveredItemShines(ctx);
        SpriteList_Update(sMiningEnv->spriteList);
        break;
    case MINING_STATE_EVERYTHING_DUG:
        Mining_DrawUncoveredItemShines(ctx);
        SpriteList_Update(sMiningEnv->spriteList);

        ctx->timer--;

        if (ctx->timer == 0) {
            sMiningEnv->printerID = UndergroundTextPrinter_PrintText(UndergroundMan_GetCommonTextPrinter(), UndergroundCommon_Text_EverythingDugUp, FALSE, NULL);
            Sound_PlayEffect(SEQ_SE_DP_PIRORIRO2_sseq);
            ctx->textTimer = 60;
            ctx->state = MINING_STATE_WAIT_FOR_TEXT;
        }
        break;
    case MINING_STATE_WAIT_FOR_TEXT:
        SpriteList_Update(sMiningEnv->spriteList);

        if (!Text_IsPrinterActive(sMiningEnv->printerID)) {
            ctx->textTimer--;

            if (gSystem.touchPressed || JOY_NEW(PAD_BUTTON_A) || ctx->textTimer == 0) {
                UndergroundTextPrinter_EraseMessageBoxWindow(UndergroundMan_GetCommonTextPrinter());
                ctx->state = MINING_STATE_PRINT_DUG_UP_ITEM;
            }
        }
        break;
    case MINING_STATE_PRINT_DUG_UP_ITEM:
        SpriteList_Update(sMiningEnv->spriteList);

        if (Mining_PrintNextDugUpItem(ctx)) {
            ctx->state = MINING_STATE_PROCESS_DUG_UP_ITEM;
        } else {
            ctx->state = MINING_STATE_FADE_OUT_END;
        }
        break;
    case MINING_STATE_PROCESS_DUG_UP_ITEM:
        SpriteList_Update(sMiningEnv->spriteList);

        if (!Text_IsPrinterActive(sMiningEnv->printerID)) {
            if (gSystem.touchPressed || JOY_NEW(PAD_BUTTON_A)) {
                if (Mining_ProcessNextDugUpItem(ctx)) {
                    ctx->textTimer = 60;
                    ctx->state = MINING_STATE_WAIT_FOR_TEXT;
                } else {
                    ctx->state = MINING_STATE_PRINT_DUG_UP_ITEM;
                }
            }
        }
        break;
    case MINING_STATE_FADE_OUT_END:
        SpriteList_Update(sMiningEnv->spriteList);
        UndergroundTextPrinter_EraseMessageBoxWindow(UndergroundMan_GetCommonTextPrinter());
        StartScreenFade(FADE_MAIN_ONLY, FADE_TYPE_CIRCLE_OUT, FADE_TYPE_CIRCLE_OUT, COLOR_BLACK, 6, 1, HEAP_ID_MINING);
        ctx->state++;
        break;
    case MINING_STATE_FREE:
        SpriteList_Update(sMiningEnv->spriteList);

        if (IsScreenFadeDone()) {
            NetworkIcon_Destroy();
            Mining_FreeGameResources(ctx);
            FieldSystem_StartFieldMap(fieldSystem);
            ctx->state++;
        }
        break;
    case MINING_STATE_FADE_IN_END:
        if (FieldSystem_IsRunningFieldMap(fieldSystem)) {
            fieldSystem->ugTopScreenCtx = UndergroundTopScreen_StartTask(fieldSystem);
            NetworkIcon_Init();
            CommPlayerMan_PauseFieldSystem();
            HBlankSystem_Stop(ctx->fieldSystem->unk_04->hBlankSystem);
            StartScreenFade(FADE_MAIN_THEN_SUB, FADE_TYPE_CIRCLE_IN, FADE_TYPE_TOP_HALF_CIRCLE_IN, COLOR_BLACK, 6, 1, HEAP_ID_FIELD1);
            ctx->state++;
            break;
        }
        break;
    case MINING_STATE_END:
        ResetScreenMasterBrightness(DS_SCREEN_MAIN);

        if (IsScreenFadeDone()) {
            HBlankSystem_Stop(ctx->fieldSystem->unk_04->hBlankSystem);
            HBlankSystem_Start(ctx->fieldSystem->unk_04->hBlankSystem);

            Graphics_LoadPalette(NARC_INDEX_DATA__UG_TRAP, text_window_NCLR, PAL_LOAD_MAIN_BG, PLTT_OFFSET(10), PALETTE_SIZE_BYTES * 4, HEAP_ID_FIELD1);
            LoadStandardWindowGraphics(ctx->fieldSystem->bgConfig, BG_LAYER_MAIN_3, BASE_TILE_STANDARD_WINDOW_FRAME, 11, STANDARD_WINDOW_UNDERGROUND, HEAP_ID_FIELD1);
            CommPlayerMan_Restart();

            SecretBases_EnableBaseEntranceGraphics();
            Spheres_EnableBuriedSphereSparkles();

            CommSys_SendDataFixedSize(67, &ctx->dugUpAllItems);
            CommPlayerMan_ResumeFieldSystem();

            sMiningEnv->miningGameTask = NULL;

            Heap_Free(ctx);
            SysTask_Done(sysTask);

            SecretBases_SetEntranceGraphicsEnabled(TRUE);
        }
        break;
    case MINING_STATE_COLLAPSE_SHAKE:
        sMiningEnv->shakeTimer = 1;
        ctx->timer--;

        if (ctx->timer == 0) {
            sMiningEnv->shakeTimer = 100;
            ctx->state = MINING_STATE_COLLAPSE_FADE_OUT;
        }

        Mining_QueueScreenShake(sMiningEnv->bgConfig);
        SpriteList_Update(sMiningEnv->spriteList);
        break;
    case MINING_STATE_COLLAPSE_FADE_OUT:
        SpriteList_Update(sMiningEnv->spriteList);
        StartScreenFade(FADE_MAIN_ONLY, FADE_TYPE_DOWNWARD_OUT, FADE_TYPE_DOWNWARD_OUT, COLOR_BLACK, 15, 1, HEAP_ID_MINING);
        Sound_PlayEffect(SEQ_SE_DP_UG_001_sseq);
        ctx->state = MINING_STATE_COLLAPSE_WAIT_FOR_FADE;
        break;
    case MINING_STATE_COLLAPSE_WAIT_FOR_FADE:
        if (IsScreenFadeDone()) {
            for (int i = 0; i < MINING_SPRITE_COUNT; i++) {
                Sprite_SetDrawFlag(sMiningEnv->sprites[i], FALSE);
            }

            ctx->state = MINING_STATE_CHANGE_BRIGHTNESS;
        } else {
            SpriteList_Update(sMiningEnv->spriteList);
        }

        break;
    case MINING_STATE_CHANGE_BRIGHTNESS:
        BrightnessController_StartTransition(1, -16, -16, GX_BLEND_PLANEMASK_BG0 | GX_BLEND_PLANEMASK_BG1 | GX_BLEND_PLANEMASK_BG2, BRIGHTNESS_MAIN_SCREEN);
        ctx->state = MINING_STATE_PRINT_COLLAPSE_MESSAGE;
        break;
    case MINING_STATE_PRINT_COLLAPSE_MESSAGE:
        ResetVisibleHardwareWindows(DS_SCREEN_MAIN);
        ResetScreenMasterBrightness(DS_SCREEN_MAIN);
        sMiningEnv->printerID = UndergroundTextPrinter_PrintText(UndergroundMan_GetCommonTextPrinter(), UndergroundCommon_Text_WallCollapsed, FALSE, NULL);
        ctx->textTimer = 60;
        ctx->state = MINING_STATE_WAIT_FOR_TEXT;
        break;
    case MINING_STATE_UNUSED_27:
        if (!Text_IsPrinterActive(sMiningEnv->printerID)) {
            if (gSystem.touchPressed || JOY_NEW(PAD_BUTTON_A)) {
                UndergroundTextPrinter_EraseMessageBoxWindow(UndergroundMan_GetCommonTextPrinter());
                ctx->state = MINING_STATE_FREE;
            }
        }
        break;
    }
}
