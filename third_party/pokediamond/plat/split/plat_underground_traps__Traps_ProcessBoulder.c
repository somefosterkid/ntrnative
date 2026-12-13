#include "pch/global_pch.h"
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

int Traps_GetBuriedTrapSetterNetID(BuriedTrap *trap);
void Traps_ResetPlayerTrapsCoordinateOrdering(int netID);
BuriedTrap *Traps_GetTrapAtCoordinates(int x, int z);
OverworldAnimManager *Traps_DrawPlacedTrap(int x, int z, int size, enum Trap trapID);
void Traps_InitRadarSpriteResources(void);
void Traps_DeleteRadarSpriteResources(void);
void Traps_RemovePlacedTrapCurrentPlayer(BuriedTrap *trap);
void SendTrapRadarResults(void);
void Traps_StartTrapEffectServer(int netID, enum Trap trapID);
void Traps_EndTrapEffectServer(int netID, enum Trap trapID);
void Traps_ReverseTrapEffectServer(int netID);
void Traps_ConfuseTrapEffectServer(int netID);
void Traps_SmokeTrapEffectServer(int netID);
void Traps_LeafTrapEffectServer(int netID);
void Traps_HurlTrapRightEffectServer(int netID);
void Traps_HurlTrapLeftEffectServer(int netID);
void Traps_HurlTrapUpEffectServer(int netID);
void Traps_HurlTrapDownEffectServer(int netID);
void Traps_MoveTrapRightEffectServer(int netID);
void Traps_MoveTrapLeftEffectServer(int netID);
void Traps_MoveTrapUpEffectServer(int netID);
void Traps_MoveTrapDownEffectServer(int netID);
void Traps_MoveTrapEffectServer(int netID);
void Traps_DummyServer(int netID);
void Traps_EndMoveTrapEffectClient(int netID, BOOL unused);
void Traps_ForceEndMoveTrapEffectClient(int netID, BOOL unused);
void Traps_StartTrapEffectClient(int netID, enum Trap trapID, BOOL isTool, int toolInitialDir);
void Traps_ReverseTrapEffectClient(int netID, BOOL isTool, int toolInitialDir);
void Traps_ConfuseTrapEffectClient(int netID, BOOL isTool, int toolInitialDir);
void Traps_SmokeTrapEffectClient(int netID, BOOL isTool, int toolInitialDir);
void Traps_HurlTrapRightEffectClient(int netID, BOOL isTool, int toolInitialDir);
void Traps_HurlTrapLeftEffectClient(int netID, BOOL isTool, int toolInitialDir);
void Traps_HurlTrapUpEffectClient(int netID, BOOL isTool, int toolInitialDir);
void Traps_HurlTrapDownEffectClient(int netID, BOOL isTool, int toolInitialDir);
void Traps_MoveTrapRightEffectClient(int netID, BOOL isTool, int toolInitialDir);
void Traps_MoveTrapLeftEffectClient(int netID, BOOL isTool, int toolInitialDir);
void Traps_MoveTrapUpEffectClient(int netID, BOOL isTool, int toolInitialDir);
void Traps_MoveTrapDownEffectClient(int netID, BOOL isTool, int toolInitialDir);
void Traps_DummyClient(int netID, BOOL isTool, int toolInitialDir);
void Traps_LeafTrapEffectClient(int netID, BOOL isTool, int toolInitialDir);
void Traps_EndSmokeTrapEffectClient(int netID, BOOL allowToolStepBack);
void Traps_EndLeafTrapEffectClient(int netID, BOOL allowToolStepBack);
void Traps_EndAlterMovementTrapEffectClient(int netID, BOOL unused);
void Traps_ForceEndAlterMovementTrapEffectClient(int netID, BOOL unused);
BuriedTrap *Traps_Dummy(BuriedTrap *trap);
void Traps_StartMoveTrapClientTask(FieldSystem *fieldSystem, int netID, int dir, BOOL isHurlTrap);
void Traps_StartSmokeTrapClientTask(FieldSystem *fieldSystem, BOOL isTool, int toolInitialDir);
BOOL Traps_ClearSmoke(int x, int y, u8 *tilemap);
void Traps_SmokeTrapClientTask(SysTask *sysTask, void *data);
void Traps_ResetSmokeTrapTouchCoords(SmokeTrapContext *ctx);
void Traps_StartAlterMovementTrapClientTask(BOOL isReverseTrap);
void Traps_StartLeafTrapClientTask(FieldSystem *fieldSystem, BOOL isTool, int toolInitialDir);
BOOL Traps_ProcessLeaves(BgConfig *unused, LeafTrapContext *ctx);
void Traps_InitSpriteResources(void);
void Traps_DeleteSpritesAndResources(int spriteCount);
void Traps_InitLeafSprites(int leafCount);
void Traps_InitBubbles(BubbleTrapContext *ctx);
void Traps_InitBubbleSprites(BubbleTrapContext *ctx);
BOOL Traps_ProcessBubbles(BgConfig *unused, BubbleTrapContext *ctx);
void Traps_BubbleTrapEffectClient(int netID, BOOL isTool, int toolInitialDir);
void Traps_BubbleTrapEffectServer(int netID);
void Traps_EndBubbleTrapEffectClient(int netID, BOOL allowToolStepBack);
void Traps_EndMoveTrapEffectServer(int netID);
void Traps_EndAlteredMovementTrapEffectServer(int netID);
void Traps_ForceEndHoleTrapEffectClient(int netID, BOOL isTool);
void EscapeHole(int netID);
void Traps_EndHoleTrapEffectClient(int netID, BOOL unused);
void Traps_PitTrapEffectClient(int netID, BOOL isTool, int toolInitialDir);
void Traps_HoleTrapEffectClient(int netID, BOOL isTool, int toolInitialDir);
void Traps_EndHoleTrapEffectServer(int netID);
void Traps_PitTrapEffectServer(int netID);
void Traps_HoleTrapEffectServer(int netID);
void Traps_RockTrapEffectClient(int netID, BOOL isTool, int toolInitialDir);
void Traps_EndRockTrapEffectClient(int netID, BOOL allowToolStepBack);
void Traps_RockTrapEffectServer(int netID);
void Traps_FireTrapEffectClient(int netID, BOOL isTool, int toolInitialDir);
void Traps_EndFireTrapEffectClient(int netID, BOOL allowToolStepBack);
void Traps_FireTrapEffectServer(int netID);
void Traps_AlertTrapEffectClient(int netID, BOOL isTool, int toolInitialDir);
void Traps_EndAlertTrapEffectClient(int netID, BOOL allowToolStepBack);
void Traps_AlertTrapEffectServer(int netID);
void Traps_StartLinkSpinTask(int netID, enum Trap trapID);
void Traps_StopAllLinkSpinTasks(void);

/* dp81: D/P keeps this TU's statics in one .bss block at ov18_022513A0 (the unk_ gaps are other statics of D/P's TU) */
extern struct DPStatics_ov18_022513A0 {
    unsigned char unk_00[4];
    TrapsEnv *trapsEnv;
} ov18_022513A0;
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


BOOL Traps_ProcessBoulder(BgConfig *unused, RockTrapContext *ctx)
{
    VecFx32 position;

    switch (ctx->subState) {
    case ROCK_TRAP_SUBSTATE_DRAW_SHADOW:
        ctx->timer = 0;
        int x = PlayerAvatar_GetXPos(ov18_022513A0.trapsEnv->fieldSystem->playerAvatar);
        int z = PlayerAvatar_GetZPos(ov18_022513A0.trapsEnv->fieldSystem->playerAvatar);
        ctx->shadowManager = ov5_DrawGrowingFloorTexture(ov18_022513A0.trapsEnv->fieldSystem, x, z, 5, FLOOR_TEXTURE_BLACK_CIRCLE);
        ctx->subState = ROCK_TRAP_SUBSTATE_INIT_BOULDER_FALL;
        Sound_PlayEffect(SEQ_SE_DP_FW466_sseq);
        break;
    case ROCK_TRAP_SUBSTATE_INIT_BOULDER_FALL:
        ctx->timer++;

        if (ctx->timer > 20) {
            ctx->subState = ROCK_TRAP_SUBSTATE_BOULDER_FALLING;
            ctx->boulderYPos = 0;
            ctx->boulderFallSpeed = 5;
            Sprite_SetAnim(ov18_022513A0.trapsEnv->sprites[0], ROCK_TRAP_ANIM_BOULDER);
        }
        break;
    case ROCK_TRAP_SUBSTATE_BOULDER_FALLING:
        position.x = BOULDER_XPOS * FX32_ONE;
        position.y = ctx->boulderYPos * FX32_ONE;

        Sprite_SetPosition(ov18_022513A0.trapsEnv->sprites[0], &position);
        Sprite_SetDrawFlag(ov18_022513A0.trapsEnv->sprites[0], TRUE);

        if (ctx->boulderYPos > 65) {
            ctx->subState = ROCK_TRAP_SUBSTATE_MAIN;
            Sound_PlayEffect(SEQ_SE_DP_FW452_sseq);

            if (ov18_022513A0.trapsEnv->triggeredTrapIDClient == TRAP_ROCKFALL) {
                ctx->boulderDamage = -1;
            } else {
                ctx->boulderDamage = 5;
            }

            if (ctx->shadowManager) {
                OverworldAnimManager_Finish(ctx->shadowManager);
                ctx->shadowManager = NULL;
            }
        } else {
            ctx->boulderYPos += ctx->boulderFallSpeed;
            ctx->boulderFallSpeed += 3;
        }
        break;
    case ROCK_TRAP_SUBSTATE_MAIN:
        if (gSystem.touchPressed) {
            fx32 xDistance = (gSystem.touchX - BOULDER_XPOS) * FX32_ONE;
            fx32 yDistance = (gSystem.touchY - ctx->boulderYPos) * FX32_ONE;
            fx32 distance = FX_Mul(xDistance, xDistance) + FX_Mul(yDistance, yDistance);
            distance = FX_Sqrt(distance);

            if (distance < BOULDER_RADIUS * FX32_ONE) {
                ctx->boulderShakeDisplacement = 3;
                Sound_PlayEffect(SEQ_SE_DP_UG_023_sseq);
                ctx->boulderDamage++;

                if (ctx->boulderDamage % 3 == 2) {
                    int boulderDamageStage = ctx->boulderDamage / 3;

                    SpriteTransfer_ReplaceCharData(ctx->boulderSpriteResources[0], ctx->boulderSpriteResources[boulderDamageStage + 1]);
                    ctx->timer = 0;
                    ctx->subState = ROCK_TRAP_SUBSTATE_DAMAGE_BOULDER;
                }
            }
        }

        if (ctx->boulderDamage > 15) {
            ctx->timer = 0;
            ctx->subState = ROCK_TRAP_SUBSTATE_BOULDER_COLLAPSE;
            ctx->boulderShakeDisplacement = 0;
        }

        if (ctx->boulderShakeDisplacement != 0) {
            if (ctx->boulderShakeDisplacement < 0) {
                ctx->boulderShakeDisplacement++;
            }

            ctx->boulderShakeDisplacement = 0 - ctx->boulderShakeDisplacement;
        }

        position.x = (BOULDER_XPOS + ctx->boulderShakeDisplacement) * FX32_ONE;
        position.y = ctx->boulderYPos * FX32_ONE;

        Sprite_SetPosition(ov18_022513A0.trapsEnv->sprites[0], &position);
        break;
    case ROCK_TRAP_SUBSTATE_DAMAGE_BOULDER:
        if (ctx->timer == 0) {
            Traps_InitBoulderDebris(ctx, ctx->boulderDamage / 3);
        }

        ctx->timer++;
        Traps_UpdateBoulderDebris(ctx);

        if (ctx->timer == 20) {
            ctx->subState = ROCK_TRAP_SUBSTATE_MAIN;
        }

        if (ctx->boulderShakeDisplacement != 0) {
            if (ctx->boulderShakeDisplacement < 0) {
                ctx->boulderShakeDisplacement++;
            }

            ctx->boulderShakeDisplacement = 0 - ctx->boulderShakeDisplacement;
        }

        position.x = (BOULDER_XPOS + ctx->boulderShakeDisplacement) * FX32_ONE;
        position.y = ctx->boulderYPos * FX32_ONE;
        Sprite_SetPosition(ov18_022513A0.trapsEnv->sprites[0], &position);
        break;
    case ROCK_TRAP_SUBSTATE_BOULDER_COLLAPSE:
        if (ctx->timer == 0) {
            Sound_PlayEffect(SEQ_SE_DP_UG_026_sseq);
            SpriteTransfer_ReplaceCharData(ctx->boulderSpriteResources[0], ctx->boulderSpriteResources[6]);

            for (int i = 1; i < 9; i++) {
                Sprite_SetAnim(ov18_022513A0.trapsEnv->sprites[i], ROCK_TRAP_ANIM_DUST_CLOUD);

                position.x = (70 + 12 * i) * FX32_ONE;
                position.y = (ctx->boulderYPos + 39 + i % 2) * FX32_ONE;

                Sprite_SetPosition(ov18_022513A0.trapsEnv->sprites[i], &position);
                Sprite_SetDrawFlag(ov18_022513A0.trapsEnv->sprites[i], TRUE);
            }

            Sprite_SetAnim(ov18_022513A0.trapsEnv->sprites[10], ROCK_TRAP_ANIM_DUST_CLOUD);

            position.x = 100 * FX32_ONE;
            position.y = (ctx->boulderYPos + 21) * FX32_ONE;

            Sprite_SetPosition(ov18_022513A0.trapsEnv->sprites[10], &position);
            Sprite_SetDrawFlag(ov18_022513A0.trapsEnv->sprites[10], TRUE);

            Sprite_SetAnim(ov18_022513A0.trapsEnv->sprites[11], ROCK_TRAP_ANIM_DUST_CLOUD);

            position.x = 122 * FX32_ONE;
            position.y = ctx->boulderYPos * FX32_ONE;

            Sprite_SetPosition(ov18_022513A0.trapsEnv->sprites[11], &position);
            Sprite_SetDrawFlag(ov18_022513A0.trapsEnv->sprites[11], TRUE);
        }

        ctx->timer++;

        position.x = (BOULDER_XPOS - (10 / 2) + (LCRNG_Next() % 10)) * FX32_ONE;
        position.y = ctx->boulderYPos * FX32_ONE;

        Sprite_SetPosition(ov18_022513A0.trapsEnv->sprites[0], &position);
        ctx->boulderYPos += 1;

        if (ctx->timer % 8) {
            Sprite_SetAnim(ov18_022513A0.trapsEnv->sprites[0], ROCK_TRAP_ANIM_BOULDER_COLLAPSE_1 + ctx->timer / 8);
        }

        if (ctx->timer == 75) {
            ctx->subState = ROCK_TRAP_SUBSTATE_END;
        }
        break;
    case ROCK_TRAP_SUBSTATE_END:
        if (ctx->shadowManager) {
            OverworldAnimManager_Finish(ctx->shadowManager);
            ctx->shadowManager = NULL;
        }

        Sprite_SetDrawFlag(ov18_022513A0.trapsEnv->sprites[0], FALSE);
        return TRUE;
    }

    SpriteList_Update(ov18_022513A0.trapsEnv->spriteList);
    return FALSE;
}

void Traps_LoadDamagedBoulderTiles(RockTrapContext *ctx);
