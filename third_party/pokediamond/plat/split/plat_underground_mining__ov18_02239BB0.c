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

void Mining_InitGameState(void);

void MiningEnv_Init(void *dest, FieldSystem *fieldSystem);

int MiningEnv_Size(void);

void Mining_Dummy(void);

void Mining_Dummy2(void);

void MiningEnv_Free(void);

BOOL Mining_CheckForMiningSpotInteract(int netID, CoordinatesU16 *coordinates);

BOOL Mining_CanSpawnMiningSpotOnCoordinates(FieldSystem *fieldSystem, int x, int z);

void Mining_SpawnMiningSpotsAndTraps(MATHRandContext16 *rand, int unused);

void Mining_SpawnMiningSpotNearBuriedSphere(int buriedSphereX, int buriedSphereZ, MATHRandContext16 *rand)
{
    BOOL canSpawn;
    u16 x, z;
    Underground *underground = SaveData_GetUnderground(sMiningEnv->fieldSystem->saveData);

    canSpawn = FALSE;

    for (int i = 0; i < 100; i++) {
        x = MATH_Rand16(rand, 20) + buriedSphereX - 10;
        z = MATH_Rand16(rand, 20) + buriedSphereZ - 10;

        if (Mining_CanSpawnMiningSpotOnCoordinates(sMiningEnv->fieldSystem, x, z)) {
            canSpawn = TRUE;
            break;
        }
    }

    if (canSpawn) {
        MiningSpot *miningSpot = Mining_FindEmptyMiningSpotSlot();

        if (miningSpot) {
            miningSpot = Mining_AddNewMiningSpot(x, z);
            miningSpot->saveDataIndex = Underground_TryAddMiningSpot(underground, x, z);
        }
    }
}

MiningSpot *Mining_FindEmptyMiningSpotSlot(void)
{
    for (int i = 0; i < MAX_MINING_SPOTS; i++) {
        if (sMiningEnv->miningSpots[i].x == 0xffff && sMiningEnv->miningSpots[i].z == 0xffff) {
            return &sMiningEnv->miningSpots[i];
        }
    }

    return NULL;
}

MiningSpot *Mining_AddNewMiningSpot(int x, int z)
{
    int index = -1;
    int i;
    int newOrderedValue = z * MAP_MATRIX_MAX_WIDTH * MAP_TILES_COUNT_X + x;

    for (i = 0; i < MAX_MINING_SPOTS; i++) {
        if (sMiningEnv->miningSpots[i].x != 0xffff && sMiningEnv->miningSpots[i].z != 0xffff) {
            int orderedValue = sMiningEnv->miningSpots[i].z * MAP_MATRIX_MAX_WIDTH * MAP_TILES_COUNT_X + sMiningEnv->miningSpots[i].x;

            if (newOrderedValue < orderedValue) {
                index = i;
                break;
            }
        } else {
            sMiningEnv->miningSpots[i].x = x;
            sMiningEnv->miningSpots[i].z = z;
            return &sMiningEnv->miningSpots[i];
        }
    }

    if (index != -1) {
        for (i = MAX_MINING_SPOTS - 2; i >= index; i--) {
            sMiningEnv->miningSpots[i + 1].x = sMiningEnv->miningSpots[i].x;
            sMiningEnv->miningSpots[i + 1].z = sMiningEnv->miningSpots[i].z;
            sMiningEnv->miningSpots[i + 1].saveDataIndex = sMiningEnv->miningSpots[i].saveDataIndex;
        }

        sMiningEnv->miningSpots[index].x = x;
        sMiningEnv->miningSpots[index].z = z;
    }

    return &sMiningEnv->miningSpots[index];
}

void Mining_LoadSavedMiningSpots(void)
{
    Underground *underground = SaveData_GetUnderground(sMiningEnv->fieldSystem->saveData);

    for (int i = 0; i < 255; i++) {
        int x = Underground_GetMiningSpotXCoordAtIndex(underground, i);
        int z = Underground_GetMiningSpotZCoordAtIndex(underground, i);

        if (x != 0 && z != 0) {
            MiningSpot *miningSpot = Mining_AddNewMiningSpot(x, z);
            miningSpot->saveDataIndex = i;
        }
    }
}

void Mining_SendRadarResults(void)
{
    if (CommSys_CurNetId() == 0) {
        Mining_SendNormalRadarResults();
        Mining_SendTreasureRadarResults();
    }
}

MiningSpot *Mining_GetMiningSpotAtCoordinates(u16 x, u16 z)
{
    for (int i = 0; i < MAX_MINING_SPOTS; i++) {
        if (sMiningEnv->miningSpots[i].x == x && sMiningEnv->miningSpots[i].z == z) {
            return &sMiningEnv->miningSpots[i];
        }
    }

    return NULL;
}

int Mining_GetRandomNearbyMiningSpotIndex(u16 x, u16 z)
{
    int i;
    int minZ = z - 80, maxZ = z + 80, minX = x - 80, maxX = x + 80;
    int spotsInRange = 0;

    if (UndergroundMan_AreCoordinatesInSecretBase(x, z)) {
        return -1;
    }

    // bug: won't count spots along the west edge of the map
    if (minX < UNDERGROUND_MAIN_AREA_START_Z) {
        minX = UNDERGROUND_MAIN_AREA_START_Z;
    }

    if (maxX > UNDERGROUND_MAX_X + 33) { // ?
        maxX = UNDERGROUND_MAX_X + 33;
    }

    // also wrong but has no impact on gameplay
    if (minZ < UNDERGROUND_MAIN_AREA_START_X) {
        minZ = UNDERGROUND_MAIN_AREA_START_X;
    }

    if (maxZ > UNDERGROUND_MAX_Z + 1) {
        maxZ = UNDERGROUND_MAX_Z + 1;
    }

    for (i = 0; i < MAX_MINING_SPOTS; i++) {
        if (sMiningEnv->miningSpots[i].z < minZ || sMiningEnv->miningSpots[i].z > maxZ) {
            continue;
        }

        if (sMiningEnv->miningSpots[i].x > minX && sMiningEnv->miningSpots[i].x < maxX) {
            spotsInRange++;
        }
    }

    if (spotsInRange == 0) {
        return -1;
    }

    int randNum = LCRNG_Next() % spotsInRange;
    spotsInRange = 0;

    for (i = 0; i < MAX_MINING_SPOTS; i++) {
        if (sMiningEnv->miningSpots[i].z < minZ || sMiningEnv->miningSpots[i].z > maxZ) {
            continue;
        }

        if (sMiningEnv->miningSpots[i].x > minX && sMiningEnv->miningSpots[i].x < maxX) {
            if (spotsInRange == randNum) {
                return i;
            }

            spotsInRange++;
        }
    }

    return -1;
}

void Mining_ForceEndConfirmStartMiningTask(SysTask *sysTask, void *data)
{
    if (sMiningEnv->confirmStartMiningMenu) {
        Menu_DestroyForExit(sMiningEnv->confirmStartMiningMenu, HEAP_ID_FIELD1);
    }

    sMiningEnv->confirmStartMiningMenu = NULL;
    sMiningEnv->confirmStartMiningTask = NULL;

    SysTask_Done(sysTask);
}

void Mining_ProcessMiningSpotInteract(int unused0, int unused1, void *data, void *unused3)
{
    u8 *netID = data;

    if (*netID == CommSys_CurNetId() && CommSys_IsSendingMovementData()) {
        sMiningEnv->printerID = UndergroundTextPrinter_PrintText(UndergroundMan_GetCommonTextPrinter(), UndergroundCommon_Text_WallIsBulging, FALSE, NULL);
        sMiningEnv->confirmStartMiningTask = SysTask_Start(Mining_ConfirmStartMiningTask, sMiningEnv, 0);

        UndergroundMan_SetCurrentSysTask(NULL, sMiningEnv->confirmStartMiningTask, Mining_ForceEndConfirmStartMiningTask);
        CommPlayerMan_PauseFieldSystem();
    }
}

void Mining_ConfirmStartMiningTask(SysTask *sysTask, void *unused)
{
    if (sMiningEnv->printerID != -1) {
        if (!Text_IsPrinterActive(sMiningEnv->printerID)) {
            sMiningEnv->confirmStartMiningMenu = Menu_MakeYesNoChoice(sMiningEnv->fieldSystem->bgConfig, &sYesNoWindowTemplate, BASE_TILE_STANDARD_WINDOW_FRAME, 11, HEAP_ID_FIELD1);
            sMiningEnv->printerID = -1;
        }
    } else {
        int input = Menu_ProcessInputAndHandleExit(sMiningEnv->confirmStartMiningMenu, HEAP_ID_FIELD1);

        u8 confirmResult;
        if (input == MENU_NOTHING_CHOSEN) {
            return;
        } else if (input == MENU_YES) {
            confirmResult = TRUE;
        } else {
            confirmResult = FALSE;
            CommPlayerMan_ResumeFieldSystem();
        }

        CommSys_SendDataFixedSize(65, &confirmResult);
        sMiningEnv->confirmStartMiningMenu = NULL;

        UndergroundTextPrinter_EraseMessageBoxWindow(UndergroundMan_GetCommonTextPrinter());
        SysTask_Done(sysTask);
        UndergroundMan_ClearCurrentSysTaskInfo();

        sMiningEnv->confirmStartMiningTask = NULL;
    }
}

void Mining_ProcessConfirmStartMiningResult(int netID, int unused1, void *data, void *unused3)
{
    Underground *underground = SaveData_GetUnderground(sMiningEnv->fieldSystem->saveData);
    MiningSpot *miningSpot = sMiningEnv->currentUsedMiningSpots[netID];
    u8 buffer = netID;
    u8 *confirmResult = data;

    if (*confirmResult && miningSpot) {
        if (miningSpot->alwaysFF == 0xFF) {
            CommSys_SendDataServer(66, &buffer, 1);

            miningSpot->alwaysFF = 0xFF;
            miningSpot->x = 0xffff;
            miningSpot->z = 0xffff;

            Underground_RemoveMiningSpotAtIndex(underground, miningSpot->saveDataIndex);

            sMiningEnv->isPlayerMining[netID] = TRUE;
            sMiningEnv->currentUsedMiningSpots[netID] = NULL;
        }
    } else {
        sMiningEnv->isPlayerMining[netID] = FALSE;
        sMiningEnv->currentUsedMiningSpots[netID] = NULL;
    }
}

void Mining_ProcessStartMiningConfirm(int unused0, int unused1, void *data, void *unused3)
{
    u8 *netID = data;

    if (*netID == CommSys_CurNetId()) {
        CommPlayerMan_PauseFieldSystem();
        Mining_StartGameTask(sMiningEnv->fieldSystem);
    }

    sMiningEnv->miningMessagesQueued[*netID] = TRUE;
}

void Mining_ProcessMiningGameEnd(int netID, int unused1, void *unused2, void *unused3);

void Mining_ProcessLinkInput(int netID, int unused1, void *data, void *unused3);

int CommPacketSizeOf_MiningLinkInput(void);

void Mining_ProcessLinkInputServer(int unused0, int unused1, void *data, void *unused3);

int CommPacketSizeOf_MiningLinkInputWithNetID(void);

void Mining_InitBackgrounds(BgConfig *bgConfig);

void Mining_PlayHitAnimationsAndSoundEffects(int x, int y, BOOL pickaxeSelected, BOOL hitRock, BOOL foundItem);

void Mining_InitGame(MiningGameContext *ctx);

void Mining_InitGraphics(void);

void Mining_FreeGameResources(MiningGameContext *ctx);

void Mining_GameTask(SysTask *sysTask, void *data);

void Mining_StartGameTask(FieldSystem *fieldSystem);

BOOL Mining_IsBuriedObjectSlotAvailable(void);

int Mining_AddBuriedObject(int index, int x, int y);

BOOL Mining_AreCoordinatesWithinObjectShape(MiningObject *object, int x, int y);

BOOL Mining_TryPlaceObject(int index, int x, int y);

int Mining_GetWeightOfItem(MiningObject *item);

int Mining_GetTotalItemWeight(void);

int Mining_PickItem(int randNum);

int Mining_GetTotalTypesOfRocks(void);

void Mining_GenerateGameLayout(BgConfig *bgConfig, int unused, MiningGameContext *ctx);

int Mining_DrawBuriedObject(int index, BgConfig *bgConfig, int baseTile, MiningGameContext *ctx);

extern u8 sItemShineAnimSequence[16];

void Mining_DrawUncoveredItemShines(MiningGameContext *ctx);

void Mining_DrawBuriedObjects(int buriedObjectCount, BgConfig *bgConfig, int unused, MiningGameContext *ctx);

void Mining_RandomizeDirtLayers(BgConfig *bgConfig);

void Mining_DrawDirt(BgConfig *bgConfig);

BOOL Mining_IsItemAtCoordinates(int x, int y);

BOOL Mining_IsRockAtCoordinates(int x, int y);

void Mining_RemoveDirt(int touchX, int touchY, BOOL pickaxeSelected, MiningGameContext *ctx);

void Mining_DrawButton(u16 *tilemapBuffer, MiningButtonRectangle *rect, int baseTile, int rowGapLength);

extern MiningButtonRectangle sHammerButtonRectangle;

extern MiningButtonRectangle sPickaxeButtonRectangle;

extern MiningButtonRectangle unused;

void Mining_InitButtons(BgConfig *bgConfig);

void Mining_ButtonTouchCheck(BgConfig *bgConfig, int touchX, int touchY, int sidebarTouchState);

void Mining_CalcWallCrackEndPos(VecFx32 *out);

void Mining_DrawWallCrack(BgConfig *bgConfig);

void Mining_NearbyLinksRemoveDirt(MiningGameContext *ctx);

int Mining_GenerateSizeOfMinedSphere(int itemID);

void Mining_AddItem(int itemID, int sphereSize);

BOOL Mining_IsRoomInBag(int itemID);

BOOL Mining_AreAllItemsDugUp(MiningGameContext *ctx);

BOOL Mining_PrintNextDugUpItem(MiningGameContext *ctx);

BOOL Mining_ProcessNextDugUpItem(MiningGameContext *ctx);

void Mining_QueueScreenShake(BgConfig *bgConfig);

void Mining_ShakeScreen(BgConfig *bgConfig);

BOOL Mining_MainGameLoop(MiningGameContext *ctx);

void Mining_AddSpriteResource(SpriteResource *resource);

void Mining_InitSpriteResources(void);

void Mining_InitSprites(void);

void Mining_InitCharPlttTransferBuffers(void);

void Mining_VBlankCallback(void *data);

BOOL Mining_IsMiningSpotAtCoordinates(int x, int z);

int NormalRadar_GetXCoordOfMiningSpot(int radarIndex);

int NormalRadar_GetZCoordOfMiningSpot(int radarIndex);

int TreasureRadar_GetXCoordOfMiningSpot(int radarIndex);

int TreasureRadar_GetZCoordOfMiningSpot(int radarIndex);

void TreasureRadar_TimerTask(SysTask *unused, void *data);

void TreasureRadar_Start(void);

void TreasureRadar_Exit(void);

void Mining_ProcessTreasureRadarStart(int netID, int unused1, void *unused2, void *unused3);

void Mining_SendTreasureRadarResults(void);

void Mining_ProcessMiningSpotRadarResult(int unused0, int unused1, void *data, void *unused3);

int CommPacketSizeOf_MiningSpotRadarResult(void);

void Mining_SendNormalRadarResults(void);

BOOL Mining_GetQueuedMessage(String *dest);

void Mining_ClearMessageQueue(void);

BOOL Mining_IsPlayerMining(int netID);

void Mining_ResetPlayerData(int netID);

BOOL Mining_IsMiningGameTaskActive(void);

void Mining_SetPlayerMiningStatus(int netID, int isMining);
