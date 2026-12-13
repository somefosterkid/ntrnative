#include "underground/traps.h"

#include <limits.h>
#include <nitro.h>
#include <string.h>

#include "constants/map_object.h"
#include "generated/trainer_score_events.h"
#include "generated/traps.h"

#include "field/field_system.h"
#include "overlay005/ov5_021EAFA4.h"
#include "overlay005/ov5_021F4E08.h"
#include "overlay005/ov5_021F55CC.h"
#include "underground/manager.h"
#include "underground/menus.h"
#include "underground/mining.h"
#include "underground/player.h"
#include "underground/player_status.h"
#include "underground/secret_bases.h"
#include "underground/text_printer.h"

#include "bg_window.h"
#include "brightness_controller.h"
#include "camera.h"
#include "char_transfer.h"
#include "comm_manager.h"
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
#include "map_object_move.h"
#include "math_util.h"
#include "narc.h"
#include "overworld_anim_manager.h"
#include "player_avatar.h"
#include "pltt_transfer.h"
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
#include "system_vars.h"
#include "terrain_collision_manager.h"
#include "trainer_info.h"
#include "tv_segment.h"
#include "underground.h"
#include "vars_flags.h"

#include "res/graphics/trap_effects/trap_effects.naix"
#include "res/text/bank/underground_common.h"

#define MAX_BUBBLES 20

#define BOULDER_STAGES 7
#define BOULDER_XPOS   128
#define BOULDER_RADIUS 48
#define MAX_DEBRIS     14

#define ROCK_TRAP_SPRITE_COUNT 15

#define MAX_TRAP_EFFECT_SPRITES 32

#define MAX_BURIED_TRAPS (MAX_PLACED_TRAPS * MAX_CONNECTED_PLAYERS + MAX_SPAWNED_TRAPS)

enum TrapSpriteResourceType {
    TRAP_RESOURCES = 0,
    RADAR_RESOURCES,
    RESOURCE_TYPE_COUNT,
};

enum TouchRadarResultType {
    RADAR_RESULT_TYPE_TRAPS = 0,
    RADAR_RESULT_TYPE_MINING_SPOTS,
    RADAR_RESULT_TYPE_BURIED_SPHERES,
    RADAR_RESULT_TYPE_COUNT,
};

#define MAX_TOUCH_RADAR_SPRITES (MAX_TOUCH_RADAR_RESULTS_OF_TYPE * RADAR_RESULT_TYPE_COUNT + 1)

typedef void (*UnusedFunc)(BgConfig *bgConfig);
typedef void (*EndTrapEffectClientFunc)(int netID, BOOL allowToolStepBack);
typedef void (*TrapEffectClientFunc)(int netID, BOOL isTool, int toolInitialDir);
typedef void (*TrapServerFunc)(int netID);

typedef struct BuriedTrap {
    u16 x;
    u16 z;
    u8 trapID;
    u8 spawnedTrapIndex;
} BuriedTrap;

typedef struct TriggeredTrap {
    BuriedTrap trap;
    u8 setterNetID;
    u8 victimNetID : 4;
    u8 toolInitialDir : 2;
    u8 hasMessageToDisplay : 1;
    u8 isTool : 1;
} TriggeredTrap;

typedef struct PlaceTrapResult {
    BuriedTrap trap;
    u8 netID;
    u8 result;
} PlaceTrapResult;

typedef struct TrapRadarResult {
    u16 x;
    u16 z;
    u8 netID;
} TrapRadarResult;

typedef struct TrapRadarContext {
    TrapRadarResult results[MAX_PLACED_TRAPS + MAX_SPAWNED_TRAPS];
    u8 index;
    u16 timer;
} TrapRadarContext;

typedef struct LinkSpinContext {
    BOOL doneSpinning;
    int timer;
    int netID;
    enum Trap trapID;
} LinkSpinContext;

typedef struct TrapsEnv {
    LinkSpinContext *spinCtx[MAX_CONNECTED_PLAYERS];
    SysTask *spinSysTasks[MAX_CONNECTED_PLAYERS];
    FieldSystem *fieldSystem;
    SpriteList *spriteList;
    G2dRenderer g2dRenderer;
    SpriteResourceCollection *spriteResourceCollection[RESOURCE_TYPE_COUNT][MAX_SPRITE_RESOURCE_GEN4];
    SpriteResource *spriteResources[RESOURCE_TYPE_COUNT][MAX_SPRITE_RESOURCE_GEN4];
    u8 padding[36];
    SpriteResourcesHeader resourceData;
    Sprite *sprites[MAX_TRAP_EFFECT_SPRITES];
    u8 padding2[20];
    SysTask *trapEffectTask;
    SysTask *touchRadarTask;
    SysTask *trapRadarTask;
    TrapRadarContext *trapRadarContext;
    void *currentTrapContext;
    UnusedFunc unused; // never anything other than null
    BuriedTrap playerPlacedTraps[MAX_PLACED_TRAPS];
    OverworldAnimManager *trapTextureManager[MAX_PLACED_TRAPS];
    BuriedTrap buriedTraps[MAX_BURIED_TRAPS];
    BuriedTrap *buriedTrapsByCoordinates[MAX_BURIED_TRAPS];
    TriggeredTrap triggeredTraps[MAX_CONNECTED_PLAYERS];
    u8 helpedNetIDs[MAX_CONNECTED_PLAYERS];
    u16 trapRadarIndex[MAX_CONNECTED_PLAYERS];
    u8 queuedEscapeMessages[MAX_CONNECTED_PLAYERS];
    u8 queuedAlertMessages[MAX_CONNECTED_PLAYERS];
    u8 queuedDisengageMessages[MAX_CONNECTED_PLAYERS];
    u16 retrievedTrapCount;
    u8 retrievedTrapID;
    u8 padding3[3];
    s8 micSample;
    u8 triggeredTrapIDClient;
    u8 triggeredTrapIDs[MAX_CONNECTED_PLAYERS];
    u8 unused2;
    u8 linksReceivedPlacedTraps;
    u8 graphicsDisabled;
} TrapsEnv;

typedef struct LeafTrapContext {
    int state;
    int printerID;
    u16 leafAngleIdx[MAX_TRAP_EFFECT_SPRITES];
    CoordinatesU16 leafCoords[MAX_TRAP_EFFECT_SPRITES];
    u8 micBlowIntensities[40];
    u8 micBlowDelay[MAX_TRAP_EFFECT_SPRITES];
    u8 blowIntensityIndex;
    u8 timer;
    u8 toolInitialDir;
    u8 isTool;
    u8 leafCount;
    int messageTimer;
    FieldSystem *fieldSystem;
} LeafTrapContext;

typedef struct RockTrapContext {
    int state;
    int printerID;
    int debrisXPos[MAX_DEBRIS + 1];
    int debrisYPos[MAX_DEBRIS + 1];
    int debrisXSpeed[MAX_DEBRIS + 1];
    int debrisYSpeed[MAX_DEBRIS + 1];
    SpriteResource *boulderSpriteResources[BOULDER_STAGES];
    OverworldAnimManager *shadowManager;
    int boulderDamage;
    int boulderFallSpeed;
    int boulderYPos;
    u8 timer;
    u8 subState;
    u8 toolInitialDir;
    u8 isTool;
    int messageTimer;
    int boulderShakeDisplacement;
} RockTrapContext;

typedef struct AlertTrapContext {
    int state;
    int printerID;
    u8 padding[4];
    int timer;
    u8 toolInitialDir;
    u8 isTool;
} AlertTrapContext;

typedef struct FireTrapContext {
    int state;
    int printerID;
    u8 micSamples[10];
    int micSampleIndex;
    u8 padding[8];
    int flameIntensity;
    int timer;
    u8 subState;
    u8 toolInitialDir;
    u8 isTool;
    int messageTimer;
} FireTrapContext;

typedef struct BubbleTrapContext {
    int state;
    int printerID;
    u8 bubbleSizes[MAX_BUBBLES];
    u16 bubbleAngleIdx[MAX_BUBBLES];
    CoordinatesFX32 bubbleCoords[MAX_BUBBLES];
    BOOL isBubblePopped[MAX_BUBBLES];
    u16 bubbleScaleTimer[MAX_BUBBLES];
    u8 timer;
    u8 toolInitialDir;
    u8 isTool;
    int messageTimer;
} BubbleTrapContext;

typedef struct TouchRadarContext {
    int state;
    u8 padding[4];
    u8 *results[RADAR_RESULT_TYPE_COUNT];
    int resultCounts[RADAR_RESULT_TYPE_COUNT];
    int touchedTileX;
    int touchedTileZ;
    int touchX;
    int touchY;
    int ringScale;
} TouchRadarContext;

typedef struct AlterMovementTrapContext {
    int state;
    int printerID;
    BOOL isReverseTrap;
    u8 unused;
    int timer;
} AlterMovementTrapContext;

typedef struct HoleTrapContext {
    int state;
    int printerID;
    BOOL isPitTrap;
    u8 toolInitialDir;
    u8 isTool;
    int jumpOutOfHoleProgress;
    OverworldAnimManager *holeTextureManager;
    int lastDir;
    int timer;
    u8 padding[4];
} HoleTrapContext;

typedef struct SmokeTrapContext {
    int state;
    int printerID;
    u16 prevTouchX;
    u16 prevTouchY;
    int timer;
    BgConfig *bgConfig;
    FieldSystem *fieldSystem;
    u8 toolInitialDir;
    u8 isTool;
    int messageTimer;
} SmokeTrapContext;

typedef struct MoveTrapContext {
    int state;
    int printerID;
    FieldSystem *fieldSystem;
    int netID;
    int dir;
    int timer;
    BOOL isHurlTrap;
} MoveTrapContext;

typedef struct EscapedTrap {
    u8 trapID;
    u8 netID;
    u8 showOKEmote;
    u8 allowToolStepBack;
} EscapedTrap;

typedef struct TrapHelpData {
    u8 helperNetID;
    u8 helpeeNetID;
    u8 trapID;
} TrapHelpData;

typedef struct LoadTrapsResult {
    u8 netID;
    u8 success;
} LoadTrapsResult;

enum MoveTrapTaskState {
    MOVE_TRAP_STATE_START = 0,
    MOVE_TRAP_STATE_BRIGHTEN_SCREEN,
    MOVE_TRAP_STATE_FRAME_DELAY,
    MOVE_TRAP_STATE_REVERT_BRIGHTNESS,
    MOVE_TRAP_STATE_START_SLIDE,
    MOVE_TRAP_STATE_FRAME_DELAY_2,
    MOVE_TRAP_STATE_WAIT_FOR_END,
    MOVE_TRAP_STATE_END,
};

enum AlterMovementTrapTaskState {
    ALTER_MOVEMENT_TRAP_STATE_START = 0,
    ALTER_MOVEMENT_TRAP_STATE_WAIT_FOR_END,
    ALTER_MOVEMENT_TRAP_STATE_END,
};

enum HoleTrapTaskState {
    HOLE_TRAP_STATE_START = 0,
    HOLE_TRAP_STATE_BRIGHTEN_SCREEN,
    HOLE_TRAP_STATE_FRAME_DELAY,
    HOLE_TRAP_STATE_REVERT_BRIGHTNESS,
    HOLE_TRAP_STATE_WAIT,
    HOLE_TRAP_STATE_DRAW_HOLE,
    HOLE_TRAP_STATE_UNUSED_6,
    HOLE_TRAP_STATE_MAIN,
    HOLE_TRAP_STATE_WAIT_FOR_FORCE_END,
    HOLE_TRAP_STATE_END,
    HOLE_TRAP_STATE_UNUSED_10,
    HOLE_TRAP_STATE_TOOL_STEP_BACK,
    HOLE_TRAP_STATE_TOOL_WAIT_THEN_END,
    HOLE_TRAP_STATE_ESCAPE_HOLE = 14,
};

enum BubbleSize {
    BUBBLE_SIZE_LARGE = 0,
    BUBBLE_SIZE_MEDIUM,
    BUBBLE_SIZE_SMALL,
};

enum BubbleTrapTaskState {
    BUBBLE_TRAP_STATE_START = 0,
    BUBBLE_TRAP_STATE_LOAD_CHAR,
    BUBBLE_TRAP_STATE_LOAD_PLTT,
    BUBBLE_TRAP_STATE_LOAD_CELL,
    BUBBLE_TRAP_STATE_LOAD_ANIM,
    BUBBLE_TRAP_STATE_INIT_BUBBLES,
    BUBBLE_TRAP_STATE_PRINT_TUTORIAL,
    BUBBLE_TRAP_STATE_MAIN,
    BUBBLE_TRAP_STATE_WAIT_FOR_END,
    BUBBLE_TRAP_STATE_END_UNUSED,
    BUBBLE_TRAP_STATE_END_UNUSED_2,
    BUBBLE_TRAP_STATE_TOOL_STEP_BACK,
    BUBBLE_TRAP_STATE_TOOL_WAIT_THEN_END,
};

enum SmokeTrapTaskState {
    SMOKE_TRAP_STATE_START = 0,
    SMOKE_TRAP_STATE_LOAD_TILES,
    SMOKE_TRAP_STATE_LOAD_PLTT,
    SMOKE_TRAP_STATE_LOAD_TILEMAP,
    SMOKE_TRAP_STATE_PRINT_TUTORIAL,
    SMOKE_TRAP_STATE_UNUSED_5,
    SMOKE_TRAP_STATE_UNUSED_6,
    SMOKE_TRAP_STATE_MAIN,
    SMOKE_TRAP_STATE_WAIT_FOR_END,
    SMOKE_TRAP_STATE_END_UNUSED,
    SMOKE_TRAP_STATE_TOOL_STEP_BACK = 11,
    SMOKE_TRAP_STATE_TOOL_WAIT_THEN_END,
};

enum RockTrapTaskState {
    ROCK_TRAP_STATE_START = 0,
    ROCK_TRAP_STATE_LOAD_CHAR,
    ROCK_TRAP_STATE_LOAD_PLTT,
    ROCK_TRAP_STATE_LOAD_CELL,
    ROCK_TRAP_STATE_LOAD_ANIM,
    ROCK_TRAP_STATE_INIT_SPRITES,
    ROCK_TRAP_STATE_PRINT_TUTORIAL,
    ROCK_TRAP_STATE_MAIN,
    ROCK_TRAP_STATE_WAIT_FOR_END,
    ROCK_TRAP_STATE_END_UNUSED,
    ROCK_TRAP_STATE_TOOL_STEP_BACK = 11,
    ROCK_TRAP_STATE_TOOL_WAIT_THEN_END,
};

enum RockTrapTaskSubstate {
    ROCK_TRAP_SUBSTATE_DRAW_SHADOW = 0,
    ROCK_TRAP_SUBSTATE_INIT_BOULDER_FALL,
    ROCK_TRAP_SUBSTATE_BOULDER_FALLING,
    ROCK_TRAP_SUBSTATE_MAIN,
    ROCK_TRAP_SUBSTATE_DAMAGE_BOULDER,
    ROCK_TRAP_SUBSTATE_BOULDER_COLLAPSE,
    ROCK_TRAP_SUBSTATE_END,
};

enum FireTrapTaskState {
    FIRE_TRAP_STATE_START = 0,
    FIRE_TRAP_STATE_LOAD_CHAR,
    FIRE_TRAP_STATE_LOAD_PLTT,
    FIRE_TRAP_STATE_LOAD_CELL,
    FIRE_TRAP_STATE_LOAD_ANIM,
    FIRE_TRAP_STATE_INIT_SPRITE,
    FIRE_TRAP_STATE_PRINT_TUTORIAL,
    FIRE_TRAP_STATE_MAIN,
    FIRE_TRAP_STATE_WAIT_FOR_END,
    FIRE_TRAP_STATE_END_UNUSED,
    FIRE_TRAP_STATE_TOOL_STEP_BACK = 11,
    FIRE_TRAP_STATE_TOOL_WAIT_THEN_END,
};

enum FireTrapTaskSubstate {
    FIRE_TRAP_SUBSTATE_INIT = 0,
    FIRE_TRAP_SUBSTATE_MAIN,
    FIRE_TRAP_SUBSTATE_END,
};

enum LeafTrapTaskState {
    LEAF_TRAP_STATE_START = 0,
    LEAF_TRAP_STATE_LOAD_CHAR,
    LEAF_TRAP_STATE_LOAD_PLTT,
    LEAF_TRAP_STATE_LOAD_CELL,
    LEAF_TRAP_STATE_LOAD_ANIM,
    LEAF_TRAP_STATE_INIT_LEAVES,
    LEAF_TRAP_STATE_PRINT_TUTORIAL,
    LEAF_TRAP_STATE_MAIN,
    LEAF_TRAP_STATE_WAIT_FOR_END,
    LEAF_TRAP_STATE_END_UNUSED,
    LEAF_TRAP_STATE_TOOL_STEP_BACK = 11,
    LEAF_TRAP_STATE_TOOL_WAIT_THEN_END,
};

enum AlertTrapTaskState {
    ALERT_TRAP_STATE_START = 0,
    ALERT_TRAP_STATE_BRIGHTEN_SCREEN,
    ALERT_TRAP_STATE_FRAME_DELAY,
    ALERT_TRAP_STATE_REVERT_BRIGHTNESS,
    ALERT_TRAP_STATE_FRAME_DELAY_2,
    ALERT_TRAP_STATE_FRAME_DELAY_3,
    ALERT_TRAP_STATE_CLEAR_MESSAGE,
    ALERT_TRAP_STATE_TRANSITION_TO_END,
    ALERT_TRAP_STATE_WAIT_FOR_END,
    ALERT_TRAP_STATE_END_UNUSED,
    ALERT_TRAP_STATE_UNUSED,
    ALERT_TRAP_STATE_TOOL_STEP_BACK,
    ALERT_TRAP_STATE_TOOL_WAIT_THEN_END,
};

enum TouchRadarState {
    TOUCH_RADAR_STATE_INIT = 0,
    TOUCH_RADAR_STATE_INIT_SPRITES = 5,
    TOUCH_RADAR_STATE_MAIN = 7,
    TOUCH_RADAR_STATE_END = 9,
};

enum TrapRelativePosition {
    PLAYER_TILE_BACK_FROM_TRAP = 0,
    PLAYER_ON_TRAP,
};

enum TrapPlaceResultCode {
    PLACE_TRAP_SUCCESS = 1,
    PLACE_TRAP_SOMETHING_ALREADY_BURIED = 3,
    PLACE_TRAP_NOT_IN_SECRET_BASE,
    PLACE_TRAP_PERSON_IN_WAY,
    PLACE_TRAP_WALL_IN_WAY,
    PLACE_TRAP_FAIL,
};

enum TouchRadarAnim {
    TOUCH_RADAR_ANIM_RING = 0,
    TOUCH_RADAR_ANIM_LIGHT_SPARKLE,
    TOUCH_RADAR_ANIM_SPARKLE,
};

enum RockTrapAnim {
    ROCK_TRAP_ANIM_BOULDER = 0,
    ROCK_TRAP_ANIM_DUST_CLOUD,
    ROCK_TRAP_ANIM_DEBRIS,
    ROCK_TRAP_ANIM_BOULDER_COLLAPSE_1,
    ROCK_TRAP_ANIM_BOULDER_COLLAPSE_2,
    ROCK_TRAP_ANIM_BOULDER_COLLAPSE_3,
    ROCK_TRAP_ANIM_BOULDER_COLLAPSE_4,
    ROCK_TRAP_ANIM_BOULDER_COLLAPSE_5,
    ROCK_TRAP_ANIM_BOULDER_COLLAPSE_6,
    ROCK_TRAP_ANIM_BOULDER_COLLAPSE_7,
    ROCK_TRAP_ANIM_BOULDER_COLLAPSE_8,
    ROCK_TRAP_ANIM_BOULDER_COLLAPSE_9,
    ROCK_TRAP_ANIM_BOULDER_COLLAPSE_10,
};

static int Traps_GetBuriedTrapSetterNetID(BuriedTrap *trap);
static void Traps_ResetPlayerTrapsCoordinateOrdering(int netID);
static BuriedTrap *Traps_GetTrapAtCoordinates(int x, int z);
static OverworldAnimManager *Traps_DrawPlacedTrap(int x, int z, int size, enum Trap trapID);
static void Traps_InitRadarSpriteResources(void);
static void Traps_DeleteRadarSpriteResources(void);
static void Traps_RemovePlacedTrapCurrentPlayer(BuriedTrap *trap);
static void SendTrapRadarResults(void);
static void Traps_StartTrapEffectServer(int netID, enum Trap trapID);
static void Traps_EndTrapEffectServer(int netID, enum Trap trapID);
static void Traps_ReverseTrapEffectServer(int netID);
static void Traps_ConfuseTrapEffectServer(int netID);
static void Traps_SmokeTrapEffectServer(int netID);
static void Traps_LeafTrapEffectServer(int netID);
static void Traps_HurlTrapRightEffectServer(int netID);
static void Traps_HurlTrapLeftEffectServer(int netID);
static void Traps_HurlTrapUpEffectServer(int netID);
static void Traps_HurlTrapDownEffectServer(int netID);
static void Traps_MoveTrapRightEffectServer(int netID);
static void Traps_MoveTrapLeftEffectServer(int netID);
static void Traps_MoveTrapUpEffectServer(int netID);
static void Traps_MoveTrapDownEffectServer(int netID);
static void Traps_MoveTrapEffectServer(int netID);
static void Traps_DummyServer(int netID);
static void Traps_EndMoveTrapEffectClient(int netID, BOOL unused);
static void Traps_ForceEndMoveTrapEffectClient(int netID, BOOL unused);
static void Traps_StartTrapEffectClient(int netID, enum Trap trapID, BOOL isTool, int toolInitialDir);
static void Traps_ReverseTrapEffectClient(int netID, BOOL isTool, int toolInitialDir);
static void Traps_ConfuseTrapEffectClient(int netID, BOOL isTool, int toolInitialDir);
static void Traps_SmokeTrapEffectClient(int netID, BOOL isTool, int toolInitialDir);
static void Traps_HurlTrapRightEffectClient(int netID, BOOL isTool, int toolInitialDir);
static void Traps_HurlTrapLeftEffectClient(int netID, BOOL isTool, int toolInitialDir);
static void Traps_HurlTrapUpEffectClient(int netID, BOOL isTool, int toolInitialDir);
static void Traps_HurlTrapDownEffectClient(int netID, BOOL isTool, int toolInitialDir);
static void Traps_MoveTrapRightEffectClient(int netID, BOOL isTool, int toolInitialDir);
static void Traps_MoveTrapLeftEffectClient(int netID, BOOL isTool, int toolInitialDir);
static void Traps_MoveTrapUpEffectClient(int netID, BOOL isTool, int toolInitialDir);
static void Traps_MoveTrapDownEffectClient(int netID, BOOL isTool, int toolInitialDir);
static void Traps_DummyClient(int netID, BOOL isTool, int toolInitialDir);
static void Traps_LeafTrapEffectClient(int netID, BOOL isTool, int toolInitialDir);
static void Traps_EndSmokeTrapEffectClient(int netID, BOOL allowToolStepBack);
static void Traps_EndLeafTrapEffectClient(int netID, BOOL allowToolStepBack);
static void Traps_EndAlterMovementTrapEffectClient(int netID, BOOL unused);
static void Traps_ForceEndAlterMovementTrapEffectClient(int netID, BOOL unused);
static BuriedTrap *Traps_Dummy(BuriedTrap *trap);
static void Traps_StartMoveTrapClientTask(FieldSystem *fieldSystem, int netID, int dir, BOOL isHurlTrap);
static void Traps_StartSmokeTrapClientTask(FieldSystem *fieldSystem, BOOL isTool, int toolInitialDir);
static BOOL Traps_ClearSmoke(int x, int y, u8 *tilemap);
static void Traps_SmokeTrapClientTask(SysTask *sysTask, void *data);
static void Traps_ResetSmokeTrapTouchCoords(SmokeTrapContext *ctx);
static void Traps_StartAlterMovementTrapClientTask(BOOL isReverseTrap);
static void Traps_StartLeafTrapClientTask(FieldSystem *fieldSystem, BOOL isTool, int toolInitialDir);
static BOOL Traps_ProcessLeaves(BgConfig *unused, LeafTrapContext *ctx);
void Traps_InitSpriteResources(void);
void Traps_DeleteSpritesAndResources(int spriteCount);
static void Traps_InitLeafSprites(int leafCount);
static void Traps_InitBubbles(BubbleTrapContext *ctx);
static void Traps_InitBubbleSprites(BubbleTrapContext *ctx);
static BOOL Traps_ProcessBubbles(BgConfig *unused, BubbleTrapContext *ctx);
static void Traps_BubbleTrapEffectClient(int netID, BOOL isTool, int toolInitialDir);
static void Traps_BubbleTrapEffectServer(int netID);
static void Traps_EndBubbleTrapEffectClient(int netID, BOOL allowToolStepBack);
static void Traps_EndMoveTrapEffectServer(int netID);
static void Traps_EndAlteredMovementTrapEffectServer(int netID);
static void Traps_ForceEndHoleTrapEffectClient(int netID, BOOL isTool);
static void EscapeHole(int netID);
static void Traps_EndHoleTrapEffectClient(int netID, BOOL unused);
static void Traps_PitTrapEffectClient(int netID, BOOL isTool, int toolInitialDir);
static void Traps_HoleTrapEffectClient(int netID, BOOL isTool, int toolInitialDir);
static void Traps_EndHoleTrapEffectServer(int netID);
static void Traps_PitTrapEffectServer(int netID);
static void Traps_HoleTrapEffectServer(int netID);
static void Traps_RockTrapEffectClient(int netID, BOOL isTool, int toolInitialDir);
void Traps_EndRockTrapEffectClient(int netID, BOOL allowToolStepBack);
static void Traps_RockTrapEffectServer(int netID);
void Traps_FireTrapEffectClient(int netID, BOOL isTool, int toolInitialDir);
void Traps_EndFireTrapEffectClient(int netID, BOOL allowToolStepBack);
static void Traps_FireTrapEffectServer(int netID);
static void Traps_AlertTrapEffectClient(int netID, BOOL isTool, int toolInitialDir);
static void Traps_EndAlertTrapEffectClient(int netID, BOOL allowToolStepBack);
static void Traps_AlertTrapEffectServer(int netID);
static void Traps_StartLinkSpinTask(int netID, enum Trap trapID);
static void Traps_StopAllLinkSpinTasks(void);

#if defined(SDK_PORT) || defined(NONMATCHING)
TrapsEnv *trapsEnv __asm__("dp_plat_underground_traps_trapsEnv") __attribute__((weak)) = NULL;
#else
static TrapsEnv *trapsEnv = NULL;
#endif
static s8 sMicSample ATTRIBUTE_ALIGN(32);

extern const EndTrapEffectClientFunc sEndTrapEffectClientFuncs[];

extern const EndTrapEffectClientFunc sForceEndTrapEffectClientFuncs[];

extern const TrapEffectClientFunc sTrapEffectClientFuncs[];

extern const TrapServerFunc sTrapEffectServerFuncs[];

extern const TrapServerFunc sTrapEffectServerSecondFuncs[];

extern const TrapServerFunc sEndTrapEffectServerFuncs[];

void Traps_LoadCurrentPlayerPlacedTraps(void);

void TrapsEnv_Init(void *dest, FieldSystem *fieldSystem);

void Traps_DisableTrapGraphics(void);

void Traps_EnableTrapGraphics(void);

void TrapsEnv_Free(void);

void Traps_Reinit(FieldSystem *fieldSystem);

void Traps_RemoveLinkData(int netID);

void Traps_InitRadarSpriteResources(void);

void Traps_DeleteRadarSpriteResources();

void Traps_ResumeFieldSystem(int unused);

int TrapsEnv_Size(void);

int CommPacketSizeOf_AllTrapsPlacedPlayer(void);

CoordinatesU16 *Traps_GetCoordinatesOfBuriedTrapAtOrderedIndex(CoordinatesU16 *coordinates, int index);

void Traps_AddBuriedTrapToCoordinatesOrdering(BuriedTrap *trap);

void Traps_RemoveBuriedTrapFromCoordinatesOrdering(BuriedTrap *trap);

void Traps_ResetPlayerTrapsCoordinateOrdering(int netID);

BuriedTrap *Traps_FindEmptyBuriedTrapSlot(BuriedTrap *trapPtr);

int Traps_FindEmptyBuriedTrapIndex(BuriedTrap *trapPtr);

void Traps_RemoveBuriedTrap(BuriedTrap *trap);

BuriedTrap *Traps_AddBuriedTrap(int x, int z, BuriedTrap *dest, enum Trap trapID);

void Underground_SendPlacedTrap(u8 trapID);

void Traps_SendTrapRadarResults(void);

void Traps_SendPlacedTraps(void);

void Traps_TryPlaceTrap(int netID, int unused1, void *data, void *unused3);

int CommPacketSizeOf_PlaceTrapResult(void);

enum Trap Traps_SpawnRandomTrap(int x, int z, MATHRandContext16 *rand, int index);

void Traps_LoadSpawnedTraps(void);

void Traps_SavePlacedTrapsCurrentPlayer(void);

void Traps_AddPlacedTrapCurrentPlayer(BuriedTrap *trap);

void Traps_RemovePlacedTrapCurrentPlayer(BuriedTrap *trap);

void Traps_ProcessPlaceTrapResult(int unused0, int unused1, void *data, void *unused3);

void Traps_RemoveBuriedTrapAtIndex_Unused(int unused0, int unused1, void *data, void *unused3);

int CommPacketSizeOf_2Bytes_Unused(void);

void Traps_LoadLinkPlacedTraps(int netID, int size, void *data, void *unused3);

void Traps_ReceiveLoadTrapsResult(int unused0, int unused1, void *data, void *unused3);

int CommPacketSizeOf_LoadTrapsResult(void);

BOOL Traps_HaveLinksReceivedPlacedTraps(void);

void Traps_ClearLinksReceivedPlacedTraps(void);

int CommPacketSizeOf_CoordinatesU16(void);

BOOL Traps_TryDisengageTrap(int netID, CoordinatesU16 *unused, u8 flags);

int CommPacketSizeOf_TriggeredTrap(void);

void Traps_ProcessDisengagedTrap(int unused0, int unused1, void *data, void *unused3);

int Traps_GetBuriedTrapSetterNetID(BuriedTrap *trap);

BuriedTrap *Traps_GetTrapAtCoordinates(int x, int z);

BOOL Traps_IsTrapAtCoordinates(int x, int z);

int CommPacketSizeOf_TriggeredTrap2(void);

BOOL CheckPlayerSteppedOnTrap(int netID);

void Traps_HandleTriggeredTool(int victimNetID, int setterNetID, enum Trap trapID, int x, int z, int victimDir);

BOOL Traps_CheckPlayerSteppedOnTrap(int netID);

BOOL Traps_HasPlayerTriggeredTool(int netID);

void Traps_HandleTriggeredTrap(int unused0, int unused1, void *data, void *unused3);

void Traps_CallSecondTrapEffectServerFunc(int netID, int unused1, void *data, void *unused3);

void Traps_StartLinkSlideAnimation_Unused(int unused0, int unused1, void *data, void *unused3);

void Traps_SendTriggeredTrapBits(void);

void Traps_ProcessTriggeredTrapBits(int unused0, int unused1, void *data, void *unused3);

BOOL Traps_GetQueuedMessage(String *dest);

BOOL Traps_GetQueuedMessage2(String *dest);

void Traps_StartTrapEffectServer(int netID, enum Trap trapID);

void Traps_EndTrapEffectServer(int netID, enum Trap trapID);

void Traps_ForceEndCurrentTrapEffectClient(int netID, BOOL allowToolStepBack);

void Traps_StartTrapEffectClient(int netID, enum Trap trapID, BOOL isTool, int toolInitialDir);

void Traps_StepBackFromTool(int dir);

BOOL Traps_CheckPlayerPosRelativeToTrap(int dir, enum TrapRelativePosition position);

void Traps_ReverseTrapEffectServer(int netID);

void Traps_ConfuseTrapEffectServer(int netID);

void Traps_EndAlteredMovementTrapEffectServer(int netID);

void Traps_SmokeTrapEffectServer(int netID);

void Traps_LeafTrapEffectServer(int netID);

void Traps_MoveTrapEffectServer(int netID);

void Traps_MoveTrapUpEffectServer(int netID);

void Traps_MoveTrapDownEffectServer(int netID);

void Traps_MoveTrapLeftEffectServer(int netID);

void Traps_MoveTrapRightEffectServer(int netID);

void Traps_HurlTrapUpEffectServer(int netID);

void Traps_HurlTrapDownEffectServer(int netID);

void Traps_HurlTrapLeftEffectServer(int netID);

void Traps_HurlTrapRightEffectServer(int netID);

void Traps_EndMoveTrapEffectServer(int netID);

void Traps_DummyServer(int unused);

void Traps_ReverseTrapEffectClient(int netID, BOOL isTool, int toolInitialDir);

void Traps_ConfuseTrapEffectClient(int netID, BOOL isTool, int toolInitialDir);

void Traps_SmokeTrapEffectClient(int netID, BOOL isTool, int toolInitialDir);

void Traps_LeafTrapEffectClient(int netID, BOOL isTool, int toolInitialDir);

void Traps_MoveTrapUpEffectClient(int netID, BOOL isTool, int toolInitialDir);

void Traps_MoveTrapDownEffectClient(int netID, BOOL isTool, int toolInitialDir);

void Traps_MoveTrapLeftEffectClient(int netID, BOOL isTool, int toolInitialDir);

void Traps_MoveTrapRightEffectClient(int netID, BOOL isTool, int toolInitialDir);

void Traps_HurlTrapUpEffectClient(int netID, BOOL isTool, int toolInitialDir);

void Traps_HurlTrapDownEffectClient(int netID, BOOL isTool, int toolInitialDir);

void Traps_HurlTrapLeftEffectClient(int netID, BOOL isTool, int toolInitialDir);

void Traps_HurlTrapRightEffectClient(int netID, BOOL isTool, int toolInitialDir);

int Traps_NotifyTrapTriggered(void);

void Traps_MoveTrapClientTask(SysTask *sysTask, void *data);

void Traps_StartMoveTrapClientTask(FieldSystem *fieldSystem, int netID, int dir, BOOL isHurlTrap);

void Traps_EndMoveTrapEffectClient(int netID, BOOL unused);

void Traps_ForceEndMoveTrapEffectClient(int netID, BOOL unused);

void Traps_DummyClient(int netID, BOOL isTool, int toolInitialDir);

OverworldAnimManager *Traps_DrawPlacedTrap(int x, int z, int size, enum Trap trapID);

BuriedTrap *Traps_Dummy(BuriedTrap *trap);

void Traps_StartSmokeTrapClientTask(FieldSystem *fieldSystem, BOOL isTool, int toolInitialDir);

void Traps_HandleSmokeTouch(int touchX, int touchY, int prevTouchX, int prevTouchY, u8 *tilemap);

void Traps_EndSmokeTrapEffectClient(int netID, BOOL allowToolStepBack);

// returns true when less than 13 tiles of smoke remain
BOOL Traps_ProcessSmoke(CoordinatesU16 *touchCoordinates, BgConfig *bgConfig, SmokeTrapContext *ctx);

BOOL Traps_ClearSmoke(int x, int y, u8 *tilemap);

void Traps_ResetSmokeTrapTouchCoords(SmokeTrapContext *ctx);

void Traps_SmokeTrapClientTask(SysTask *sysTask, void *data);

int CommPacketSizeOf_EscapedTrap(void);

void Traps_EscapeTrapServer(int netID, int unused1, void *unused2, void *unused3);

void Traps_EndCurrentTrapEffectServer(int netID, int unused1, void *unused2, void *unused3);

void Traps_ProcessEscapedTrap(int unused0, int unused1, void *data, void *unused3);

void Traps_EscapeHole(int unused0, int unused1, void *data, void *unused3);

void Traps_HelpLink(int netID, int linkNetID);

void Traps_ProcessTrapHelp(int unused0, int unused1, void *data, void *unused3);

int CommPacketSizeOf_TrapHelpData(void);

int TrapRadar_GetXCoordOfBuriedTrap(int radarIndex);

int TrapRadar_GetZCoordOfBuriedTrap(int radarIndex);

void TrapRadar_TimerTask(SysTask *sysTask, void *data);

void TrapRadar_Start(void);

void TrapRadar_Exit(void);

void Traps_QueueSendTrapRadarResults(int netID, int unused1, void *unused2, void *unused3);

void SendTrapRadarResults(void);

void Traps_ReceiveTrapRadarResults(int unused0, int unused1, void *data, void *unused3);

int CommPacketSizeOf_TrapRadarResult(void);

void Traps_EndAlterMovementTrapEffectClient(int netID, BOOL unused);

void Traps_ForceEndAlterMovementTrapEffectClient(int netID, BOOL unused);

void Traps_AlterMovementTrapClientTask(SysTask *sysTask, void *data);

void Traps_StartAlterMovementTrapClientTask(BOOL isReverseTrap);

void Traps_EndHoleTrapEffectClient(int netID, BOOL unused);

void Traps_ForceEndHoleTrapEffectClient(int netID, BOOL allowToolStepBack);

void EscapeHole(int netID);

void Traps_HoleTrapClientTask(SysTask *sysTask, void *data);

void Traps_StartHoleTrapClientTask(BOOL isPitTrap, BOOL isTool, int toolInitialDir);

void Traps_HoleTrapEffectClient(int netID, BOOL isTool, int toolInitialDir);

void Traps_PitTrapEffectClient(int netID, BOOL isTool, int toolInitialDir);

void Traps_EndHoleTrapEffectServer(int netID);

void Traps_HoleTrapEffectServer(int netID);

void Traps_PitTrapEffectServer(int netID);

void Traps_InitLeaves(LeafTrapContext *ctx);

void Traps_LeafTrapClientTask(SysTask *sysTask, void *data);

void Traps_EndLeafTrapEffectClient(int netID, BOOL allowToolStepBack);

void Traps_StartLeafTrapClientTask(FieldSystem *fieldSystem, BOOL isTool, int toolInitialDir);

void Traps_InitSpriteResources(void);

void Traps_DeleteSpritesAndResources(int spriteCount);

void Traps_InitLeafSprites(int leafCount);

void Traps_DeleteSprite(int index);

void Traps_SwayLeaf(int index, LeafTrapContext *ctx, int micBlowIntensity);

void Traps_MicSampleCallback(MICResult result, void *unused);

// returns true when all leaves/petals are blown away
BOOL Traps_ProcessLeaves(BgConfig *unused, LeafTrapContext *ctx);

void Traps_Dummy2(BgConfig *bgConfig);

int Traps_GetBubbleCount(void);

extern const int sBubbleSizeRadii[];

void Traps_InitBubbles(BubbleTrapContext *ctx);

void Traps_BubbleTrapClientTask(SysTask *sysTask, void *data);

void Traps_StartBubbleTrapClientTask(BgConfig *unused, BOOL isTool, int toolInitialDir);

void Traps_InitBubbleSprites(BubbleTrapContext *ctx);

void Traps_UpdateBubbleSprite(int index, BubbleTrapContext *ctx);

// returns true when all bubbles have been popped
BOOL Traps_ProcessBubbles(BgConfig *unused, BubbleTrapContext *ctx);

void Traps_BubbleTrapEffectClient(int netID, BOOL isTool, int toolInitialDir);

void Traps_BubbleTrapEffectServer(int netID);

void Traps_EndBubbleTrapEffectClient(int netID, BOOL allowToolStepBack);

void Traps_InitBoulderSprites(RockTrapContext *unused);

void Traps_InitSingleBoulderDebris(RockTrapContext *ctx, int index, int x, int y, int xSpeed, int ySpeed);

void Traps_InitBoulderDebris(RockTrapContext *ctx, int boulderDamageStage);

void Traps_UpdateBoulderDebris(RockTrapContext *ctx);

// returns true when boulder is destroyed
BOOL Traps_ProcessBoulder(BgConfig *unused, RockTrapContext *ctx);

void Traps_LoadDamagedBoulderTiles(RockTrapContext *ctx);

void Traps_DeleteDamagedBoulderTiles(RockTrapContext *ctx);

void Traps_RockTrapClientTask(SysTask *sysTask, void *data);

void Traps_StartRockTrapClientTask(BgConfig *unused, BOOL isTool, int toolInitialDir);

void Traps_RockTrapEffectClient(int netID, BOOL isTool, int toolInitialDir);

void Traps_RockTrapEffectServer(int netID);

void Traps_EndRockTrapEffectClient(int netID, BOOL allowToolStepBack)
{
    if (trapsEnv->currentTrapContext) {
        RockTrapContext *ctx = trapsEnv->currentTrapContext;

        if (ctx->shadowManager) {
            OverworldAnimManager_Finish(ctx->shadowManager);
            ctx->shadowManager = NULL;
        }

        if (ctx->isTool && allowToolStepBack) {
            Traps_StepBackFromTool(ctx->toolInitialDir);
        }

        Traps_DeleteDamagedBoulderTiles(ctx);
        Traps_DeleteSpritesAndResources(ROCK_TRAP_SPRITE_COUNT);

        BrightnessController_SetScreenBrightness(0, GX_BLEND_PLANEMASK_BG0, BRIGHTNESS_MAIN_SCREEN);
        CommPlayerMan_ResumeFieldSystemWithContextBit(PAUSE_BIT_TRAPS);
        SysTask_Done(trapsEnv->trapEffectTask);
        Heap_Free(ctx);

        trapsEnv->trapEffectTask = NULL;
        trapsEnv->currentTrapContext = NULL;
    }
}

void Traps_InitFireSprite(FireTrapContext *unused)
{
    SpriteTransfer_RequestCharAtEndWithHardwareMappingType(trapsEnv->spriteResources[TRAP_RESOURCES][SPRITE_RESOURCE_CHAR]);
    SpriteTransfer_RequestPlttFreeSpace(trapsEnv->spriteResources[TRAP_RESOURCES][SPRITE_RESOURCE_PLTT]);
    SpriteResourcesHeader_Init(
        &trapsEnv->resourceData,
        0,
        0,
        0,
        0,
        -1,
        -1,
        FALSE,
        0,
        trapsEnv->spriteResourceCollection[TRAP_RESOURCES][SPRITE_RESOURCE_CHAR],
        trapsEnv->spriteResourceCollection[TRAP_RESOURCES][SPRITE_RESOURCE_PLTT],
        trapsEnv->spriteResourceCollection[TRAP_RESOURCES][SPRITE_RESOURCE_CELL],
        trapsEnv->spriteResourceCollection[TRAP_RESOURCES][SPRITE_RESOURCE_ANIM],
        NULL,
        NULL);

    AffineSpriteListTemplate template;

    template.list = trapsEnv->spriteList;
    template.resourceData = &trapsEnv->resourceData;
    template.position.x = FX32_CONST(32);
    template.position.y = FX32_CONST(96);
    template.position.z = 0;
    template.affineScale.x = FX32_ONE;
    template.affineScale.y = FX32_ONE;
    template.affineScale.z = FX32_ONE;
    template.affineZRotation = 0;
    template.priority = 0;
    template.vramType = NNS_G2D_VRAM_TYPE_2DMAIN;
    template.heapID = HEAP_ID_FIELD1;

    template.position.x = FX32_ONE * 128;
    template.position.y = FX32_ONE * 84;

    trapsEnv->sprites[0] = SpriteList_AddAffine(&template);

    Sprite_SetAffineOverwriteMode(trapsEnv->sprites[0], AFFINE_OVERWRITE_MODE_DOUBLE);
    Sprite_SetAnim(trapsEnv->sprites[0], 0);
    Sprite_SetAnimateFlag(trapsEnv->sprites[0], TRUE);
    Sprite_SetAnimFrame(trapsEnv->sprites[0], 0);
    Sprite_SetExplicitPriority(trapsEnv->sprites[0], 1);

    GXLayers_EngineAToggleLayers(GX_PLANEMASK_OBJ, TRUE);
    GXLayers_EngineBToggleLayers(GX_PLANEMASK_OBJ, TRUE);
}

// returns true when flame is extinguished
BOOL Traps_ProcessFlame(BgConfig *unused, FireTrapContext *ctx)
{
    int micBlowIntensity = 0;

    switch (ctx->subState) {
    case FIRE_TRAP_SUBSTATE_INIT:
        if (trapsEnv->triggeredTrapIDClient == TRAP_FIRE) {
            ctx->flameIntensity = 4;
        } else {
            ctx->flameIntensity = 2;
        }

        ctx->timer = 0;
        ctx->subState = FIRE_TRAP_SUBSTATE_MAIN;
    case FIRE_TRAP_SUBSTATE_MAIN:
        Sound_StartMicManualSampling(MIC_SAMPLING_TYPE_SIGNED_8BIT, &sMicSample, Traps_MicSampleCallback, NULL);

        ctx->micSampleIndex++;
        ctx->micSamples[ctx->micSampleIndex % 10] = abs(trapsEnv->micSample);

        for (int i = 0; i < 10; i++) {
            micBlowIntensity += ctx->micSamples[i];
        }

        if (micBlowIntensity > 500) {
            ctx->timer++;
            Sound_PlayEffect(SEQ_SE_DP_UG_024_sseq);
        } else {
            ctx->subState = FIRE_TRAP_SUBSTATE_INIT;
        }

        if (ctx->timer % 10 == 9) {
            ctx->flameIntensity--;
        }

        if (ctx->flameIntensity == 0) {
            ctx->subState = FIRE_TRAP_SUBSTATE_END;
            return TRUE;
        }

        float flameSize;
        if (trapsEnv->triggeredTrapIDClient == TRAP_FIRE) {
            switch (ctx->flameIntensity) {
            case 4:
                flameSize = 2;
                break;
            case 3:
                flameSize = 1.5;
                break;
            case 2:
                flameSize = 1;
                break;
            default:
                flameSize = 0.5;
                break;
            }
        } else {
            switch (ctx->flameIntensity) {
            case 2:
                flameSize = 2;
                break;
            default:
                flameSize = 1.5;
                break;
            }
        }

        int animID = 0;

        if (ctx->timer) {
            animID += 1;
        }

        VecFx32 scale;
        scale.x = FX32_ONE * flameSize;
        scale.y = FX32_ONE * flameSize;
        scale.z = FX32_ONE * flameSize;

        Sprite_SetAffineScale(trapsEnv->sprites[0], &scale);
        Sprite_SetAnimNoRestart(trapsEnv->sprites[0], animID);
        break;
    case FIRE_TRAP_SUBSTATE_END:
        break;
    }

    SpriteList_Update(trapsEnv->spriteList);
    return FALSE;
}

void Traps_FireTrapClientTask(SysTask *sysTask, void *data)
{
    FireTrapContext *ctx = data;
    int narcMemberIdx;

    switch (ctx->state) {
    case FIRE_TRAP_STATE_START:
        ctx->printerID = Traps_NotifyTrapTriggered();
        ctx->timer = 0;
        Traps_InitSpriteResources();
        ctx->state++;
        break;
    case FIRE_TRAP_STATE_LOAD_CHAR:
        BrightnessController_StartTransition(1, 10, 0, GX_BLEND_PLANEMASK_BG0, BRIGHTNESS_MAIN_SCREEN);

        if (trapsEnv->triggeredTrapIDClient == TRAP_FIRE) {
            narcMemberIdx = fire_NCGR;
        } else {
            narcMemberIdx = ember_NCGR;
        }

        trapsEnv->spriteResources[TRAP_RESOURCES][SPRITE_RESOURCE_CHAR] = SpriteResourceCollection_AddTiles(trapsEnv->spriteResourceCollection[TRAP_RESOURCES][SPRITE_RESOURCE_CHAR], NARC_INDEX_DATA__UG_TRAP, narcMemberIdx, FALSE, 0, NNS_G2D_VRAM_TYPE_2DMAIN, HEAP_ID_FIELD1);
        ctx->state++;
        break;
    case FIRE_TRAP_STATE_LOAD_PLTT:
        trapsEnv->spriteResources[TRAP_RESOURCES][SPRITE_RESOURCE_PLTT] = SpriteResourceCollection_AddPalette(trapsEnv->spriteResourceCollection[TRAP_RESOURCES][SPRITE_RESOURCE_PLTT], NARC_INDEX_DATA__UG_TRAP, ember_fire_NCLR, FALSE, 0, NNS_G2D_VRAM_TYPE_2DMAIN, 7, HEAP_ID_FIELD1);
        ctx->state++;
        break;
    case FIRE_TRAP_STATE_LOAD_CELL:
        BrightnessController_StartTransition(1, 0, 10, GX_BLEND_PLANEMASK_BG0, BRIGHTNESS_MAIN_SCREEN);

        if (trapsEnv->triggeredTrapIDClient == TRAP_FIRE) {
            narcMemberIdx = fire_cell_NCER;
        } else {
            narcMemberIdx = ember_cell_NCER;
        }

        trapsEnv->spriteResources[TRAP_RESOURCES][SPRITE_RESOURCE_CELL] = SpriteResourceCollection_Add(trapsEnv->spriteResourceCollection[TRAP_RESOURCES][SPRITE_RESOURCE_CELL], NARC_INDEX_DATA__UG_TRAP, narcMemberIdx, FALSE, 0, SPRITE_RESOURCE_CELL, HEAP_ID_FIELD1);
        ctx->state++;
        break;
    case FIRE_TRAP_STATE_LOAD_ANIM:
        if (trapsEnv->triggeredTrapIDClient == TRAP_FIRE) {
            narcMemberIdx = fire_anim_NANR;
        } else {
            narcMemberIdx = ember_anim_NANR;
        }

        trapsEnv->spriteResources[TRAP_RESOURCES][SPRITE_RESOURCE_ANIM] = SpriteResourceCollection_Add(trapsEnv->spriteResourceCollection[TRAP_RESOURCES][SPRITE_RESOURCE_ANIM], NARC_INDEX_DATA__UG_TRAP, narcMemberIdx, FALSE, 0, SPRITE_RESOURCE_ANIM, HEAP_ID_FIELD1);
        ctx->state++;
        break;
    case FIRE_TRAP_STATE_INIT_SPRITE:
        Traps_InitFireSprite(ctx);
        ctx->state++;
        break;
    case FIRE_TRAP_STATE_PRINT_TUTORIAL:
        ctx->timer++;

        if (ctx->timer > 30) {
            UndergroundTextPrinter_PrintTextInstant(UndergroundMan_GetCommonTextPrinter(), UndergroundCommon_Text_BlowTrapAway, FALSE, NULL);
            GX_SetMasterBrightness(-4);

            ctx->state = FIRE_TRAP_STATE_MAIN;
            ctx->messageTimer = 0;
        }
        break;
    case FIRE_TRAP_STATE_MAIN:
        G2_SetBlendAlpha(GX_BLEND_PLANEMASK_OBJ, GX_BLEND_PLANEMASK_BG0, 14, 7);

        if (Traps_ProcessFlame(trapsEnv->fieldSystem->bgConfig, ctx)) {
            if (ctx->isTool) {
                ctx->state = FIRE_TRAP_STATE_TOOL_STEP_BACK;
            } else {
                CommSys_SendMessage(41);
                ctx->state = FIRE_TRAP_STATE_WAIT_FOR_END;
            }
        }

        if (ctx->messageTimer < 60) {
            ctx->messageTimer++;

            if (ctx->messageTimer == 60) {
                UndergroundTextPrinter_EraseMessageBoxWindow(UndergroundMan_GetCommonTextPrinter());
            }
        }
        break;
    case FIRE_TRAP_STATE_WAIT_FOR_END:
        UndergroundTextPrinter_EraseMessageBoxWindow(UndergroundMan_GetCommonTextPrinter());
        break;
    case FIRE_TRAP_STATE_END_UNUSED:
        Traps_EndFireTrapEffectClient(CommSys_CurNetId(), ctx->isTool);
        break;
    case FIRE_TRAP_STATE_TOOL_STEP_BACK:
        CommPlayerMan_ResumeFieldSystemWithContextBit(PAUSE_BIT_TRAPS);
        ctx->isTool = 0;
        Traps_StepBackFromTool(ctx->toolInitialDir);
        ctx->timer = 0;
        ctx->state = FIRE_TRAP_STATE_TOOL_WAIT_THEN_END;
        break;
    case FIRE_TRAP_STATE_TOOL_WAIT_THEN_END:
        ctx->timer++;

        if (ctx->timer > 8) {
            CommSys_SendMessage(41);
            ctx->state = FIRE_TRAP_STATE_WAIT_FOR_END;
        }
        break;
    }
}

void Traps_StartFireTrapClientTask(BgConfig *unused, BOOL isTool, int toolInitialDir)
{
    FireTrapContext *ctx = Heap_AllocAtEnd(HEAP_ID_FIELD1, sizeof(FireTrapContext));
    MI_CpuFill8(ctx, 0, sizeof(FireTrapContext));

    ctx->isTool = isTool;
    ctx->toolInitialDir = toolInitialDir;

    trapsEnv->currentTrapContext = ctx;
    trapsEnv->trapEffectTask = SysTask_Start(Traps_FireTrapClientTask, ctx, 100);
}

void Traps_FireTrapEffectClient(int netID, BOOL isTool, int toolInitialDir)
{
    UndergroundPlayer_UpdateStatus(netID, PLAYER_STATUS_IMMOBILIZED_BY_TRAP);

    if (CommSys_CurNetId() == netID) {
        Traps_StartFireTrapClientTask(trapsEnv->fieldSystem->bgConfig, isTool, toolInitialDir);
    }
}

void Traps_FireTrapEffectServer(int netID);

void Traps_EndFireTrapEffectClient(int netID, BOOL allowToolStepBack);

void Traps_AlertTrapClientTask(SysTask *sysTask, void *data);

void Traps_StartAlertTrapClientTask(BgConfig *unused, BOOL isTool, int toolInitialDir);

void Traps_AlertTrapEffectClient(int netID, BOOL isTool, int toolInitialDir);

void Traps_AlertTrapEffectServer(int netID);

void Traps_EndAlertTrapEffectClient(int netID, BOOL allowToolStepBack);

// returns true when done
BOOL TouchRadar_DrawEffects(BgConfig *unused, TouchRadarContext *ctx);

void TouchRadar_InitSprites(TouchRadarContext *unused);

void TouchRadar_Task(SysTask *sysTask, void *data);

void TouchRadar_StartTask(FieldSystem *fieldSystem, int touchedTileX, int touchedTileZ, int touchX, int touchY, u8 *trapResults, int trapResultCount, u8 *miningSpotResults, int miningSpotResultCount, u8 *buriedSphereResults, int buriedSphereResultCount);

void Traps_LinkSpinTask(SysTask *sysTask, void *data);

void Traps_StartLinkSpinTask(int netID, enum Trap trapID);

void Traps_StopLinkSpin(int netID);

void Traps_StopAllLinkSpinTasks(void);
