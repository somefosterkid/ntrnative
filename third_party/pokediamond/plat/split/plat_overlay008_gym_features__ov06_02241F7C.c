#include "overlay008/gym_features.h"

#include <nitro.h>
#include <string.h>

#include "constants/field/dynamic_map_features.h"
#include "constants/field/field_effect_renderer.h"
#include "constants/field/map.h"
#include "constants/graphics.h"
#include "constants/scrcmd.h"
#include "constants/sunyshore_gym_buttons.h"
#include "generated/movement_actions.h"
#include "generated/movement_types.h"
#include "generated/object_events_gfx.h"
#include "generated/trainers.h"

#include "struct_decls/map_object.h"
#include "struct_decls/map_object_manager.h"

#include "field/field_system.h"
#include "field/field_system_sub2_t.h"
#include "overlay005/dynamic_terrain_height.h"
#include "overlay005/field_effect_manager.h"
#include "overlay005/fog_manager.h"
#include "overlay005/land_data.h"
#include "overlay005/map_prop.h"
#include "overlay005/map_prop_animation.h"
#include "overlay005/ov5_021F4018.h"
#include "overlay005/ov5_021F47B0.h"
#include "overlay005/ov5_021F5A10.h"
#include "overlay005/veilstone_gym_object_renderer.h"

#include "badges.h"
#include "bg_window.h"
#include "camera.h"
#include "coordinates.h"
#include "field_message.h"
#include "field_system.h"
#include "field_task.h"
#include "heap.h"
#include "map_header_data.h"
#include "map_object.h"
#include "map_object_move.h"
#include "map_tile_behavior.h"
#include "math_util.h"
#include "message.h"
#include "overworld_anim_manager.h"
#include "persisted_map_features.h"
#include "player_avatar.h"
#include "player_move.h"
#include "render_window.h"
#include "save_player.h"
#include "savedata_misc.h"
#include "script_manager.h"
#include "sound_playback.h"
#include "string_gf.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "system.h"
#include "system_vars.h"
#include "terrain_collision_manager.h"
#include "trainer_encounter.h"
#include "trainer_info.h"
#include "trainer_types.h"
#include "unk_020655F4.h"
#include "vars_flags.h"

#include "res/field/props/models/prop_models.naix"
#include "res/text/bank/eterna_city_gym.h"

#define ETERNA_CLOCK_DIAMETER       13
#define ETERNA_CLOCK_LEFT_BOUND     5
#define ETERNA_CLOCK_TOP_BOUND      7
#define ETERNA_CLOCK_RIGHT_BOUND    (ETERNA_CLOCK_LEFT_BOUND + ETERNA_CLOCK_DIAMETER - 1)
#define ETERNA_CLOCK_BOTTOM_BOUND   (ETERNA_CLOCK_TOP_BOUND + ETERNA_CLOCK_DIAMETER - 1)
#define ETERNA_CLOCK_CENTER_X       11
#define ETERNA_CLOCK_CENTER_Z       13
#define ETERNA_GYM_LEFT_FOUNTAIN_X  2
#define ETERNA_GYM_RIGHT_FOUNTAIN_X 20
#define ETERNA_GYM_FOUNTAIN_Z       19
#define ETERNA_GYM_WIDTH            21

#define ETERNA_CLOCK_NO_HOUR_HAND_JUMP \
    {                                  \
        -1, -1, 2                      \
    }

// 0x1559 is close to, but not the closest integer to 1/12 of 0x10000. It is
// used for the hour-positions of the clock hand expect for 3, 6, 9 and 12
// o'clock, which use 0x4000, 0x8000, 0xC000, and 0 respectively.
#define ETERNA_GYM_ONE_HOUR_ROTATION 0x1559
#define ETERNA_GYM_MAX_ROTATION      0x10000

#define VEILSTONE_GYM_OBJECT_LOCALID 0xFD
#define VEILSTONE_NUM_TIRE_STACKS    11
#define VEILSTONE_NUM_PUNCHING_BAGS  9

#define VEILSTONE_OBJ_IS_TIRE_STACK(obj) (MapObject_GetDataAt(obj, 0) == FALSE)

#define VEILSTONE_TILE_FLAG_BAG_CANT_MOVE_THAT_WAY (1 << 0)
#define VEILSTONE_TILE_FLAG_TIRE_STACK_PRESENT     (1 << 1)
#define VEILSTONE_TILE_FLAG_BAG_PAUSE_POINT        (1 << 2)

enum VeilstoneGymAnimationState {
    VEILSTONE_ANIM_STATE_INIT = 0,
    VEILSTONE_ANIM_STATE_KICK_BAG,
    VEILSTONE_ANIM_STATE_START_MOVEMENT,
    VEILSTONE_ANIM_STATE_MOVE_BAG,
    VEILSTONE_ANIM_STATE_TOPPLE_STACK,
    VEILSTONE_ANIM_STATE_REMOVE_STACK,
    VEILSTONE_ANIM_STATE_PREP_CAMERA_TO_PLAYER,
    VEILSTONE_ANIM_STATE_CAMERA_TO_PLAYER,
    VEILSTONE_ANIM_STATE_FINISH_BAG_ANIMATION,
    VEILSTONE_ANIM_STATE_WAIT_FINISH,
    VEILSTONE_ANIM_STATE_FREE,
    NUM_VEILSTONE_ANIM_STATE,
};

#define VEILSTONE_STATE_RESULT_ADVANCE_FRAME 0
#define VEILSTONE_STATE_RESULT_CONTINUE      1
#define VEILSTONE_STATE_RESULT_FINISH        2

#define PASTORIA_WATER_HEIGHT_LOW    0
#define PASTORIA_WATER_HEIGHT_MIDDLE (MAP_OBJECT_TILE_SIZE * 2)
#define PASTORIA_WATER_HEIGHT_HIGH   (MAP_OBJECT_TILE_SIZE * 4)

#define PASTORIA_WATER_PLATE_INDEX 0

#define HEARTHOME_DP_LIFT_HEIGHT_UP   (MAP_OBJECT_TILE_SIZE * 10)
#define HEARTHOME_DP_LIFT_HEIGHT_DOWN 0

#define HEARTHOME_DP_LIFT_PLATE_INDEX 0

#define HEARTHOME_NUM_TRAINER_ROOMS 2
#define HEARTHOME_ROOM_MAX_TRAINERS 16

#define HEARTHOME_ROOM_1_SIZE_X 15
#define HEARTHOME_ROOM_1_SIZE_Z 8
#define HEARTHOME_ROOM_2_SIZE_X 27
#define HEARTHOME_ROOM_2_SIZE_Z 20

#define HEARTHOME_DOOR_ID_CIRCLE   0
#define HEARTHOME_DOOR_ID_SQUARE   1
#define HEARTHOME_DOOR_ID_TRIANGLE 2
#define HEARTHOME_DOOR_ID_SUN      3
#define HEARTHOME_DOOR_ID_DONUT    4
#define HEARTHOME_DOOR_ID_MOOM     5
#define HEARTHOME_DOOR_ID_STAR     6
#define HEARTHOME_DOOR_ID_HEART    7
#define HEARTHOME_DOOR_ID_EXIT     8

#define CANALAVE_XZ_OFFSET           FX32_CONST(8)
#define CANALAVE_DIST_BETWEEN_FLOORS 10

#define CANALAVE_PLATFORM_MOVE_UP    0
#define CANALAVE_PLATFORM_MOVE_DOWN  1
#define CANALAVE_PLATFORM_MOVE_NORTH 2
#define CANALAVE_PLATFORM_MOVE_SOUTH 3
#define CANALAVE_PLATFORM_MOVE_EAST  4
#define CANALAVE_PLATFORM_MOVE_WEST  5

#define SUNYSHORE_PROP_OFFSET FX32_CONST(8)

#define SUNYSHORE_NUM_ROTATION_STATES 4

#define SUNYSHORE_ROOM_1_NUM_GEARS 3
#define SUNYSHORE_ROOM_2_NUM_GEARS 6
#define SUNYSHORE_ROOM_3_NUM_GEARS 13

#define SUNYSHORE_90_DEGREES_ROTATION  F32_DEG_TO_IDX(90)
#define SUNYSHORE_180_DEGREES_ROTATION F32_DEG_TO_IDX(180)
#define SUNYSHORE_ROTATION_STEP        F32_DEG_TO_IDX(5.625)

typedef struct CanalavePlatformPosition {
    u8 x;
    u8 y;
    u8 z;
} CanalavePlatformPosition;

typedef struct CanalaveGymSystem {
    FieldSystem *fieldSystem;
    int floor2PropIndex;
    int floor3PropIndex;
    int floor4PropIndex;
    u8 platformCurrentFloors[CANALAVE_GYM_NUM_PLATFORMS];
    u8 platformsPropIndices[CANALAVE_GYM_NUM_PLATFORMS];
    CanalavePlatformPosition platformPositions[CANALAVE_GYM_NUM_PLATFORMS];
    int platformModelIDs[CANALAVE_GYM_NUM_PLATFORMS];
    u8 movingPlatform;
    fx32 destination;
    int movementDir;
} CanalaveGymSystem;

typedef struct SunyshoreGymSystem {
    FieldSystem *fieldSystem;
    u8 propIndices[SUNYSHORE_ROOM_3_NUM_GEARS];
    u8 roomID;
    u8 numGears;
    u8 rotationState;
    u16 buttonType;
    u16 rotationProgress;
    u16 rotationGoal;
} SunyshoreGymSystem;

typedef struct SunyshoreGymGearSetup {
    int modelID;
    u8 x;
    u8 y;
    u8 z;
    u8 initialRotation : 2;
    u8 turnsClockwise : 1;
    u8 isVertical : 1;
} SunyshoreGymGearSetup;

typedef struct SunyshoreGymCollisionRegion {
    u8 x;
    u8 z;
    u8 sizeX;
    u8 sizeZ;
} SunyshoreGymCollisionRegion;

typedef struct EternaGymClockTime {
    s16 hour;
    s16 minute;
} EternaGymClockTime;

typedef struct EternaClockHourHandJumpTile {
    s16 x;
    s16 z;
    int isJumpAxisNorthSouth;
} EternaClockHourHandJumpTile;

typedef struct EternaGymClockHand {
    VecFx32 rotation;
    u32 dummyModelID;
    u16 propIndex;
    MapProp *prop;
} EternaGymClockHand;

typedef struct EternaGymSystem {
    fx32 fxHour;
    fx32 fxMinute;
    int rotateHourHand;
    EternaGymClockHand clockHands[2];
    FieldSystem *fieldSystem;
} EternaGymSystem;

typedef struct EternaGymCameraManager {
    int unused;
    int moveXFirst;
    int destX;
    int destZ;
    int startX;
    int startZ;
    int movementDirX;
    int movementDirZ;
    MapObject *cameraObj;
} EternaGymCameraManager;

typedef struct EternaGymClockUpdateManager {
    int state;
    int stateDelay;
    fx32 hourDest;
    fx32 minuteDest;
    FieldSystem *fieldSystem;
    EternaGymClockPersistedFeature *eternaClockPersisted;
    EternaGymSystem *gymSystem;
    EternaGymCameraManager cameraMan;
    u32 printerID;
    Window *window;
    MessageLoader *msgLoader;
    String *msgBuf;
} EternaGymClockUpdateManager;

typedef struct VeilstoneGymMapObjectManager {
    int x;
    int z;
    MapObject *mapObj;
    OverworldAnimManager *animManager;
} VeilstoneGymMapObjectManager;

typedef struct VeilstoneGymPunchingBag {
    int exists;
    int unused;
    VeilstoneGymMapObjectManager obj;
} VeilstoneGymPunchingBag;

typedef struct VeilstoneGymTireStack {
    int exists;
    int unused;
    VeilstoneGymMapObjectManager obj;
} VeilstoneGymTireStack;

typedef struct VeilstoneGymSystem {
    FieldSystem *fieldSystem;
    VeilstoneGymTireStack tireStacks[VEILSTONE_NUM_TIRE_STACKS];
    VeilstoneGymPunchingBag punchingBags[VEILSTONE_NUM_PUNCHING_BAGS];
} VeilstoneGymSystem;

typedef struct VeilstoneGymCameraManager {
    int movementState;
    int unused;
    int bagX;
    int bagZ;
    int playerX;
    int playerZ;
    int destX;
    int destZ;
    int movementDirection;
    int distanceToTravel;
    int traveledDistance;
    BOOL movementFinished;
    MapObject *cameraObj;
    FieldSystem *fieldSystem;
} VeilstoneGymCameraManager;

typedef struct VeilstoneGym_BagAnimation {
    int state;
    int elapsedFrames;
    int direction;
    int bagX;
    int bagZ;
    int traveledCoordinates;
    int moveCamera;
    int distanceToTravel;
    VecFx32 bagPosition;
    fx32 movingSpeed;
    fx32 traveledDistance;
    VeilstoneGymPunchingBag *punchingBag;
    VeilstoneGymTireStack *tireStack;
    VeilstoneGymSystem *gymSystem;
    VeilstoneGymCameraManager cameraMan;
} VeilstoneGym_BagAnimation;

typedef int (*VeilstoneGymAnimationStateFunc)(VeilstoneGym_BagAnimation *);

typedef struct HearthomeGymTrainerRoomLayout {
    enum MapHeaderID mapHeaderID;
    int firstDoorID;
    int numExitDoors;
    int offsetX;
    int offsetZ;
    int sizeX;
    int sizeZ;
} HearthomeGymTrainerRoomLayout;

typedef struct HearthomeGymFog {
    FogManager *fogMan;
    int fogSlope;
    u8 fogR;
    u8 fogG;
    u8 fogB;
    u8 fogAlpha;
    char fogDensity[G3X_FOG_DENSITY_TABLE_SIZE];
} HearthomeGymFog;

typedef struct HearthomeGymTrainerRoomDoor {
    int id;
    s16 x;
    s16 z;
} HearthomeGymTrainerRoomDoor;

typedef struct HearthomeGymSystem HearthomeGymSystem;

typedef struct HearthomeGymTrainer {
    int initialized;
    int initialDir;
    int unk_08;
    SysTask *emptyTask;
    OverworldAnimManager *animMan;
    MapObject *mapObj;
    HearthomeGymSystem *gymSystem;
} HearthomeGymTrainer;

struct HearthomeGymSystem {
    FieldSystem *fieldSystem;
    HearthomeGymTrainer trainers[HEARTHOME_ROOM_MAX_TRAINERS];
    HearthomeGymFog fog;
    u32 unused;
    SysTask *emptyTask;
};

static void VeilstoneGym_InitMapObjects(VeilstoneGymSystem *gymSystem);
static void VeilstoneGym_ReinitMapObjects(VeilstoneGymSystem *gymSystem);
static void VeilstoneGym_InitCameraManager(FieldSystem *fieldSystem, VeilstoneGym_BagAnimation *bagAnim, VeilstoneGymMapObjectManager *bagObj, int direction);
static void VeilStoneGym_ReturnCameraFocusToPlayer(VeilstoneGym_BagAnimation *bagAnim);
static BOOL VeilstoneGym_CheckIfCameraMovementFinished(VeilstoneGym_BagAnimation *bagAnim);
static BOOL VeilstoneGym_CheckIfCameraNeedsToMove(VeilstoneGym_BagAnimation *bagAnim, VeilstoneGymMapObjectManager *obj, int direction);
static void VeilstoneGym_PrepareForCameraMovement(VeilstoneGym_BagAnimation *bagAnim, BOOL reverseDirection);
static void VeilstoneGym_MoveCamera(VeilstoneGym_BagAnimation *bagAnim, enum MovementAction movementAction);
static void VeilstoneGym_UpdateCamera(VeilstoneGym_BagAnimation *bagAnim, fx32 speed);

static BOOL PastoriaGym_PressOrangeButton(FieldTask *taskMan);
static BOOL PastoriaGym_PressGreenButton(FieldTask *taskMan);
static BOOL PastoriaGym_PressBlueButton(FieldTask *taskMan);
static void PastoriaGym_UpdateButtonAnimations(const u8 pressedButton, MapPropAnimationManager *mapPropAnimMan);
BOOL HearthomeGymDP_RaiseLift(FieldTask *taskMan);
BOOL HearthomeGymDP_LowerLift(FieldTask *taskMan);

static void HearthomeGym_EmptyTask(SysTask *task, void *data);
static void HearthomeGym_InitFog(HearthomeGymSystem *gymSystem);
static void HearthomeGym_InitTrainers(HearthomeGymSystem *gymSystem);
static void HearthomeGym_FreeTrainers(HearthomeGymSystem *gymSystem);
static void HearthomeGym_EmptyTrainerTask(SysTask *task, void *data);

BOOL FieldTask_CanalaveGym_MovePlatformUpDown(FieldTask *taskMan);
BOOL FieldTask_CanalaveGym_MovePlatformEastWest(FieldTask *taskMan);
BOOL FieldTask_CanalaveGym_MovePlatformNorthSouth(FieldTask *taskMan);

static BOOL FieldTask_SunyshoreGym_RotateGears(FieldTask *task);

u8 CanalaveGym_CheckIfPlatformInPositionB(const u8 index, const int platformStates);

void CanalaveGym_TogglePlatformState(const u8 index, int *platformStates);

void PastoriaGym_PressButton(FieldSystem *fieldSystem);

BOOL PastoriaGym_DynamicMapFeaturesCheckCollision(FieldSystem *fieldSystem, const int tileX, const int tileZ, const fx32 height, BOOL *isColliding);

BOOL PastoriaGym_PressOrangeButton(FieldTask *taskMan);

BOOL PastoriaGym_PressGreenButton(FieldTask *taskMan);

BOOL PastoriaGym_PressBlueButton(FieldTask *taskMan);

void PastoriaGym_DynamicMapFeaturesInit(FieldSystem *fieldSystem);

void PastoriaGym_UpdateButtonAnimations(const u8 pressedButton, MapPropAnimationManager *mapPropAnimMan);

void GymDummy(void);

void HearthomeGym_MoveLift(FieldSystem *fieldSystem);

BOOL HearthomeGymDP_RaiseLift(FieldTask *taskMan);

BOOL HearthomeGymDP_LowerLift(FieldTask *taskMan);

// clang-format off
extern const u8 sCanalaveGymCollisionMaps[4][MAP_TILES_COUNT_X * MAP_TILES_COUNT_Z];
// clang-format on

static const struct {
    int modelID;
    CanalavePlatformPosition positionA;
    CanalavePlatformPosition positionB;
    u8 floorA;
    u8 floorB;
    u16 startInPositionB;
} sCanalavePlatformPaths[CANALAVE_GYM_NUM_PLATFORMS] = {
    {
        .modelID = canalave_gym_platform_red_nsbmd,
        .positionA = { .x = 16, .y = 0, .z = 9 },
        .positionB = { .x = 16, .y = 30, .z = 9 },
        .floorA = 0,
        .floorB = 3,
        .startInPositionB = FALSE,
    },
    {
        .modelID = canalave_gym_platform_y_direction_nsbmd,
        .positionA = { .x = 11, .y = 0, .z = 13 },
        .positionB = { .x = 11, .y = 10, .z = 13 },
        .floorA = 0,
        .floorB = 1,
        .startInPositionB = FALSE,
    },
    {
        .modelID = canalave_gym_platform_y_direction_nsbmd,
        .positionA = { .x = 15, .y = 0, .z = 13 },
        .positionB = { .x = 15, .y = 10, .z = 13 },
        .floorA = 0,
        .floorB = 1,
        .startInPositionB = FALSE,
    },
    {
        .modelID = canalave_gym_platform_y_direction_nsbmd,
        .positionA = { .x = 19, .y = 0, .z = 13 },
        .positionB = { .x = 19, .y = 10, .z = 13 },
        .floorA = 0,
        .floorB = 1,
        .startInPositionB = FALSE,
    },
    {
        .modelID = canalave_gym_platform_y_direction_nsbmd,
        .positionA = { .x = 24, .y = 0, .z = 13 },
        .positionB = { .x = 24, .y = 10, .z = 13 },
        .floorA = 0,
        .floorB = 1,
        .startInPositionB = FALSE,
    },
    {
        .modelID = canalave_gym_platform_y_direction_nsbmd,
        .positionA = { .x = 21, .y = 0, .z = 22 },
        .positionB = { .x = 21, .y = 10, .z = 22 },
        .floorA = 0,
        .floorB = 1,
        .startInPositionB = FALSE,
    },
    {
        .modelID = canalave_gym_platform_y_direction_nsbmd,
        .positionA = { .x = 25, .y = 0, .z = 9 },
        .positionB = { .x = 25, .y = 10, .z = 9 },
        .floorA = 0,
        .floorB = 1,
        .startInPositionB = TRUE,
    },
    {
        .modelID = canalave_gym_platform_y_direction_nsbmd,
        .positionA = { .x = 25, .y = 0, .z = 22 },
        .positionB = { .x = 25, .y = 10, .z = 22 },
        .floorA = 0,
        .floorB = 1,
        .startInPositionB = TRUE,
    },
    {
        .modelID = canalave_gym_platform_y_direction_nsbmd,
        .positionA = { .x = 29, .y = 0, .z = 22 },
        .positionB = { .x = 29, .y = 10, .z = 22 },
        .floorA = 0,
        .floorB = 1,
        .startInPositionB = TRUE,
    },
    {
        .modelID = canalave_gym_platform_y_direction_nsbmd,
        .positionA = { .x = 5, .y = 10, .z = 26 },
        .positionB = { .x = 5, .y = 20, .z = 26 },
        .floorA = 1,
        .floorB = 2,
        .startInPositionB = FALSE,
    },
    {
        .modelID = canalave_gym_platform_x_direction_nsbmd,
        .positionA = { .x = 11, .y = 10, .z = 22 },
        .positionB = { .x = 18, .y = 10, .z = 22 },
        .floorA = 1,
        .floorB = 1,
        .startInPositionB = TRUE,
    },
    {
        .modelID = canalave_gym_platform_y_direction_nsbmd,
        .positionA = { .x = 29, .y = 10, .z = 9 },
        .positionB = { .x = 29, .y = 20, .z = 9 },
        .floorA = 1,
        .floorB = 2,
        .startInPositionB = TRUE,
    },
    {
        .modelID = canalave_gym_platform_x_direction_nsbmd,
        .positionA = { .x = 10, .y = 20, .z = 4 },
        .positionB = { .x = 14, .y = 20, .z = 4 },
        .floorA = 2,
        .floorB = 2,
        .startInPositionB = FALSE,
    },
    {
        .modelID = canalave_gym_platform_x_direction_nsbmd,
        .positionA = { .x = 19, .y = 20, .z = 4 },
        .positionB = { .x = 22, .y = 20, .z = 4 },
        .floorA = 2,
        .floorB = 2,
        .startInPositionB = FALSE,
    },
    {
        .modelID = canalave_gym_platform_x_direction_nsbmd,
        .positionA = { .x = 7, .y = 20, .z = 12 },
        .positionB = { .x = 22, .y = 20, .z = 12 },
        .floorA = 2,
        .floorB = 2,
        .startInPositionB = FALSE,
    },
    {
        .modelID = canalave_gym_platform_x_direction_nsbmd,
        .positionA = { .x = 9, .y = 20, .z = 26 },
        .positionB = { .x = 21, .y = 20, .z = 26 },
        .floorA = 2,
        .floorB = 2,
        .startInPositionB = FALSE,
    },
    {
        .modelID = canalave_gym_platform_z_direction_nsbmd,
        .positionA = { .x = 2, .y = 20, .z = 19 },
        .positionB = { .x = 2, .y = 20, .z = 22 },
        .floorA = 2,
        .floorB = 2,
        .startInPositionB = TRUE,
    },
    {
        .modelID = canalave_gym_platform_z_direction_nsbmd,
        .positionA = { .x = 26, .y = 20, .z = 16 },
        .positionB = { .x = 26, .y = 20, .z = 22 },
        .floorA = 2,
        .floorB = 2,
        .startInPositionB = FALSE,
    },
    {
        .modelID = canalave_gym_platform_z_direction_nsbmd,
        .positionA = { .x = 29, .y = 20, .z = 16 },
        .positionB = { .x = 29, .y = 20, .z = 22 },
        .floorA = 2,
        .floorB = 2,
        .startInPositionB = TRUE,
    },
    {
        .modelID = canalave_gym_platform_red_nsbmd,
        .positionA = { .x = 7, .y = 0, .z = 9 },
        .positionB = { .x = 7, .y = 30, .z = 9 },
        .floorA = 0,
        .floorB = 3,
        .startInPositionB = TRUE,
    },
    {
        .modelID = canalave_gym_platform_x_direction_nsbmd,
        .positionA = { .x = 19, .y = 30, .z = 4 },
        .positionB = { .x = 26, .y = 30, .z = 4 },
        .floorA = 3,
        .floorB = 3,
        .startInPositionB = FALSE,
    },
    {
        .modelID = canalave_gym_platform_x_direction_nsbmd,
        .positionA = { .x = 5, .y = 30, .z = 26 },
        .positionB = { .x = 26, .y = 30, .z = 26 },
        .floorA = 3,
        .floorB = 3,
        .startInPositionB = TRUE,
    },
    {
        .modelID = canalave_gym_platform_z_direction_nsbmd,
        .positionA = { .x = 29, .y = 30, .z = 7 },
        .positionB = { .x = 29, .y = 30, .z = 23 },
        .floorA = 3,
        .floorB = 3,
        .startInPositionB = FALSE,
    },
    {
        .modelID = canalave_gym_platform_z_direction_nsbmd,
        .positionA = { .x = 2, .y = 30, .z = 12 },
        .positionB = { .x = 2, .y = 30, .z = 23 },
        .floorA = 3,
        .floorB = 3,
        .startInPositionB = TRUE,
    },
};

void CanalaveGym_UpdatePlatformsVisibility(const CanalaveGymSystem *gymSystem, const BOOL hidden, const int floor);

u8 CanalaveGym_GetPlaformPlayerIsOn(CanalaveGymSystem *gymSystem);

void CanalaveGym_MovePlatform(CanalaveGymSystem *gymSystem, const u8 platformIndex);

void CanalaveGym_UpdateVisibleProps(CanalaveGymSystem *gymSystem, const fx32 platformY);

BOOL FieldTask_CanalaveGym_MovePlatformUpDown(FieldTask *taskMan);

BOOL FieldTask_CanalaveGym_MovePlatformEastWest(FieldTask *taskMan)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(taskMan);
    int *state = FieldTask_GetEnv(taskMan);
    CanalaveGymSystem *gymSystem = fieldSystem->unk_04->dynamicMapFeaturesData;
    MapObject *playerObj = PlayerAvatar_GetMapObject(fieldSystem->playerAvatar);

    switch (*state) {
    case 0:
        if (LocalMapObj_IsAnimationSet(playerObj) == TRUE) {
            LocalMapObj_SetAnimationCode(playerObj, MOVEMENT_ACTION_PAUSE_ANIMATION);

            Sound_PlayEffect(SEQ_SE_DP_ELEBETA_sseq);
            (*state)++;
        }
        break;
    case 1: {
        int platformPropID = gymSystem->platformsPropIndices[gymSystem->movingPlatform];
        MapProp *platformProp = MapPropManager_GetLoadedProp(fieldSystem->mapPropManager, platformPropID);

        VecFx32 platformPos, playerPos;
        platformPos = MapProp_GetPosition(platformProp);
        PlayerAvatar_GetPosPtr(fieldSystem->playerAvatar, &playerPos);
        platformPos.x = playerPos.x;

        if (gymSystem->movementDir == CANALAVE_PLATFORM_MOVE_EAST) {
            if (platformPos.x >= gymSystem->destination) {
                platformPos.x = gymSystem->destination;

                Sound_StopEffect(SEQ_SE_DP_ELEBETA_sseq, 0);
                (*state)++;
            } else {
                if (LocalMapObj_IsAnimationSet(playerObj) == TRUE) {
                    LocalMapObj_SetAnimationCode(playerObj, MOVEMENT_ACTION_WALK_FASTER_EAST);
                }
            }
        } else if (gymSystem->movementDir == CANALAVE_PLATFORM_MOVE_WEST) {
            if (platformPos.x <= gymSystem->destination) {
                platformPos.x = gymSystem->destination;

                Sound_StopEffect(SEQ_SE_DP_ELEBETA_sseq, 0);
                (*state)++;
            } else {
                if (LocalMapObj_IsAnimationSet(playerObj) == TRUE) {
                    LocalMapObj_SetAnimationCode(playerObj, MOVEMENT_ACTION_WALK_FASTER_WEST);
                }
            }
        } else {
            GF_ASSERT(FALSE);
        }

        MapProp_SetPosition(platformProp, &platformPos);
    } break;
    case 2:
        if (LocalMapObj_IsAnimationSet(playerObj) == TRUE) {
            LocalMapObj_SetAnimationCode(playerObj, MOVEMENT_ACTION_RESUME_ANIMATION);
            (*state)++;
        }
    case 3:
        if (LocalMapObj_CheckAnimationFinished(playerObj) == TRUE) {
            MapObject_ClearHeldMovementIfActive(playerObj);
            Sound_PlayEffect(SEQ_SE_DP_KI_GASYAN_sseq);
            (*state)++;
        }
        break;
    case 4:
        Heap_Free(state);
        return TRUE;
    }

    return FALSE;
}

BOOL FieldTask_CanalaveGym_MovePlatformNorthSouth(FieldTask *taskMan)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(taskMan);
    int *state = FieldTask_GetEnv(taskMan);
    CanalaveGymSystem *gymSystem = fieldSystem->unk_04->dynamicMapFeaturesData;
    MapObject *playerObj = PlayerAvatar_GetMapObject(fieldSystem->playerAvatar);

    switch (*state) {
    case 0:
        if (LocalMapObj_IsAnimationSet(playerObj) == TRUE) {
            LocalMapObj_SetAnimationCode(playerObj, MOVEMENT_ACTION_PAUSE_ANIMATION);

            Sound_PlayEffect(SEQ_SE_DP_ELEBETA_sseq);
            (*state)++;
        }
        break;
    case 1: {
        int platformPropID = gymSystem->platformsPropIndices[gymSystem->movingPlatform];
        MapProp *platformProp = MapPropManager_GetLoadedProp(fieldSystem->mapPropManager, platformPropID);

        VecFx32 platformPos, playerPos;
        platformPos = MapProp_GetPosition(platformProp);
        PlayerAvatar_GetPosPtr(fieldSystem->playerAvatar, &playerPos);
        platformPos.z = playerPos.z;

        if (gymSystem->movementDir == CANALAVE_PLATFORM_MOVE_SOUTH) {
            if (platformPos.z >= gymSystem->destination) {
                platformPos.z = gymSystem->destination;

                Sound_StopEffect(SEQ_SE_DP_ELEBETA_sseq, 0);
                (*state)++;
            } else {
                if (LocalMapObj_IsAnimationSet(playerObj) == TRUE) {
                    LocalMapObj_SetAnimationCode(playerObj, MOVEMENT_ACTION_WALK_FASTER_SOUTH);
                }
            }
        } else if (gymSystem->movementDir == CANALAVE_PLATFORM_MOVE_NORTH) {
            if (platformPos.z <= gymSystem->destination) {
                platformPos.z = gymSystem->destination;

                Sound_StopEffect(SEQ_SE_DP_ELEBETA_sseq, 0);
                (*state)++;
            } else {
                if (LocalMapObj_IsAnimationSet(playerObj) == TRUE) {
                    LocalMapObj_SetAnimationCode(playerObj, MOVEMENT_ACTION_WALK_FASTER_NORTH);
                }
            }
        } else {
            GF_ASSERT(FALSE);
        }

        MapProp_SetPosition(platformProp, &platformPos);
    } break;
    case 2:
        if (LocalMapObj_IsAnimationSet(playerObj) == TRUE) {
            LocalMapObj_SetAnimationCode(playerObj, MOVEMENT_ACTION_RESUME_ANIMATION);
            (*state)++;
        }
        break;
    case 3: {
        MapObject *playerObj = PlayerAvatar_GetMapObject(fieldSystem->playerAvatar);

        if (LocalMapObj_CheckAnimationFinished(playerObj) == TRUE) {
            MapObject_ClearHeldMovementIfActive(playerObj);
            Sound_PlayEffect(SEQ_SE_DP_KI_GASYAN_sseq);
            (*state)++;
        }
    } break;
    case 4:
        Heap_Free(state);
        return TRUE;
    }

    return FALSE;
}

void CanalaveGym_DynamicMapFeaturesInit(FieldSystem *fieldSystem);

BOOL CanalaveGym_CheckIfPlayerOnPlatform(FieldSystem *fieldSystem);

void CanalaveGym_DynamicMapFeaturesFree(FieldSystem *fieldSystem);

BOOL CanalaveGym_DynamicMapFeaturesCheckCollision(FieldSystem *fieldSystem, const int tileX, const int tileZ, const fx32 height, BOOL *isColliding);

extern const SunyshoreGymGearSetup sSunyshoreRoom1Gears[SUNYSHORE_ROOM_1_NUM_GEARS];

extern const SunyshoreGymGearSetup sSunyshoreRoom2Gears[SUNYSHORE_ROOM_2_NUM_GEARS];

extern const SunyshoreGymGearSetup sSunyshoreRoom3Gears[SUNYSHORE_ROOM_3_NUM_GEARS];

extern const SunyshoreGymGearSetup *const sSunyshoreRoomGears[SUNYSHORE_GYM_NUM_ROOMS];

extern const SunyshoreGymCollisionRegion sSunyshoreRoom1CollisionRegions[12];

extern const SunyshoreGymCollisionRegion sSunyshoreRoom2CollisionRegions[18];

extern const SunyshoreGymCollisionRegion sSunyshoreRoom3CollisionRegions[40];

extern const SunyshoreGymCollisionRegion *const sSunyshoreCollisionRegions[SUNYSHORE_GYM_NUM_ROOMS];

extern const u8 sSunyshoreRoom1State0Collisions[6];

extern const u8 sSunyshoreRoom1State1Collisions[6];

extern const u8 sSunyshoreRoom1State2Collisions[6];

extern const u8 sSunyshoreRoom1State3Collisions[6];

extern const u8 sSunyshoreRoom2State0Collisions[11];

extern const u8 sSunyshoreRoom2State1Collisions[11];

extern const u8 sSunyshoreRoom2State2Collisions[11];

extern const u8 sSunyshoreRoom2State3Collisions[11];

extern const u8 sSunyshoreRoom3State0Collisions[14];

extern const u8 sSunyshoreRoom3State1Collisions[14];

extern const u8 sSunyshoreRoom3State2Collisions[14];

extern const u8 sSunyshoreRoom3State3Collisions[14];

static struct {
    int numRegions;
    const u8 *regionsList[SUNYSHORE_NUM_ROTATION_STATES];
} sSunyshoreCollisionLists[SUNYSHORE_GYM_NUM_ROOMS] = {
    {
        .numRegions = 6,
        .regionsList = {
            sSunyshoreRoom1State0Collisions,
            sSunyshoreRoom1State1Collisions,
            sSunyshoreRoom1State2Collisions,
            sSunyshoreRoom1State3Collisions,
        },
    },
    {
        .numRegions = 11,
        .regionsList = {
            sSunyshoreRoom2State0Collisions,
            sSunyshoreRoom2State1Collisions,
            sSunyshoreRoom2State2Collisions,
            sSunyshoreRoom2State3Collisions,
        },
    },
    {
        .numRegions = 14,
        .regionsList = {
            sSunyshoreRoom3State0Collisions,
            sSunyshoreRoom3State1Collisions,
            sSunyshoreRoom3State2Collisions,
            sSunyshoreRoom3State3Collisions,
        },
    },
};

u8 SunyshoreGym_GetNumberOfGearsInRoom(const u8 roomID);

void SunyshoreGym_SetGearRotation(const SunyshoreGymGearSetup *gearSetup, const u8 rotationState, VecFx32 *rotation);

void SunyshoreGym_DynamicMapFeaturesInit(FieldSystem *fieldSystem);

void SunyshoreGym_DynamicMapFeaturesFree(FieldSystem *fieldSystem);

BOOL SunyshoreGym_DynamicMapFeaturesCheckCollision(FieldSystem *fieldSystem, const int tileX, const int tileZ, const fx32 height, BOOL *isColliding);

void SunyshoreGym_PressButton(FieldSystem *fieldSystem, const u8 buttonType);

BOOL FieldTask_SunyshoreGym_RotateGears(FieldTask *task);

extern const u32 sEternaGymClockModelIds[2];

extern const VecFx32 sEternaGymClockHandsCenter[2];

extern const u16 sEternaGymRotationForHour[12];

extern const EternaGymClockTime sEternaGymClockTimes[ETERNA_CLOCK_MAX];

extern const EternaClockHourHandJumpTile sEternaGymHourHandJumpTiles[ETERNA_CLOCK_MAX];

// clang-format off
extern ALIGN_4 const u8 sEternaGymClockCollision[ETERNA_CLOCK_MAX][ETERNA_CLOCK_DIAMETER * ETERNA_CLOCK_DIAMETER];
// clang-format on

extern const u8 sEternaGymFountainCollision[ETERNA_CLOCK_MAX][ETERNA_GYM_WIDTH];

void SetEternaGymFlowerClockState(FieldSystem *fieldSystem, u16 state);

u32 GetEternaGymFlowerClockState(FieldSystem *fieldSystem);

void EternaGym_IncrementClockTime(EternaGymSystem *gymSystem, fx32 step);

void EternaGym_UpdateHandPropRotation(EternaGymClockHand *clockHand);

void EternaGym_UpdateClockHandPositions(EternaGymSystem *gymSystem);

void EternaGym_DynamicMapFeaturesInit(FieldSystem *fieldSystem);

void EternaGym_DynamicMapFeaturesFree(FieldSystem *fieldSystem);

BOOL EternaGym_DynamicMapFeaturesCheckCollision(FieldSystem *fieldSystem, const int tileX, const int tileZ, const fx32 height, BOOL *outIsColliding);

void EternaGym_SetupCameraMoveAwayFromPlayer(FieldSystem *fieldSystem, EternaGymCameraManager *cameraMan, int destX, int destZ);

void EternaGym_SetupCameraMoveFromLastPosition(EternaGymCameraManager *cameraMan, int destX, int destZ);

void EternaGym_SetupCameraMoveReverseOfLast(EternaGymCameraManager *cameraMan);

void EternaGym_SetupCameraMoveToNewPosition(EternaGymCameraManager *cameraMan, int moveXFirst, int destX, int destZ, int movementDirX, int movementDirZ);

void EternaGym_FreeCameraObject(FieldSystem *fieldSystem, EternaGymCameraManager *cameraMan);

BOOL EternaGym_MoveCamera(EternaGymCameraManager *cameraMan);

BOOL EternaGym_UpdateClockHandTimes(EternaGymSystem *gymSystem, const fx32 destHourPos, const fx32 destMinutePos);

BOOL FieldTask_EternaGym_AdvanceClockState(FieldTask *task);

BOOL EternaGym_AdvanceClockState(FieldSystem *fieldSystem, Window *window, MessageLoader *msgLoader, String *msgBuf);

BOOL EternaGym_IsHourHandJumpTile(FieldSystem *fieldSystem, int tileX, int tileZ, int direction);

extern const CoordinatesInt sPunchingBagPositions[VEILSTONE_NUM_PUNCHING_BAGS];

extern const CoordinatesInt sTireStackPositions[VEILSTONE_NUM_TIRE_STACKS];

// clang-format off
// These values determine how punching bags behave at each coordinate on the map
// 0 = Bag can be here, 1 = Bag can not be here
// 2 = Bag can not go north or south from here (unused)
// 3 = Bag can not go west or east from here
// 4 = Bag stops when passing through this position
// 5 = Bag can not go west from here
extern const u8 sVeilstoneTileBehaviors[MAP_TILES_COUNT_X * MAP_TILES_COUNT_Z];
// clang-format on

extern const int sVeilstoneTravelDistanceRequiringCameraMovement[MAX_DIR];

extern const VeilstoneGymAnimationStateFunc sVeilstoneGymBagAnimationStates[NUM_VEILSTONE_ANIM_STATE];

void VeilstoneGym_DynamicMapFeaturesInit(FieldSystem *fieldSystem);

void VeilstoneGym_DynamicMapFeaturesFree(FieldSystem *fieldSystem);

BOOL VeilstoneGym_DynamicMapFeaturesCheckCollision(FieldSystem *fieldSystem, const int tileX, const int tileZ, const fx32 height, BOOL *isColliding);

MapObject *VeilstoneGym_CreateObject(FieldSystem *fieldSystem, int x, int z, BOOL isPunchingBag);

void VeilstoneGym_InitAnimManagerForObject(VeilstoneGymMapObjectManager *objMan, MapObject *mapObj, FieldSystem *fieldSystem);

VeilstoneGymPunchingBag *VeilstoneGym_GetPunchingBagAtPosition(VeilstoneGymSystem *gymSystem, int x, int z);

VeilstoneGymTireStack *VeilstoneGym_GetTireStackAtPosition(VeilstoneGymSystem *gymSystem, int x, int z);

void VeilstoneGym_RemoveTireStack(VeilstoneGymTireStack *tireStack);

void VeilstoneGym_InitMapObjects(VeilstoneGymSystem *gymSystem);

void VeilstoneGym_ReinitMapObjects(VeilstoneGymSystem *gymSystem);

int VeilstoneGym_GetTileBehavior(int x, int z);

u32 VeilstoneGym_GetTileFlags(VeilstoneGymSystem *gymSystem, int x, int z, int direction);

u32 VeilstoneGym_CalculateDistanceBagWillTravel(VeilstoneGymSystem *gymSystem, int x, int z, int direction, int *bagTravelDistance);

BOOL FieldTask_VeilstoneGym_HitPunchingBagNoMovement(FieldTask *taskMan);

BOOL FieldTask_VeilstoneGym_HitPunchingBag(FieldTask *taskMan);

int VeilstoneGym_AnimationState_Init(VeilstoneGym_BagAnimation *bagAnim);

int VeilstoneGym_AnimationState_KickBag(VeilstoneGym_BagAnimation *bagAnim);

int VeilstoneGym_AnimationState_StartMovement(VeilstoneGym_BagAnimation *bagAnim);

int VeilstoneGym_AnimationState_MovePunchingBag(VeilstoneGym_BagAnimation *bagAnim);

int VeilstoneGym_AnimationState_ToppleTireStack(VeilstoneGym_BagAnimation *bagAnim);

int VeilstoneGym_AnimationState_RemoveTireStack(VeilstoneGym_BagAnimation *bagAnim);

int VeilstoneGym_AnimationState_PrepCameraReturnToPlayer(VeilstoneGym_BagAnimation *bagAnim);

int VeilstoneGym_AnimationState_MoveCameraToPlayer(VeilstoneGym_BagAnimation *bagAnim);

int VeilstoneGym_AnimationState_FinishBagAnimation(VeilstoneGym_BagAnimation *bagAnim);

int VeilstoneGym_AnimationState_WaitForAnimationFinished(VeilstoneGym_BagAnimation *bagAnim);

int VeilstoneGym_AnimationState_Free(VeilstoneGym_BagAnimation *bagAnim);

extern const VeilstoneGymAnimationStateFunc sVeilstoneGymBagAnimationStates[NUM_VEILSTONE_ANIM_STATE];

VeilstoneGym_BagAnimation *VeilstoneGym_InitBagAnimation(VeilstoneGymSystem *gymSystem, VeilstoneGymPunchingBag *punchingBag, int direction);

void VeilstoneGym_PlayBagNoMoveAnimation(FieldSystem *fieldSystem, VeilstoneGymSystem *gymSystem, VeilstoneGymPunchingBag *punchingBag, int direction);

void VeilstoneGym_PlayBagMoveAnimation(FieldSystem *fieldSystem, VeilstoneGymSystem *gymSystem, VeilstoneGymPunchingBag *punchingBag, int direction);

BOOL VeilstoneGym_HitPunchingBag(FieldSystem *fieldSystem);

void VeilstoneGym_InitCameraManager(FieldSystem *fieldSystem, VeilstoneGym_BagAnimation *bagAnim, VeilstoneGymMapObjectManager *bagObj, int direction);

void VeilStoneGym_ReturnCameraFocusToPlayer(VeilstoneGym_BagAnimation *bagAnim);

BOOL VeilstoneGym_CheckIfCameraMovementFinished(VeilstoneGym_BagAnimation *bagAnim);

BOOL VeilstoneGym_CheckIfCameraNeedsToMove(VeilstoneGym_BagAnimation *bagAnim, VeilstoneGymMapObjectManager *obj, int direction);

void VeilstoneGym_PrepareForCameraMovement(VeilstoneGym_BagAnimation *bagAnim, BOOL reverseDirection);

void VeilstoneGym_MoveCamera(VeilstoneGym_BagAnimation *bagAnim, enum MovementAction movementAction);

void VeilstoneGym_UpdateCamera(VeilstoneGym_BagAnimation *bagAnim, fx32 speed);

extern const HearthomeGymTrainerRoomLayout sTrainerRoomLayouts[HEARTHOME_NUM_TRAINER_ROOMS];

// clang-format off
// 0 = Clue can be placed there, 1 = Clue can not be placed there
extern const u8 sTrainerRoom1CluePositions[HEARTHOME_ROOM_1_SIZE_X * HEARTHOME_ROOM_1_SIZE_Z];

extern const u8 sTrainerRoom2CluePositions[HEARTHOME_ROOM_2_SIZE_X * HEARTHOME_ROOM_2_SIZE_Z];
// clang-format on

extern const u8 *const sTrainerRoomValidCluePositions[HEARTHOME_NUM_TRAINER_ROOMS];

extern const HearthomeGymTrainerRoomDoor sTrainerRoom1Doors[4];

extern const HearthomeGymTrainerRoomDoor sTrainerRoom2Doors[6];

extern const HearthomeGymTrainerRoomDoor *const sTrainerRoomDoors[HEARTHOME_NUM_TRAINER_ROOMS];

void HearthomeGym_DynamicMapFeaturesInit(FieldSystem *fieldSystem);

void HearthomeGym_DynamicMapFeaturesFree(FieldSystem *fieldSystem);

void HearthomeGym_EmptyTask(SysTask *task, void *data);

void HearthomeGym_InitFog(HearthomeGymSystem *gymSystem);

void HearthomeGym_InitTrainers(HearthomeGymSystem *gymSystem);

void HearthomeGym_FreeTrainers(HearthomeGymSystem *gymSystem);

void HearthomeGym_EmptyTrainerTask(SysTask *task, void *data);

BOOL HearthomeGym_CheckIfPlayerSeesTrainer(FieldSystem *fieldSystem);

BOOL HearthomeGym_SetTrainerPostBattleMovement(FieldSystem *fieldSystem, MapObject *trainerObj);

BOOL HearthomeGym_CheckIfEnteredIncorrectDoor(FieldSystem *fieldSystem, int playerX, int playerZ, int *transitionDir);
