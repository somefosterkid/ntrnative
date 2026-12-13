#include "overlay009/ov9_02249960.h"

#include <nitro.h>
#include <string.h>

#include "constants/colors.h"
#include "constants/distortion_world.h"
#include "constants/field/dynamic_map_features.h"
#include "constants/field/map.h"
#include "constants/fieldmap.h"
#include "constants/graphics.h"
#include "constants/heap.h"
#include "constants/map_object.h"
#include "constants/quadrant.h"
#include "constants/scrcmd.h"
#include "constants/types.h"
#include "generated/movement_actions.h"
#include "generated/movement_types.h"
#include "generated/object_events_gfx.h"
#include "generated/trainer_types.h"

#include "struct_decls/map_object.h"
#include "struct_decls/map_object_manager.h"

#include "field/field_system.h"
#include "field/field_system_sub2_t.h"
#include "overlay005/area_data.h"
#include "overlay005/dist_world_surf_mount_renderer.h"
#include "overlay005/field_effect_manager.h"
#include "overlay005/fieldmap.h"
#include "overlay005/fog_manager.h"
#include "overlay005/land_data.h"
#include "overlay005/land_data_manager_decl.h"
#include "overlay005/map_object_anim_cmd.h"
#include "overlay005/ov5_021EB1A0.h"
#include "overlay005/ov5_021ECE40.h"
#include "overlay005/ov5_021F348C.h"
#include "overlay005/struct_ov5_021ED0A4.h"
#include "overlay009/camera_configuration.h"

#include "bg_window.h"
#include "billboard.h"
#include "camera.h"
#include "field_system.h"
#include "field_task.h"
#include "gfx_box_test.h"
#include "gx_layers.h"
#include "heap.h"
#include "location.h"
#include "map_header_data.h"
#include "map_matrix.h"
#include "map_object.h"
#include "map_object_move.h"
#include "map_tile_behavior.h"
#include "math_util.h"
#include "narc.h"
#include "overworld_anim_manager.h"
#include "persisted_map_features.h"
#include "player_avatar.h"
#include "player_move.h"
#include "resource_collection.h"
#include "savedata_misc.h"
#include "script_manager.h"
#include "simple3d.h"
#include "sound_playback.h"
#include "sprite.h"
#include "sprite_resource.h"
#include "sprite_transfer.h"
#include "sprite_util.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "system_flags.h"
#include "system_vars.h"
#include "unk_020655F4.h"
#include "vars_flags.h"
#include "vram_transfer.h"

#include "res/graphics/field_effects/field_effects.naix"
#include "res/sound/pl_sound_data.naix"

#define DISTORTION_WORLD_CAMERA_BASE_ANGLE_X            -10750
#define DISTORTION_WORLD_CAMERA_BASE_ANGLE_Y            0
#define DISTORTION_WORLD_CAMERA_BASE_ANGLE_Z            0
#define DISTORTION_WORLD_CAMERA_BASE_DISTANCE           0x29AEC1
#define DISTORTION_WORLD_CAMERA_BASE_PROJECTION_MTX     0
#define DISTORTION_WORLD_CAMERA_BASE_FOVY               1473
#define DISTORTION_WORLD_NON_GIRATINA_ROOM_FOV_ADJUST   (0x681 - 0x5c1)
#define DISTORTION_WORLD_CAMERA_BASE_NEAR_CLIP          (FX32_ONE * 150)
#define DISTORTION_WORLD_CAMERA_BASE_FAR_CLIP           (FX32_ONE * 1700)
#define DISTORTION_WORLD_CAMERA_PERSISTED_ANGLES_FACTOR 0x100
#define DISTORTION_WORLD_MIN_Y                          65
#define DISTORTION_WORLD_MAX_Y                          289

#define DISTORTION_WORLD_MAP_COUNT 10

#define GIRATINA_ROOM_TELEPORT_TILE_X            15
#define GIRATINA_ROOM_TELEPORT_TILE_Y            1
#define GIRATINA_ROOM_TELEPORT_TILE_Z            25
#define GIRATINA_ROOM_TELEPORT_SCRIPT_ID         4
#define GIRATINA_ROOM_POST_BATTLE_CYNTHIA_TILE_X 15
#define GIRATINA_ROOM_POST_BATTLE_CYNTHIA_TILE_Y 1
#define GIRATINA_ROOM_POST_BATTLE_CYNTHIA_TILE_Z 15
#define B7F_TELEPORT_TILE_X                      89
#define B7F_TELEPORT_TILE_Y                      65
#define B7F_TELEPORT_TILE_Z                      57
#define B7F_TELEPORT_SCRIPT_ID                   2

#define FIELD_TASK_CONTEXT_MAX_SIZE 128

#define GHOST_PROP_RENDERER_COUNT 34
#define GHOST_PROP_OPACITY_MIN    0
#define GHOST_PROP_OPACITY_MAX    31

#define PLATFORM_PROP_ANIM_TIMING_COUNT 8
#define PLATFORM_PROP_ANIM_DELTA        0x800

#define GIRATINA_SHADOW_EXTERNAL_COUNT 1

#define OBSTACLE_PROP_ANIM_DELTA 2

#define SIMPLE_PROP_MANAGER_ANIMATOR_COUNT 8

#define MOVING_PLATFORM_MAP_COUNT              8
#define MOVING_PLATFORM_MANAGER_ANIMATOR_COUNT 32
#define MOVING_PLATFORM_VIBRATION_Y_DELTA      (FX32_ONE * 3)

#define ELEVATOR_PLATFORM_PATH_COUNT        22
#define ELEVATOR_PLATFORM_PATH_INVALID      ELEVATOR_PLATFORM_PATH_COUNT
#define ELEVATOR_PLATFORM_VIBRATION_Y_DELTA (FX32_ONE * 6)

#define RUNNING_EVENT_DATA_BUFFER_SIZE 160

#define MAP_OBJECT_MANAGER_OBJECT_COUNT 19

#define UXIE_BOULDER_TUTO_ASCEND_Y_DELTA            (FX32_ONE * 2)
#define UXIE_BOULDER_TUTO_ASCEND_Y_TARGET           17
#define UXIE_BOULDER_TUTO_MOVE_TO_BOULDER_Z_DELTA   (FX32_ONE * 1)
#define UXIE_BOULDER_TUTO_MOVE_TO_BOULDER_Z_TARGET  -2
#define UXIE_BOULDER_TUTO_HOVER_STEP_COUNT          8
#define UXIE_BOULDER_TUTO_HOVER_REPEAT_COUNT        3
#define UXIE_BOULDER_TUTO_MOVE_AWAY_Z_DELTA         (FX32_ONE * 1)
#define UXIE_BOULDER_TUTO_MOVE_AWAY_Z_TARGET        1
#define UXIE_BOULDER_TUTO_DESCEND_Y_DELTA_INCREMENT 0x200
#define UXIE_BOULDER_TUTO_DESCEND_Y_DELTA_TARGET    (FX32_ONE * 2)

#define AZELF_BOULDER_TUTO_ASCEND_Y_DELTA            (FX32_ONE * 2)
#define AZELF_BOULDER_TUTO_ASCEND_Y_TARGET           13
#define AZELF_BOULDER_TUTO_DESCEND_Y_DELTA_INCREMENT 0x200
#define AZELF_BOULDER_TUTO_DESCEND_Y_DELTA_TARGET    (FX32_ONE * 2)

#define MESPRIT_BOULDER_TUTO_ASCEND_Y_DELTA            (FX32_ONE * 2)
#define MESPRIT_BOULDER_TUTO_ASCEND_Y_TARGET           9
#define MESPRIT_BOULDER_TUTO_DESCEND_Y_DELTA_INCREMENT 0x200
#define MESPRIT_BOULDER_TUTO_DESCEND_Y_DELTA_TARGET    (FX32_ONE * 2)

#define GIRATINA_ROOM_PLATFORMS_FIRST_GHOST_PROP_GROUP 1
#define GIRATINA_ROOM_PLATFORMS_LAST_GHOST_PROP_GROUP  3

#define GIRATINA_ROOM_SHOW_PLATFORMS_INITIAL_DELAY 36
#define GIRATINA_ROOM_SHOW_PLATFORMS_DELAY         48

#define GIRATINA_ROOM_HIDE_PLATFORMS_INITIAL_DELAY 16
#define GIRATINA_ROOM_HIDE_PLATFORMS_DELAY         48
#define GIRATINA_ROOM_HIDE_PLATFORMS_WAIT_DELAY    8

#define SKY_BACKGROUND_MIN_DARKNESS 0
#define SKY_BACKGROUND_MAX_DARKNESS 12

#define SKY_CLOUD_SPRITE_LIST_CAPACITY 16
#define SKY_CLOUD_RESOURCE_COUNT       7
#define SKY_CLOUD_RESOURCE_BASE_ID     0xFF
#define SKY_CLOUD_PALETTE_COUNT        5
#define SKY_CLOUD_COUNT                9
#define SKY_CLOUD_GROUP_COUNT          4
#define SKY_CLOUD_VIEW_RECT_X          (FX32_ONE * 0)
#define SKY_CLOUD_VIEW_RECT_Y          (FX32_ONE * -512)

#define SPRITE_PALETTE_MAX_TINT_LEVEL 16

#define GIRATINA_ROOM_PLAY_ARRIVAL_INITIAL_Y_OFFSET          ((10 << 4) * FX32_ONE)
#define GIRATINA_ROOM_PLAY_ARRIVAL_INITIAL_SPRITE_DARKNESS   (FX32_ONE * SPRITE_PALETTE_MAX_TINT_LEVEL)
#define GIRATINA_ROOM_PLAY_ARRIVAL_SKY_DARKNESS_DELTA        ((FX32_ONE * 8) / (3 * 30))
#define GIRATINA_ROOM_PLAY_ARRIVAL_SKY_DARKNESS_TARGET       (FX32_ONE * SKY_BACKGROUND_MAX_DARKNESS)
#define GIRATINA_ROOM_PLAY_ARRIVAL_DESCEND_Y_SLOW_THRESHOLD  ((1 << 4) * FX32_ONE)
#define GIRATINA_ROOM_PLAY_ARRIVAL_DESCEND_Y_SLOW_DECREMENT  0x800
#define GIRATINA_ROOM_PLAY_ARRIVAL_DESCEND_Y_FAST_DECREMENT  0x1000
#define GIRATINA_ROOM_PLAY_ARRIVAL_SPRITE_DARKNESS_DECREMENT ((FX32_ONE * 16) / (3 * 30))
#define GIRATINA_ROOM_PLAY_ARRIVAL_WAIT_DELAY                30

#define WATERFALL_B4F_X       104
#define WATERFALL_B4F_Y       170
#define WATERFALL_B4F_START_Z 76
#define WATERFALL_B4F_END_Z   79
#define WATERFALL_B5F_X       104
#define WATERFALL_B5F_Y       128
#define WATERFALL_B5F_START_Z 76
#define WATERFALL_B5F_END_Z   79

#define CASCADE_FINISHING_THRESHOLD (16 * FX32_ONE)

#define CASCADE_DOWN_FIRST_CAMERA_ANGLE_Y_OFFSET         -20
#define CASCADE_DOWN_SECOND_CAMERA_ANGLE_Y_OFFSET        -36
#define CASCADE_DOWN_FIRST_CAMERA_ANGLE_DELAY            32
#define CASCADE_DOWN_INITIAL_SPRITE_ROTATION_STEPS       32
#define CASCADE_DOWN_FIRST_CAMERA_TRANSITION_STEPS       72
#define CASCADE_DOWN_SECOND_CAMERA_TRANSITION_STEPS      32
#define CASCADE_DOWN_FINAL_SPRITE_ROTATION_STEPS         16
#define CASCADE_DOWN_MOUNT_ROTATION_ANGLE_X              (FX32_ONE * -90)
#define CASCADE_DOWN_MOUNT_ROTATION_ANGLE_Y              (FX32_ONE * 180)
#define CASCADE_DOWN_MOUNT_ROTATION_ANGLE_Z              (FX32_ONE * 0)
#define CASCADE_DOWN_FINAL_MOUNT_ROTATION_ANGLE_X        (FX32_ONE * -90)
#define CASCADE_DOWN_FINAL_MOUNT_ROTATION_ANGLE_Y        (FX32_ONE * 0)
#define CASCADE_DOWN_FINAL_MOUNT_ROTATION_ANGLE_Z        (FX32_ONE * 0)
#define CASCADE_DOWN_ORBIT_ANGLE_START                   (FX32_ONE * 90)
#define CASCADE_DOWN_ORBIT_ANGLE                         (FX32_ONE * -70)
#define CASCADE_DOWN_FINAL_ORBIT_ANGLE                   (FX32_ONE * -110)
#define CASCADE_DOWN_ORBIT_ANGLE_END                     270
#define CASCADE_DOWN_ROTATE_MOUNT_POSITION_FIX_X_START   (FX32_ONE * 0)
#define CASCADE_DOWN_ROTATE_MOUNT_POSITION_FIX_Y_START   (FX32_ONE * 0)
#define CASCADE_DOWN_ROTATE_MOUNT_POSITION_FIX_Z_START   (FX32_ONE * 6)
#define CASCADE_DOWN_ROTATE_MOUNT_POSITION_FIX_X         (FX32_ONE * 0)
#define CASCADE_DOWN_ROTATE_MOUNT_POSITION_FIX_Y         (FX32_ONE * 0)
#define CASCADE_DOWN_ROTATE_MOUNT_POSITION_FIX_Z         (FX32_ONE * 4)
#define CASCADE_DOWN_CASCADE_MOUNT_POSITION_FIX_X_START  (FX32_ONE * 0)
#define CASCADE_DOWN_CASCADE_MOUNT_POSITION_FIX_Y_START  (FX32_ONE * 0)
#define CASCADE_DOWN_CASCADE_MOUNT_POSITION_FIX_Z_START  (FX32_ONE * 10)
#define CASCADE_DOWN_FIRST_CASCADE_MOUNT_POSITION_FIX_X  (FX32_ONE * 0)
#define CASCADE_DOWN_FIRST_CASCADE_MOUNT_POSITION_FIX_Y  (FX32_ONE * 0)
#define CASCADE_DOWN_FIRST_CASCADE_MOUNT_POSITION_FIX_Z  (FX32_ONE * -16)
#define CASCADE_DOWN_SECOND_CASCADE_MOUNT_POSITION_FIX_X (FX32_ONE * 0)
#define CASCADE_DOWN_SECOND_CASCADE_MOUNT_POSITION_FIX_Y (FX32_ONE * 0)
#define CASCADE_DOWN_SECOND_CASCADE_MOUNT_POSITION_FIX_Z (FX32_ONE * 6)
#define CASCADE_DOWN_FINAL_MOUNT_POSITION_FIX_X          (FX32_ONE * 0)
#define CASCADE_DOWN_FINAL_MOUNT_POSITION_FIX_Y          (FX32_ONE * 0)
#define CASCADE_DOWN_FINAL_MOUNT_POSITION_FIX_Z          (FX32_ONE * -7)
#define CASCADE_DOWN_FIRST_CASCADE_BOBBING_FIX           (FX32_ONE * -4)
#define CASCADE_DOWN_SECOND_CASCADE_BOBBING_FIX          (FX32_ONE * 4)
#define CASCADE_DOWN_BOBBING_DELTA                       1024
#define CASCADE_DOWN_BOBBING_MAX                         (FX32_ONE * 4)

#define CASCADE_UP_CAMERA_ANGLE_Y_OFFSET                  20
#define CASCADE_UP_INITIAL_SPRITE_ROTATION_STEPS          4
#define CASCADE_UP_CASCADE_STEPS                          16
#define CASCADE_UP_FINAL_SPRITE_ROTATION_STEPS            2
#define CASCADE_UP_MOUNT_ROTATION_ANGLE_X                 (FX32_ONE * -90)
#define CASCADE_UP_MOUNT_ROTATION_ANGLE_Y                 (FX32_ONE * 180)
#define CASCADE_UP_MOUNT_ROTATION_ANGLE_Z                 (FX32_ONE * 0)
#define CASCADE_UP_FINAL_MOUNT_ROTATION_ANGLE_X           (FX32_ONE * 90)
#define CASCADE_UP_FINAL_MOUNT_ROTATION_ANGLE_Y           (FX32_ONE * 0)
#define CASCADE_UP_FINAL_MOUNT_ROTATION_ANGLE_Z           (FX32_ONE * 0)
#define CASCADE_UP_ORBIT_ANGLE_START                      (FX32_ONE * 270)
#define CASCADE_UP_ORBIT_ANGLE                            (FX32_ONE * 110)
#define CASCADE_UP_FINAL_ORBIT_ANGLE                      (FX32_ONE * 70)
#define CASCADE_UP_ORBIT_ANGLE_END                        90
#define CASCADE_UP_ROTATE_MOUNT_POSITION_FIX_X_START      (FX32_ONE * 0)
#define CASCADE_UP_ROTATE_MOUNT_POSITION_FIX_Y_START      (FX32_ONE * 0)
#define CASCADE_UP_ROTATE_MOUNT_POSITION_FIX_Z_START      (FX32_ONE * -7)
#define CASCADE_UP_ROTATE_MOUNT_POSITION_FIX_X            (FX32_ONE * 0)
#define CASCADE_UP_ROTATE_MOUNT_POSITION_FIX_Y            (FX32_ONE * 0)
#define CASCADE_UP_ROTATE_MOUNT_POSITION_FIX_Z            (FX32_ONE * 0)
#define CASCADE_UP_CASCADE_MOUNT_POSITION_FIX_X_START     (FX32_ONE * 0)
#define CASCADE_UP_CASCADE_MOUNT_POSITION_FIX_Y_START     (FX32_ONE * 0)
#define CASCADE_UP_CASCADE_MOUNT_POSITION_FIX_Z_START     (FX32_ONE * -7)
#define CASCADE_UP_CASCADE_MOUNT_POSITION_FIX_X           (FX32_ONE * 0)
#define CASCADE_UP_CASCADE_MOUNT_POSITION_FIX_Y           (FX32_ONE * 0)
#define CASCADE_UP_CASCADE_MOUNT_POSITION_FIX_Z           (FX32_ONE * 17)
#define CASCADE_UP_FINAL_MOUNT_POSITION_FIX_X             (FX32_ONE * 0)
#define CASCADE_UP_FINAL_MOUNT_POSITION_FIX_Y             (FX32_ONE * 0)
#define CASCADE_UP_FINAL_MOUNT_POSITION_FIX_Z             (FX32_ONE * -4)
#define CASCADE_UP_CASCADE_MOUNT_POSITION_FIX_Z_THRESHOLD (FX32_ONE * 10)
#define CASCADE_UP_BOBBING_DELTA                          512
#define CASCADE_UP_BOBBING_MAX                            (FX32_ONE * 4)

#define FOG_OFFSET  0x7600
#define FOG_COLOR   COLOR_BLACK
#define FOG_ALPHA   16
#define FOG_DENSITY 88

#define EDGE_COLOR                 COLOR_DARK_GRAY
#define EDGE_GIRATINA_SHADOW_COLOR GX_RGB(4, 3, 7)

enum FloatingPlatformKind {
    FLOATING_PLATFORM_KIND_FLOOR = 0,
    FLOATING_PLATFORM_KIND_WEST_WALL,
    FLOATING_PLATFORM_KIND_EAST_WALL,
    FLOATING_PLATFORM_KIND_CEILING,
    FLOATING_PLATFORM_KIND_INVALID
};

enum FloatingPlatformJumpTaskState {
    FLOATING_PLATFORM_JUMP_TASK_STATE_INIT = 0,
    FLOATING_PLATFORM_JUMP_TASK_STATE_UPDATE_PLAYER_DIR,
    FLOATING_PLATFORM_JUMP_TASK_STATE_MOVE_PLAYER,
    FLOATING_PLATFORM_JUMP_TASK_STATE_FINISH
};

enum PropKind {
    PROP_KIND_SMALL_PLATFORM = 0,
    PROP_KIND_FLOATING_BLUE_ROCK,
    PROP_KIND_MEDIUM_ELEVATOR_PLATFORM_1,
    PROP_KIND_MEDIUM_ELEVATOR_PLATFORM_2,
    PROP_KIND_MEDIUM_ELEVATOR_PLATFORM_SW,
    PROP_KIND_MEDIUM_MOVING_PLATFORM_1,
    PROP_KIND_MEDIUM_MOVING_PLATFORM_2,
    PROP_KIND_MEDIUM_ELEVATOR_PLATFORM_3,
    PROP_KIND_LARGE_ELEVATOR_PLATFORM_1,
    PROP_KIND_MEDIUM_ELEVATOR_PLATFORM_4,
    PROP_KIND_HORIZONTAL_PLATFORM_1,
    PROP_KIND_VERTICAL_PLATFORM_1,
    PROP_KIND_VERTICAL_PLATFORM_2,
    PROP_KIND_HORIZONTAL_PLATFORM_2,
    PROP_KIND_ROTATED_PLATFORM_EAST,
    PROP_KIND_ROTATED_PLATFORM_WEST,
    PROP_KIND_LARGE_ELEVATOR_PLATFORM_2,
    PROP_KIND_LARGE_ELEVATOR_PLATFORM_3,
    PROP_KIND_LARGE_ELEVATOR_PLATFORM_4,
    PROP_KIND_MEDIUM_ELEVATOR_PLATFORM_5,
    PROP_KIND_GIRATINA_SHADOW,
    PROP_KIND_WATERFALL,
    PROP_KIND_LAND_VINE_FLOWER,
    PROP_KIND_LAND_ROCK,
    PROP_KIND_PORTAL,
    PROP_KIND_COUNT,
    PROP_KIND_INVALID = PROP_KIND_COUNT,
};

enum PropAnimKind {
    PROP_ANIM_KIND_GIRATINA_SHADOW = 0,
    PROP_ANIM_KIND_LAND_VINE_FLOWER,
    PROP_ANIM_KIND_LAND_ROCK,
    PROP_ANIM_KIND_WATERFALL,
    PROP_ANIM_KIND_PORTAL,
    PROP_ANIM_KIND_COUNT,
    PROP_ANIM_KIND_INVALID = PROP_ANIM_KIND_COUNT,
};

enum PlatformPropSoundEffectState {
    PLATFORM_PROP_SFX_STATE_DISAPPEAR = -1,
    PLATFORM_PROP_SFX_STATE_APPEAR = 1,
};

enum ObstaclePropSoundEffectState {
    OBSTACLE_PROP_SFX_STATE_DISAPPEAR = -2,
    OBSTACLE_PROP_SFX_STATE_APPEAR = 2,
};

enum GiratinaShadowPropState {
    GIRATINA_SHADOW_PROP_STATE_SFX = 0,
    GIRATINA_SHADOW_PROP_STATE_MOVE,
    GIRATINA_SHADOW_PROP_STATE_END,
};

enum GiratinaShadowPropSoundEffectKind {
    GIRATINA_SHADOW_PROP_SFX_KIND_NONE = 0,
    GIRATINA_SHADOW_PROP_SFX_KIND_CRY,
    GIRATINA_SHADOW_PROP_SFX_KIND_FLEE,
};

enum FlagCondition {
    FLAG_COND_NONE = 0,
    FLAG_COND_BOULDER_PUZZLE_FALSE,
    FLAG_COND_BOULDER_PUZZLE_TRUE,
    FLAG_COND_WORLD_PROGRESS_EQ,
    FLAG_COND_WORLD_PROGRESS_LEQ,
    FLAG_COND_WORLD_PROGRESS_GEQ,
    FLAG_COND_MANUAL_ADD_ONLY,
    FLAG_COND_GIRATINA_SHADOW,
    FLAG_COND_CYRUS_APPEARANCE,
};

enum MovingPlatformElevatorDirection {
    MOVING_PLATFORM_ELEVATOR_DIR_UP = 0,
    MOVING_PLATFORM_ELEVATOR_DIR_DOWN,
    MOVING_PLATFORM_ELEVATOR_DIR_NONE,
};

enum MovingPlatformMapObjectData {
    MOVING_PLATFORM_MAP_OBJ_DATA_INDEX = 0,
    MOVING_PLATFORM_MAP_OBJ_DATA_MAP_HEADER_ID,
    MOVING_PLATFORM_MAP_OBJ_DATA_EVELATOR_PATH_INDEX,
};

enum ElevatorPlatformState {
    ELEVATOR_PLATFORM_STATE_INIT = 0,
    ELEVATOR_PLATFORM_STATE_VIBRATE,
    ELEVATOR_PLATFORM_STATE_MOVE_FIRST_HALF,
    ELEVATOR_PLATFORM_STATE_CHANGE_MAPS,
    ELEVATOR_PLATFORM_STATE_MOVE_SECOND_HALF,
    ELEVATOR_PLATFORM_STATE_END,
    ELEVATOR_PLATFORM_STATE_CYRUS_B4F_START_ANIMATION,
    ELEVATOR_PLATFORM_STATE_CYRUS_B4F_END_ANIMATION,
    ELEVATOR_PLATFORM_STATE_COUNT,
};

enum ElevatorPlatformHandlerResult {
    ELEVATOR_PLATFORM_HANDLER_RES_CONTINUE = 0,
    ELEVATOR_PLATFORM_HANDLER_RES_LOOP,
    ELEVATOR_PLATFORM_HANDLER_RES_FINISH,
};

enum EventCmdKind {
    EVENT_CMD_SET_MAP_OBJECT_ANIMATION = 0,
    EVENT_CMD_MOVE_PLATFORM,
    EVENT_CMD_ADD_MAP_OBJECT_WITH_LOCAL_ID,
    EVENT_CMD_DELETE_MAP_OBJECT_WITH_LOCAL_ID,
    EVENT_CMD_CASCADE_UP,
    EVENT_CMD_START_SCRIPT,
    EVENT_CMD_SET_DISTORTION_WORLD_PROGRESS,
    EVENT_CMD_SHOW_GIRATINA_SHADOW,
    EVENT_CMD_SET_GIRATINA_ANIMATION_FLAG,
    EVENT_CMD_SET_PUZZLE_FLAG,
    EVENT_CMD_CASCADE_DOWN,
    EVENT_CMD_PLAY_GIRATINA_ARRIVAL,
    EVENT_CMD_SHOW_UXIE_BOULDER_TUTO,
    EVENT_CMD_SHOW_AZELF_BOULDER_TUTO,
    EVENT_CMD_SHOW_MESPRIT_BOULDER_TUTO,
    EVENT_CMD_SHOW_GIRATINA_ROOM_PLATFORMS,
    EVENT_CMD_HIDE_GIRATINA_ROOM_PLATFORMS,
    EVENT_CMD_CLEAR_PUZZLE_FLAG,
    EVENT_CMD_KIND_COUNT,
    EVENT_CMD_END = EVENT_CMD_KIND_COUNT,
};

enum EventCmdHandlerResult {
    EVENT_CMD_HANDLER_RES_CONTINUE = 0,
    EVENT_CMD_HANDLER_RES_LOOP,
    EVENT_CMD_HANDLER_RES_FINISH,
};

enum EventCmdSetMapObjectAnimationState {
    EVENT_CMD_SET_MAP_OBJECT_ANIMATION_STATE_INIT = 0,
    EVENT_CMD_SET_MAP_OBJECT_ANIMATION_STATE_START,
    EVENT_CMD_SET_MAP_OBJECT_ANIMATION_STATE_FINISH,
};

enum EventCmdMovePlatformState {
    EVENT_CMD_MOVE_PLATFORM_STATE_INIT = 0,
    EVENT_CMD_MOVE_PLATFORM_STATE_VIBRATE,
    EVENT_CMD_MOVE_PLATFORM_STATE_MOVE,
    EVENT_CMD_MOVE_PLATFORM_STATE_END,
};

enum EventCmdShowGiratinaShadowState {
    EVENT_CMD_SHOW_GIRATINA_SHADOW_STATE_LOAD = 0,
    EVENT_CMD_SHOW_GIRATINA_SHADOW_STATE_FINISH,
};

enum EventCmdShowUxieBoulderTutoState {
    EVENT_CMD_SHOW_UXIE_BOULDER_TUTO_STATE_INIT = 0,
    EVENT_CMD_SHOW_UXIE_BOULDER_TUTO_STATE_ASCEND,
    EVENT_CMD_SHOW_UXIE_BOULDER_TUTO_STATE_MOVE_TO_BOULDER,
    EVENT_CMD_SHOW_UXIE_BOULDER_TUTO_STATE_HOVER,
    EVENT_CMD_SHOW_UXIE_BOULDER_TUTO_STATE_MOVE_AWAY,
    EVENT_CMD_SHOW_UXIE_BOULDER_TUTO_STATE_DESCEND,
};

enum EventCmdShowAzelfBoulderTutoState {
    EVENT_CMD_SHOW_AZELF_BOULDER_TUTO_STATE_INIT = 0,
    EVENT_CMD_SHOW_AZELF_BOULDER_TUTO_STATE_ASCEND,
    EVENT_CMD_SHOW_AZELF_BOULDER_TUTO_STATE_WAIT_FOR_ANIMATION,
    EVENT_CMD_SHOW_AZELF_BOULDER_TUTO_STATE_DESCEND,
};

enum EventCmdShowMespritBoulderTutoState {
    EVENT_CMD_SHOW_MESPRIT_BOULDER_TUTO_STATE_INIT = 0,
    EVENT_CMD_SHOW_MESPRIT_BOULDER_TUTO_STATE_ASCEND,
    EVENT_CMD_SHOW_MESPRIT_BOULDER_TUTO_STATE_WAIT_FOR_ANIMATION,
    EVENT_CMD_SHOW_MESPRIT_BOULDER_TUTO_STATE_DESCEND,
};

enum EventCmdShowGiratinaRoomPlatformsState {
    EVENT_CMD_SHOW_GIRATINA_ROOM_PLATFORMS_STATE_DO_CAMERA_TRANSITION = 0,
    EVENT_CMD_SHOW_GIRATINA_ROOM_PLATFORMS_STATE_SHOW_PLATFORMS,
};

enum EventCmdHideGiratinaRoomPlatformsState {
    EVENT_CMD_HIDE_GIRATINA_ROOM_PLATFORMS_STATE_INIT = 0,
    EVENT_CMD_HIDE_GIRATINA_ROOM_PLATFORMS_STATE_HIDE_PLATFORMS,
    EVENT_CMD_HIDE_GIRATINA_ROOM_PLATFORMS_STATE_WAIT,
};

enum EventCmdPlayGiratinaArrivalState {
    EVENT_CMD_PLAY_GIRATINA_ARRIVAL_STATE_INIT_MAP_OBJECT = 0,
    EVENT_CMD_PLAY_GIRATINA_ARRIVAL_STATE_INIT_SPRITE_AND_SKY,
    EVENT_CMD_PLAY_GIRATINA_ARRIVAL_STATE_DESCEND,
    EVENT_CMD_PLAY_GIRATINA_ARRIVAL_STATE_BRIGHTEN_SPRITE,
    EVENT_CMD_PLAY_GIRATINA_ARRIVAL_STATE_WAIT,
};

enum EventCmdCascadeDownState {
    EVENT_CMD_CASCADE_DOWN_STATE_INIT = 0,
    EVENT_CMD_CASCADE_DOWN_STATE_ROTATE_PLAYER,
    EVENT_CMD_CASCADE_DOWN_STATE_CASCADE_DOWN,
    EVENT_CMD_CASCADE_DOWN_STATE_FINISH_CASCADING,
    EVENT_CMD_CASCADE_DOWN_STATE_MOVE_AWAY,
};

enum EventCmdCascadeUpState {
    EVENT_CMD_CASCADE_UP_STATE_INIT = 0,
    EVENT_CMD_CASCADE_UP_STATE_ROTATE_PLAYER,
    EVENT_CMD_CASCADE_UP_STATE_CASCADE_DOWN,
    EVENT_CMD_CASCADE_UP_STATE_FINISH_CASCADING,
    EVENT_CMD_CASCADE_UP_STATE_MOVE_AWAY,
};

enum Axis {
    AXIS_X = 0,
    AXIS_Y,
    AXIS_Z,
};

enum CascadeMovementDirection {
    CASCADE_MOVEMENT_DIR_UP = 0,
    CASCADE_MOVEMENT_DIR_DOWN,
};

enum CascadeUpdateResult {
    CASCADE_UPDATE_RES_NOTHING = 0,
    CASCADE_UPDATE_RES_MAP_LOAD_REACHED,
    CASCADE_UPDATE_RES_FINISHING_POS_REACHED,
    CASCADE_UPDATE_RES_FINAL_POS_REACHED,
};

enum SkyKind {
    SKY_NORMAL = 0,
    SKY_GIRATINA_ROOM,
    SKY_GIRATINA_ROOM_DARK,
    SKY_KIND_COUNT,
};

enum MapObjectRotatorValidity {
    MAP_OBJECT_ROTATOR_VALIDITY_OK = 0,
    MAP_OBJECT_ROTATOR_VALIDITY_NEEDS_RESET,
    MAP_OBJECT_ROTATOR_VALIDITY_NEEDS_FREE,
};

enum FloorLoadDirection {
    FLOOR_LOAD_NONE = 0,
    FLOOR_LOAD_PREVIOUS,
    FLOOR_LOAD_NEXT,
};

enum FloorLoadHandlerResult {
    FLOOR_LOAD_HANDLER_RES_CONTINUE = 0,
    FLOOR_LOAD_HANDLER_RES_LOOP,
    FLOOR_LOAD_HANDLER_RES_FINISH,
};

enum FloorLoadNextState {
    FLOOR_LOAD_NEXT_STATE_PREPARE_UNLOAD_ACTIVE = 0,
    FLOOR_LOAD_NEXT_STATE_MOVE_INACTIVE_TO_ACTIVE,
    FLOOR_LOAD_NEXT_STATE_PREPARE_LOAD_INACTIVE,
    FLOOR_LOAD_NEXT_STATE_LOAD_INACTIVE,
    FLOOR_LOAD_NEXT_STATE_FINISH,
    FLOOR_LOAD_NEXT_STATE_COUNT,
};

enum FloorLoadPreviousState {
    FLOOR_LOAD_PREVIOUS_STATE_PREPARE_UNLOAD_INACTIVE = 0,
    FLOOR_LOAD_PREVIOUS_STATE_PREPARE_LOAD_ACTIVE,
    FLOOR_LOAD_PREVIOUS_STATE_LOAD_ACTIVE,
    FLOOR_LOAD_PREVIOUS_STATE_FINISH,
    FLOOR_LOAD_PREVIOUS_STATE_COUNT,
};

enum FallingBoulderDestination {
    FALLING_BOULDER_DEST_B6F = 0,
    FALLING_BOULDER_DEST_CORRECT_PIT,
    FALLING_BOULDER_DEST_WRONG_PIT,
};

typedef struct DistWorldBounds {
    s16 startTileX;
    s16 startTileY;
    s16 startTileZ;
    s16 sizeX;
    s16 sizeY;
    s16 sizeZ;
} DistWorldBounds;

typedef struct DistWorldSkyCloudResourceIDs {
    u8 charResID;
    u8 plttResID;
    u8 cellResID;
    u8 animResID;
} DistWorldSkyCloudResourceIDs;

typedef struct DistWorldSkyClouds {
    SpriteList *spriteList;
    G2dRenderer renderer;
    SpriteResourceCollection *charResColl;
    SpriteResourceCollection *plttResColl;
    SpriteResourceCollection *cellResColl;
    SpriteResourceCollection *animResColl;
    SpriteResource *charRes[SKY_CLOUD_RESOURCE_COUNT];
    SpriteResource *plttRes;
    SpriteResource *cellRes[SKY_CLOUD_RESOURCE_COUNT];
    SpriteResource *animRes[SKY_CLOUD_RESOURCE_COUNT];
    SysTask *updateTask;
} DistWorldSkyClouds;

typedef struct DistWorldSkyBackground {
    s16 darknessLevel;
    s16 renderedDarknessLevel;
    u16 dirty;
    u16 darknessCalculationDisabled;
    u16 basePalette[PALETTE_SIZE];
    u16 currPalette[PALETTE_SIZE];
    u16 baseCloudPalettes[PALETTE_SIZE * SKY_CLOUD_PALETTE_COUNT];
    u16 currCloudPalettes[PALETTE_SIZE * SKY_CLOUD_PALETTE_COUNT];
} DistWorldSkyBackground;

typedef struct DistWorldSkyCloudTemplate {
    int resIDsIndex;
    int group;
    fx32 initialRotAngle;
    fx32 rotAngleOffset;
    int distToCenter;
    fx32 baseRotAngleDelta;
    VecFx32 basePos;
    VecFx32 scale;
} DistWorldSkyCloudTemplate;

typedef struct DistWorldSkyCloudAnimatorUserData {
    DistWorldSystem *system;
    DistWorldSkyCloudTemplate template;
    DistWorldSkyClouds *clouds;
} DistWorldSkyCloudAnimatorUserData;

typedef struct DistWorldSkyCloudAnimator {
    fx32 rotAngle;
    fx32 rotAngleDelta;
    DistWorldSkyCloudAnimatorUserData userData;
    Sprite *sprite;
} DistWorldSkyCloudAnimator;

typedef struct DistWorldMapInfo {
    u32 mapHeaderID;
    u16 mapFileIndex;
    s16 offsetTileX;
    s16 offsetAltitude;
    s16 offsetTileZ;
} DistWorldMapInfo;

typedef struct DistWorldMapInfoFile {
    int count;
    DistWorldMapInfo *infos;
    void *buffer;
} DistWorldMapInfoFile;

typedef struct DistWorldFloatingPlatformTemplate {
    s16 kind;
    u16 distortionWorldAttrID;
    DistWorldBounds bounds;
    u16 tileCountVertical;
    u16 tileCountHorizontal;
} DistWorldFloatingPlatformTemplate;

typedef struct DistWorldFloatingPlatformJumpPointTemplate {
    u16 handlerIndex;
    s16 playerDir;
    int dummy04;
    DistWorldBounds bounds;
    s16 xDisplacement;
    s16 yDisplacement;
    s16 zDisplacement;
    s16 playerSpriteRotAngle;
    s16 movementAnimSteps;
    u16 jumpAxis;
    u16 invertedJump;
    s16 finalFacingDir;
    s16 floatingPlatformKind;
    u16 floatingPlatformIndex;
} DistWorldFloatingPlatformJumpPointTemplate;

typedef struct DistWorldCameraAngleTemplate {
    DistWorldBounds bounds;
    u16 angleX;
    u16 angleY;
    u16 angleZ;
    s16 playerDir;
    s32 transitionSteps;
} DistWorldCameraAngleTemplate;

typedef struct DistWorldGhostPropHeader {
    int templateCount;
    int triggerCount;
    u32 defaultVisiblePropGroups;
} DistWorldGhostPropHeader;

typedef struct DistWorldGhostPropTemplate {
    u32 groupID;
    u16 propKind;
    s16 tileX;
    s16 tileY;
    s16 tileZ;
} DistWorldGhostPropTemplate;

typedef struct DistWorldGhostPropTrigger {
    u32 groupID;
    s16 playerDir;
    s16 showProp;
    DistWorldBounds bounds;
} DistWorldGhostPropTrigger;

typedef struct DistWorldFloatingPlatformManager {
    int currentPlatformIndex;
    int platformCount;
    DistWorldFloatingPlatformTemplate *templates;
    u32 terrainAttributesSize;
    u16 *terrainAttributes;
} DistWorldFloatingPlatformManager;

typedef struct DistWorldMapFileFloatingPlatformJumpPointSection {
    int count;
    DistWorldFloatingPlatformJumpPointTemplate *templates;
} DistWorldMapFileFloatingPlatformJumpPointSection;

typedef struct DistWorldCameraAngleTemplates {
    int count;
    DistWorldCameraAngleTemplate *templates;
} DistWorldCameraAngleTemplates;

typedef struct DistWorldGhostPropData {
    const DistWorldGhostPropHeader *header;
    const DistWorldGhostPropTemplate *templates;
    const DistWorldGhostPropTrigger *triggers;
} DistWorldGhostPropData;

typedef struct DistWorldMapFileHeader {
    int dummy00;
    int floatingPlatformSectionSize;
    int floatingPlatformJumpPointSectionSize;
    int cameraAngleSectionSize;
    int ghostPropSectionSize;
} DistWorldMapFileHeader;

typedef struct DistWorldMapFileFloatingPlatformSection {
    int count;
    DistWorldFloatingPlatformTemplate *templates;
} DistWorldMapFileFloatingPlatformSection;

typedef struct DistWorldMapFileCameraAngleSection {
    int count;
    DistWorldCameraAngleTemplate *templates;
} DistWorldMapFileCameraAngleSection;

typedef struct DistWorldMapFile {
    u32 mapHeaderID;
    DistWorldMapFileFloatingPlatformSection *floatingPlatformSection;
    DistWorldMapFileFloatingPlatformJumpPointSection *floatingPlatformJumpPointSection;
    DistWorldMapFileCameraAngleSection *cameraAngleSection;
    void *ghostPropSection;
    DistWorldMapFileHeader *header;
    void *buffer;
} DistWorldMapFile;

typedef struct DistWorldMainArchive {
    DistWorldMapInfoFile mapInfoFile;
    DistWorldMapFile mapFile;
    DistWorldFloatingPlatformManager floatingPlatformMan;
    DistWorldMapFileFloatingPlatformJumpPointSection floatingPlatformJumpPoints;
    DistWorldCameraAngleTemplates cameraAngleTemplates;
    DistWorldGhostPropData ghostPropData;
    DistWorldMapFile inactiveMapFile;
    DistWorldGhostPropData inactiveGhostPropData;
} DistWorldMainArchive;

typedef struct DistWorldCameraTransition {
    BOOL isActive;
    int stepsRemaining;
    VecFx32 currentAngle;
    VecFx32 angleStep;
} DistWorldCameraTransition;

typedef struct DistWorldCameraManager {
    Camera *camera;
    CameraAngle baseAngle;
    CameraAngle currentAngle;
    CameraAngle targetAngle;
    DistWorldCameraTransition transition;
    SysTask *transitionTask;
} DistWorldCameraManager;

typedef struct DistWorldFloatingPlatformJumpTaskContext {
    int state;
    int stepsRemaining;
    VecFx32 positionIncrementVec;
    fx32 jumpOffsetIndex;
    fx32 positionIncrement;
    VecFx32 accumulatedMovement;
    VecFx32 positionIncrementVecAbs;
    DistWorldFloatingPlatformJumpPointTemplate template;
} DistWorldFloatingPlatformJumpTaskContext;

typedef struct DistWorldFieldTaskContext {
    int dummy00;
    u8 data[FIELD_TASK_CONTEXT_MAX_SIZE];
} DistWorldFieldTaskContext;

typedef struct DistWorldMapObjectRotator {
    s16 finalRotAngle;
    s16 animStepsLeft;
    fx32 currRotAngle;
    fx32 rotAngleDelta;
    fx32 animFrame;
    NNSG3dAnmObj *animObj;
    u16 mapObjGraphicsID;
    u16 mapObjLocalID;
    MapObject *mapObj;
    Billboard *billboard;
} DistWorldMapObjectRotator;

typedef struct DistWorldMapObjectRotatorManager {
    int count;
    DistWorldMapObjectRotator *rotators;
    void *animData;
    void *anim;
    NNSFndAllocator allocator;
} DistWorldMapObjectRotatorManager;

typedef struct DistWorldPropAnimInfo {
    u16 propKind;
    u16 animKind;
    BOOL isStatic;
} DistWorldPropAnimInfo;

typedef struct DistWorldProp3DModel {
    u32 propKind;
    Simple3DModel model;
} DistWorldProp3DModel;

typedef struct DistWorldPropAnimSet {
    u32 animKind;
    void *animSet;
} DistWorldPropAnimSet;

typedef struct DistWorldPropRenderer {
    u16 valid;
    u16 propKind;
    Simple3DRenderObj renderObj;
    Simple3DAnimation animation;
} DistWorldPropRenderer;

typedef struct DistWorldPropRenderBuffers {
    DistWorldProp3DModel models[PROP_KIND_COUNT];
    DistWorldPropAnimSet animSets[PROP_ANIM_KIND_COUNT];
    DistWorldPropRenderer renderers[GHOST_PROP_RENDERER_COUNT];
} DistWorldPropRenderBuffers;

typedef struct DistWorldGhostProp {
    s16 animManIndex;
    s16 mapHeaderID;
    u16 dummy04;
    u16 dummy06;
    DistWorldGhostPropTemplate template;
    DistWorldSystem *system;
} DistWorldGhostProp;

typedef struct DistWorldGhostPropManager {
    u32 hiddenGhostPropGroups;
    s32 templateCount;
    OverworldAnimManager **animMans;
} DistWorldGhostPropManager;

typedef struct DistWorldInactiveFloor {
    int mapHeaderID;
    BOOL valid;
    BOOL ready;
    NARC *dummy0C;
    MapMatrix *mapMatrix;
    AreaDataManager *areaDataMan;
    LandDataManager *landDataMan;
} DistWorldInactiveFloor;

typedef struct DistWorldMovingPlatformPropUserData {
    s16 tileX;
    s16 tileY;
    s16 tileZ;
    u16 propKind;
    BOOL isGiratinaRoomElevator;
    DistWorldSystem *system;
} DistWorldMovingPlatformPropUserData;

typedef struct DistWorldMovingPlatformProp {
    u8 animated;
    u8 hidden;
    u8 opacity;
    u8 animStep;
    VecFx32 pos;
    DistWorldMovingPlatformPropUserData userData;
    DistWorldPropRenderer *renderer;
} DistWorldMovingPlatformProp;

typedef struct DistWorldElevatorPlatformPath {
    u16 index;
    u16 nextIndex;
    s16 finalTileXOffset;
    s16 finalTileYOffset;
    s16 finalTileZOffset;
    s16 changeMapsTileXOffset;
    s16 changeMapsTileYOffset;
    s16 changeMapsTileZOffset;
    VecFx32 posDelta;
    u16 persistedFlagToSet;
    u16 persistedFlagToClear;
} DistWorldElevatorPlatformPath;

typedef struct DistWorldMovingPlatformTemplate {
    u16 index;
    s16 tileX;
    s16 tileY;
    s16 tileZ;
    u16 elevatorPathIndex;
    u16 elevatorDir;
    u32 destIndex;
    u32 propKind;
    u32 persistedFlag;
} DistWorldMovingPlatformTemplate;

typedef struct DistWorldMovingPlatformMapTemplates {
    u32 mapHeaderID;
    const DistWorldMovingPlatformTemplate **templates;
} DistWorldMovingPlatformMapTemplates;

typedef struct DistWorldMovingPlatformPropAnimator {
    u8 valid;
    u8 preventDeletion;
    u16 mapHeaderID;
    DistWorldMovingPlatformTemplate template;
    MapObject *mapObj;
    OverworldAnimManager *animMan;
} DistWorldMovingPlatformPropAnimator;

typedef struct DistWorldMovingPlatformPropManager {
    DistWorldMovingPlatformPropAnimator animators[MOVING_PLATFORM_MANAGER_ANIMATOR_COUNT];
} DistWorldMovingPlatformPropManager;

typedef struct DistWorldCalculationTask {
    SysTask *task;
} DistWorldCalculationTask;

typedef struct DistWorldMapConnections {
    u32 currID;
    u32 prevID;
    u32 nextID;
} DistWorldMapConnections;

typedef struct DistWorldSimplePropTemplate {
    u32 dummy00;
    u16 propKind;
    s16 tileX;
    s16 tileY;
    s16 tileZ;
    u16 flagCond;
    u16 flagCondVal;
} DistWorldSimplePropTemplate;

typedef struct DistWorldSimplePropMapTemplates {
    u32 mapHeaderID;
    const DistWorldSimplePropTemplate *templates;
} DistWorldSimplePropMapTemplates;

typedef struct DistWorldSimplePropAnimator {
    u16 mapHeaderID;
    OverworldAnimManager *animMan;
    DistWorldSimplePropTemplate template;
} DistWorldSimplePropAnimator;

typedef struct DistWorldSimplePropManager {
    DistWorldSimplePropAnimator animators[SIMPLE_PROP_MANAGER_ANIMATOR_COUNT];
} DistWorldSimplePropManager;

typedef struct DistWorldSimplePropUserData {
    DistWorldSystem *system;
    const DistWorldSimplePropAnimator *animator;
} DistWorldSimplePropUserData;

typedef struct DistWorldObjectEvent {
    u16 flagCond;
    u16 flagCondVal;
    u16 rotated;
    u16 rotationAngle;
    ObjectEvent objEvent;
} DistWorldObjectEvent;

typedef struct DistWorldMapObjectEvents {
    u32 mapHeaderID;
    const DistWorldObjectEvent **objEvents;
} DistWorldMapObjectEvents;

typedef struct DistWorldMapObjectManager {
    MapObject *mapObjs[MAP_OBJECT_MANAGER_OBJECT_COUNT];
} DistWorldMapObjectManager;

typedef struct CmdParamsMovePlatform {
    u16 platformIndex;
    u16 movePlayer;
    u16 dummy04;
    s16 finalTileXOffset;
    s16 finalTileYOffset;
    s16 finalTileZOffset;
    VecFx32 posDelta;
} CmdParamsMovePlatform;

typedef struct CmdParamsSetMapObjectAnimation {
    u32 mapObjLocalID;
    enum MovementAction movementAction;
} CmdParamsSetMapObjectAnimation;

typedef struct DistWorldEventCmd {
    enum EventCmdKind kind;
    const void *params;
} DistWorldEventCmd;

typedef struct DistWorldLoadedEvent {
    BOOL running;
    u16 cmdIndex;
    u16 cmdState;
    const DistWorldEventCmd *cmds;
    u8 dataBuf[RUNNING_EVENT_DATA_BUFFER_SIZE];
} DistWorldLoadedEvent;

typedef int (*DistWorldEventCmdHandler)(DistWorldSystem *, FieldTask *, u16 *, const void *);

typedef struct DistWorldEvent {
    s16 tileX;
    s16 tileY;
    s32 tileZ;
    u16 flagCond;
    u16 flagCondVal;
    const DistWorldEventCmd *cmds;
} DistWorldEvent;

typedef struct DistWorldMapEvents {
    u32 mapHeaderID;
    const DistWorldEvent *events;
} DistWorldMapEvents;

typedef struct DistWorldGiratinaShadowTemplate {
    s16 initialTileX;
    s16 initialTileY;
    s16 initialTileZ;
    s8 rotAnglesIndex;
    u8 soundKind;
    VecFx32 scale;
    VecFx32 posDelta;
    int movementAnimSteps;
} DistWorldGiratinaShadowTemplate;

typedef struct DistWorldGiratinaShadowPropRenderer {
    BOOL valid;
    DistWorldPropRenderer *renderer;
    OverworldAnimManager *animMan;
} DistWorldGiratinaShadowPropRenderer;

typedef struct DistWorldInactiveFloorLoader {
    u8 loadDir;
    u8 state;
    u8 loadedMapsCount;
    u8 dummy03;
    int playerPosX;
    int playerPosZ;
    int mapMatrixIndexes[QUADRANT_COUNT];
    DistWorldMovingPlatformPropAnimator *movingPlatformAnimator;
} DistWorldInactiveFloorLoader;

typedef struct DistWorldFloorLoader {
    enum FloorLoadDirection loadDir;
    u16 state;
    u16 loadedMapsCount;
    s16 playerPosX;
    s16 playerPosZ;
    int mapHeaderID;
    int mapMatrixIndexes[QUADRANT_COUNT];
    BOOL waitingToLoadInactive;
    AreaDataManager *areaDataMan;
    DistWorldMovingPlatformPropAnimator *movingPlatformAnimator;
    SysTask *loadTask;
} DistWorldFloorLoader;

struct DistWorldSystem {
    FieldSystem *fieldSystem;
    DistWorldPersistedData *persistedData;
    NARC *mainNARC;
    NARC *attrNARC;
    NARC *etcNARC;
    DistWorldCameraManager cameraMan;
    DistWorldFieldTaskContext fieldTaskCtx;
    DistWorldLoadedEvent loadedEvent;
    DistWorldCalculationTask calculationTask;
    DistWorldMapObjectRotatorManager mapObjRotatorMan;
    DistWorldSkyClouds skyClouds;
    DistWorldPropRenderBuffers propRenderBuffs;
    DistWorldMainArchive mainArchive;
    DistWorldGhostPropManager ghostPropMan;
    DistWorldGhostPropManager inactiveGhostPropMan;
    DistWorldMovingPlatformPropManager movingPlatformPropMan;
    DistWorldSimplePropManager simplePropMan;
    DistWorldMapObjectManager mapObjMan;
    DistWorldInactiveFloorLoader inactiveFloorLoader;
    DistWorldFloorLoader floorLoader;
    DistWorldSkyBackground skyBg;
    DistWorldInactiveFloor inactiveFloor;
    DistWorldGiratinaShadowPropRenderer giratinaShadowPropRenderer;
    GXRgb edgeColorTable[G3X_EDGE_COLOR_TABLE_SIZE];
    u16 playingGiratinaArrival;
    u16 skyKind;
    SysTask *skyPalettesTask;
};

typedef struct DistWorldPlatformProp {
    s8 opacity;
    s8 soundEffectState;
    u16 inView;
    fx32 animProgress;
    fx32 animDelta;
    fx32 yOffset;
    VecFx32 initialPos;
    VecFx32 currentPos;
    DistWorldGhostProp ghostProp;
    DistWorldPropRenderer *renderer;
} DistWorldPlatformProp;

typedef struct DistWorldObstacleProp {
    s8 opacity;
    s8 soundEffectState;
    u16 inView;
    u16 seqIDAppear;
    u16 seqIDDisappear;
    VecFx32 pos;
    VecFx32 dummy14;
    DistWorldGhostProp ghostProp;
    DistWorldPropRenderer *renderer;
} DistWorldObstacleProp;

typedef struct DistWorldElevatorPlatform {
    u8 dir;
    u8 vibrationAnimDone;
    u16 pathIndex;
    u16 state;
    u16 destMapHeaderID;
    u16 nextPathIndex;
    s16 finalPlayerTileX;
    s16 finalPlayerTileY;
    s16 finalPlayerTileZ;
    u16 persistedFlagToSet;
    u16 persistedFlagToClear;
    VecFx32 playerPos;
    VecFx32 posDelta;
    VecFx32 finalPosOffset;
    VecFx32 changeMapsPosOffset;
    VecFx32 currPosOffset;
    fx32 initialPlayerY;
    fx32 initialPassengerY;
    fx32 initialPlatformY;
    fx32 vibrationYDelta;
    u32 vibrationAnimStep;
    DistWorldMovingPlatformPropAnimator *animator;
    MapObject *passengerMapObj;
    SysTask *passengerAnimTask;
} DistWorldElevatorPlatform;

typedef struct CmdRunDataSetMapObjectAnimation {
    int dummy00;
} CmdRunDataSetMapObjectAnimation;

typedef struct CmdRunDataMovePlatform {
    VecFx32 currPosOffset;
    VecFx32 finalPosOffset;
    VecFx32 posDelta;
    DistWorldMovingPlatformPropAnimator *animator;
    fx32 initialPlayerY;
    fx32 initialPlatformY;
    fx32 vibrationYDelta;
    u32 vibrationAnimStep;
} CmdRunDataMovePlatform;

typedef struct CmdParamsAddMapObjWithLocalID {
    u16 mapHeaderID;
    u16 mapObjLocalID;
} CmdParamsAddMapObjWithLocalID;

typedef struct CmdParamsDeleteMapObjWithLocalID {
    u32 mapObjLocalID;
} CmdParamsDeleteMapObjWithLocalID;

typedef struct DistWorldGiratinaShadowPropUserData {
    DistWorldSystem *system;
    DistWorldPropRenderer *renderer;
    DistWorldGiratinaShadowTemplate template;
} DistWorldGiratinaShadowPropUserData;

typedef struct DistWorldGiratinaShadowProp {
    DistWorldGiratinaShadowPropUserData userData;
    u16 state;
    u16 animStopped;
    int movementAnimStep;
    BOOL animFinished;
    Simple3DRotationAngles rotAngles;
} DistWorldGiratinaShadowProp;

typedef struct DistWorldSimpleProp {
    s16 dummy00;
    u16 inView;
    VecFx32 pos;
    VecFx32 dummy10;
    DistWorldSimplePropUserData userData;
    DistWorldPropRenderer *renderer;
} DistWorldSimpleProp;

typedef struct DistWorldBoulderFallLocation {
    u32 mapHeaderID;
    s16 tileX;
    s16 tileZ;
    u32 flagIndex;
} DistWorldBoulderFallLocation;

typedef struct CmdParamsCascadeBase {
    u32 movementAxis;
    u16 movementDir;
    s16 finishingPosFixTileX;
    s16 finishingPosFixTileY;
    s16 finishingPosFixTileZ;
    s16 finalPosOffsetTileX;
    s16 finalPosOffsetTileY;
    s16 finalPosOffsetTileZ;
    s16 mapLoadPosOffsetTileX;
    s16 mapLoadPosOffsetTileY;
    s16 mapLoadPosOffsetTileZ;
    VecFx32 posDelta;
} CmdParamsCascadeBase;

typedef struct CmdRunDataCascadeBase {
    u32 targetMapLoaded : 1;
    u32 movementDir : 1;
    u32 spriteBobbing : 1;
    u32 movementAxis : 2;
    VecFx32 posDelta;
    VecFx32 currPosOffset;
    VecFx32 finalPosOffset;
    VecFx32 mapLoadPosOffset;
    VecFx32 playerPos;
    VecFx32 jumpOffset;
    fx32 *bobbingOffset;
    fx32 bobbingOffsetDelta;
    fx32 bobbingOffsetMax;
} CmdRunDataCascadeBase;

typedef struct CmdParamsCascadeDown {
    CmdParamsCascadeBase base;
} CmdParamsCascadeDown;

typedef struct CmdRunDataCascadeDown {
    s16 spriteRotationAnimStepsLeft;
    u16 moveAwayAnimStep;
    u16 cameraAngleState;
    s16 cameraAngleDelay;
    s16 firstCameraAnimStepsLeft;
    s16 secondCameraAnimStepsLeft;
    VecFx32 mountRotAngles;
    VecFx32 mountRotAnglesDelta;
    VecFx32 mountPosFixDelta;
    fx32 orbitAngle;
    fx32 orbitAngleDelta;
    fx32 bobbingFix;
    fx32 bobbingFixDelta;
    CmdRunDataCascadeBase base;
} CmdRunDataCascadeDown;

typedef struct CmdParamsCascadeUp {
    CmdParamsCascadeBase base;
} CmdParamsCascadeUp;

typedef struct CmdRunDataCascadeUp {
    s16 spriteRotationAnimStepsLeft;
    u16 moveAwayAnimStep;
    u16 cameraAngleState;
    s16 dummy06;
    VecFx32 mountRotAngles;
    VecFx32 mountRotAnglesDelta;
    VecFx32 mountPosFixDelta;
    fx32 orbitAngle;
    fx32 orbitAngleDelta;
    CmdRunDataCascadeBase base;
} CmdRunDataCascadeUp;

typedef struct CmdParamsStartScript {
    u32 scriptID;
} CmdParamsStartScript;

typedef struct CmdParamsSetDistortionWorldProgress {
    u32 progress;
} CmdParamsSetDistortionWorldProgress;

typedef struct CmdParamsSetGiratinaAnimationFlag {
    enum GiratinaShadowAnimation anim;
} CmdParamsSetGiratinaAnimationFlag;

typedef struct CmdParamsPuzzleFlag {
    u32 flagIndex;
} CmdParamsPuzzleFlag;

typedef struct CmdRunDataPlayGiratinaArrival {
    fx32 spriteDarkness;
    fx32 skyDarkness;
    VecFx32 giratinaSpritePosOffset;
    int delay;
    MapObject *giratinaMapObj;
    GXRgb giratinaSpritePalette[PALETTE_SIZE];
} CmdRunDataPlayGiratinaArrival;

typedef struct CmdRunDataShowUxieBoulderTuto {
    int hoverStep;
    int hoverStepDelta;
    int hoverRepeat;
    fx32 finalUxieY;
    fx32 descendYDelta;
    VecFx32 uxieSpritePosOffset;
    MapObject *uxieMapObj;
} CmdRunDataShowUxieBoulderTuto;

typedef struct CmdRunDataShowAzelfBoulderTuto {
    fx32 descendYDelta;
    VecFx32 azelfSpritePosOffset;
    SysTask *azelfAnimTask;
    MapObject *azelfMapObj;
} CmdRunDataShowAzelfBoulderTuto;

typedef struct CmdRunDataShowMespritBoulderTuto {
    fx32 descendYDelta;
    VecFx32 mespritSpritePosOffset;
    SysTask *mespritAnimTask;
    SysTask *playerAnimTask;
    MapObject *mespritMapObj;
} CmdRunDataShowMespritBoulderTuto;

typedef struct CmdRunDataGiratinaRoomPlatforms {
    s16 ghostPropGroup;
    s16 delay;
} CmdRunDataGiratinaRoomPlatforms;

typedef void (*FloatingPlatformJumpPointHandler)(DistWorldSystem *, const DistWorldFloatingPlatformJumpPointTemplate *);
typedef int (*ElevatorPlatformHandler)(DistWorldSystem *, DistWorldElevatorPlatform *);
typedef int (*FloorLoadHandler)(DistWorldSystem *, DistWorldFloorLoader *);

static void LoadNextFloorElements(DistWorldSystem *system);
static void LoadPreviousFloorElements(DistWorldSystem *system);
static void OpenArchives(DistWorldSystem *system);
static void CloseArchives(DistWorldSystem *system);
static void InitPersistedData(DistWorldSystem *system);
static void SetPersistedCameraAngles(DistWorldSystem *system, u16 angleX, u16 angleY, u16 angleZ);
static void GetPersistedCameraAngles(DistWorldSystem *system, u16 *angleX, u16 *angleY, u16 *angleZ);
static BOOL IsPersistedDataValid(DistWorldSystem *system);
static void SetPersistedHiddenGhostPropGroups(DistWorldSystem *system, u32 hiddenGhostPropGroups);
static u32 GetPersistedHiddenGhostPropGroups(DistWorldSystem *system);
static void SetPersistedMovingPlatformFlags(DistWorldSystem *system, u32 movingPlatformFlags);
static void SetPersistedMovingPlatformFlag(DistWorldSystem *system, u32 index);
static void ClearPersistedMovingPlatformFlag(DistWorldSystem *system, u32 index);
static BOOL CheckPersistedMovingPlatformFlag(DistWorldSystem *system, u32 index);
static void SetPersistedBoulderPuzzleFlag(DistWorldSystem *system, u32 index);
static void ClearPersistedBoulderPuzzleFlag(DistWorldSystem *system, u32 index);
static BOOL CheckPersistedBoulderPuzzleFlag(DistWorldSystem *system, u32 index);
static void SetPersistedCurrentFloatingPlatformIndex(DistWorldSystem *system, u32 floatingPlatformIndex);
static u32 GetPersistedCurrentFloatingPlatformIndex(DistWorldSystem *system);
static void StartCalculateTask(DistWorldSystem *system);
static void FinishCalculateTask(DistWorldSystem *system);
static void Task_Calculate(SysTask *sysTask, void *sysTaskParam);
static void StartSkyPalettesUpdateTask(DistWorldSystem *system);
static void FinishSkyPalettesUpdateTask(DistWorldSystem *system);
static void Task_SkyPalettesUpdate(SysTask *sysTask, void *sysTaskParam);
static void InitEdgeColors(DistWorldSystem *system);
static void Dummy02249F84(DistWorldSystem *system);
static void InitMapObjectFlags(DistWorldSystem *system);
static void Dummy02249F98(DistWorldSystem *system);
static void CameraInit(DistWorldSystem *system);
static void CameraFree(DistWorldSystem *system);
static void CameraTransitionTask(SysTask *sysTask, void *sysTaskParam);
static BOOL DoCameraTransition(DistWorldSystem *system, const DistWorldCameraAngleTemplate *cameraAngleTemplate);
static void InitMapObjectRotatorManager(DistWorldSystem *system, int rotatorCount);
static void DistWorldMapObjectRotatorManager_PrepareRotator(DistWorldMapObjectRotatorManager *mapObjRotatorMan, DistWorldMapObjectRotator *mapObjRotator, Billboard *billboard);
static void DistWorldMapObjectRotatorManager_FreeRotator(DistWorldMapObjectRotatorManager *mapObjRotatorMan, DistWorldMapObjectRotator *mapObjRotator);
static void DistWorldMapObjectRotatorManager_ResetRotator(DistWorldMapObjectRotatorManager *mapObjRotatorMan, DistWorldMapObjectRotator *mapObjRotator);
static void FreeMapObjectRotatorManager(DistWorldSystem *system);
static void BindMapObjectRotator(DistWorldSystem *system, MapObject *mapObj, int initialAngle);
static void BindMapObjectRotatorWithBillboard(DistWorldSystem *system, Billboard *billboard, int initialAngle);
static void UnbindMapObjectRotatorWithBillboard(DistWorldSystem *system, const Billboard *billboard);
static void TickAllMapObjectRotators(DistWorldSystem *system);
static void MapObjectRotatorBillboardCallback(Billboard *billboard, void *cbParam);
static void RotateMapObject(DistWorldSystem *system, MapObject *mapObj, int angle, int animSteps);
static void FieldTaskContextNoOp1(DistWorldSystem *system);
static void FieldTaskContextNoOp2(DistWorldSystem *system);
static void *InitFieldTaskContext(DistWorldSystem *system, int ctxSize);
static void *GetFieldTaskContext(DistWorldSystem *system);
static BOOL ApplyCameraAngleForPlayerPosition(DistWorldSystem *system, int playerX, int playerY, int playerZ, enum FaceDirection playerDir);
static void InitPlayer(DistWorldSystem *system);
static void ResetPlayer(DistWorldSystem *system);
static BOOL HandleFloatingPlatformJumpPointAt(DistWorldSystem *system, int playerX, int playerY, int playerZ, enum FaceDirection playerDir);
static void CreateJumpOnFloatingPlatformTask(DistWorldSystem *system, const DistWorldFloatingPlatformJumpPointTemplate *template);
static BOOL JumpOnFloatingPlatform(FieldTask *task);
static BOOL TickJumpOnFloatingPlatformMovementAnimation(DistWorldFloatingPlatformJumpTaskContext *ctx, MapObject *playerMapObj);
static void InitSkyBackground(DistWorldSystem *system);
static void FinishSkyBackground(DistWorldSystem *system);
static void InitSkyClouds(DistWorldSystem *system, DistWorldSkyClouds *clouds, NARC *etcNARC);
static void FreeSkyClouds(DistWorldSkyClouds *clouds);
static void Task_SkyCloudSpritesUpdate(SysTask *sysTask, void *sysTaskParam);
static Sprite *CreateSkyCloudSprite(DistWorldSkyClouds *clouds, const VecFx32 *pos, u32 charResID, u32 plttResID, u32 cellResID, u32 animResID, int headerPriority, int listPriority);
static void InitSkyCloudAnimators(DistWorldSystem *system, FieldEffectManager *fieldEffMan, DistWorldSkyClouds *clouds);
static void InitFog(DistWorldSystem *system);
static void Dummy0224B3F4(DistWorldSystem *system);
static void InitGhostPropManager(DistWorldSystem *system, DistWorldGhostPropManager *ghostPropMan, const DistWorldGhostPropHeader *header, const DistWorldGhostPropTemplate *ghostPropTemplateList, int mapHeaderID, u32 hiddenGhostPropGroups);
void InitActiveGhostPropManager(DistWorldSystem *system, BOOL useDefaultVisibility);
void InitInactiveGhostPropManager(DistWorldSystem *system);
void InitAllGhostPropManagers(DistWorldSystem *system);
static void FinishGhostPropManager(DistWorldGhostPropManager *system);
static void FinishAllGhostPropManagers(DistWorldSystem *system);
static void HideGhostPropGroup(DistWorldSystem *system, u32 groupID);
static void ShowGhostPropGroup(DistWorldSystem *system, u32 groupID);
static BOOL IsActiveGhostPropGroupHidden(DistWorldSystem *system, u32 groupID);
static BOOL IsInactiveGhostPropGroupHidden(DistWorldSystem *system, u32 groupID);
static void PersistActiveHiddenGhostPropGroups(DistWorldSystem *system);
static void InitAllGhostPropAnimManagers(DistWorldSystem *system, DistWorldGhostPropManager *ghostPropMan, const DistWorldGhostPropTemplate *iter, int mapHeaderID);
static OverworldAnimManager *InitGhostPropAnimManager(DistWorldSystem *system, int animManIndex, int mapHeaderID, const DistWorldGhostPropTemplate *ghostPropTemplate);
static void HandleGhostPropTriggerAt(DistWorldSystem *system, int tileX, int tileY, int tileZ, enum FaceDirection direction);
static BOOL HasActiveGhostProp2(DistWorldSystem *system, u32 propKind);
static BOOL HasActiveGhostPropAnim(DistWorldSystem *system, u32 animKind);
static BOOL HasActiveGhostProp(DistWorldSystem *system, int propKind);
static void FinishActiveGhostPropManager(DistWorldSystem *system);
static void FinishInactiveGhostPropManager(DistWorldSystem *system);
static void ResetActiveGhostPropManager(DistWorldSystem *system);
static void ResetInactiveGhostPropManager(DistWorldSystem *system);
static void MoveActiveGhostPropManagerToInactive(DistWorldSystem *system);
static void MoveInactiveGhostPropManagerToActive(DistWorldSystem *system);
static u16 GetAnimManagerGhostPropKind(OverworldAnimManager *system);
static void InitMapElements(DistWorldSystem *system);
static void FreeMapElements(DistWorldSystem *system);
static void PrepareLoadingActiveFloor(DistWorldSystem *system, u32 mapHeaderID);
static void PrepareLoadingInactiveFloor(DistWorldSystem *system, u32 mapHeaderID);
static void DistWorldMapInfoFile_Load(NARC *mainNARC, DistWorldMapInfoFile *mapInfoFile);
static void DistWorldMapInfoFile_LoadSafe(DistWorldSystem *system);
static void DistWorldMapInfoFile_Free(DistWorldMapInfoFile *mapInfoFile);
static void FreeMapInfoFile(DistWorldSystem *system);
static const DistWorldMapInfo *DistWorldMapInfoFile_FindForMap(const DistWorldMapInfoFile *mapInfoFile, enum MapHeaderID mapHeaderID);
static const DistWorldMapInfo *FindMapInfo(DistWorldSystem *system, enum MapHeaderID mapHeaderID);
static u32 FindMapFileIndex(DistWorldSystem *system, enum MapHeaderID mapHeaderID);
static void DistWorldMapInfoFile_FindMapOffsets(const DistWorldMapInfoFile *mapInfoFile, int mapHeaderID, int *offsetTileX, int *offsetAltitude, int *offsetTileZ);
static void FindMapOffsets(DistWorldSystem *system, int mapHeaderID, int *offsetTileX, int *offsetAltitude, int *offsetTileZ);
static void DistWorldMapFile_Load(DistWorldSystem *system, DistWorldMapFile *file, enum MapHeaderID mapHeaderID);
static void LoadMapFiles(DistWorldSystem *system, enum MapHeaderID mapHeaderID, int nextMapHeaderID);
static void LoadActiveMapFile(DistWorldSystem *system, enum MapHeaderID mapHeaderID);
static void LoadInactiveMapFile(DistWorldSystem *system, enum MapHeaderID mapHeaderID);
static void DistWorldMapFile_Free(DistWorldMapFile *file);
static void FreeMapFiles(DistWorldSystem *system);
static void FreeActiveMapFile(DistWorldSystem *system);
static void FreeInactiveMapFile(DistWorldSystem *system);
static void MoveActiveMapFileToInactive(DistWorldSystem *system);
static void MoveInactiveMapFileToActive(DistWorldSystem *system);
static int DistWorldMapFile_GetFloatingPlatformSectionSize(DistWorldMapFile *file);
static int DistWorldMapFile_GetFloatingPlatformCount(DistWorldMapFile *file);
static DistWorldFloatingPlatformTemplate *DistWorldMapFile_GetFloatingPlatformSectionTemplates(DistWorldMapFile *file);
static int DistWorldMapFile_GetFloatingPlatformJumpPointSectionSize(DistWorldMapFile *file);
static int DistWorldMapFile_GetFloatingPlatformJumpPointCount(DistWorldMapFile *file);
static DistWorldFloatingPlatformJumpPointTemplate *DistWorldMapFile_GetFloatingPlatformJumpPointTemplates(DistWorldMapFile *file);
static int DistWorldMapFile_GetCameraAngleSectionSize(DistWorldMapFile *file);
static int DistWorldMapFile_GetCameraAngleCount(DistWorldMapFile *file);
static DistWorldCameraAngleTemplate *DistWorldMapFile_GetCameraAngleTemplates(DistWorldMapFile *file);
static int GetActiveGhostPropFileSectionSize(DistWorldSystem *system);
static int GetInactiveGhostPropFileSectionSize(DistWorldSystem *system);
static const DistWorldGhostPropHeader *DistWorldMapFile_GetGhostPropHeader(DistWorldMapFile *system);
static const DistWorldGhostPropTemplate *DistWorldMapFile_GetGhostPropTemplates(DistWorldMapFile *system);
static const DistWorldGhostPropTrigger *DistWorldMapFile_GetGhostPropTriggers(DistWorldMapFile *system);
static void InitFloatingPlatformManager(DistWorldSystem *system);
static void ResetFloatingPlatformManager(DistWorldSystem *system);
static void FindAndPrepareNewCurrentFloatingPlatform(DistWorldSystem *system, int tileX, int tileY, int tileZ, s16 floatingPlatformKind);
static void PrepareNewCurrentFloatingPlatform(DistWorldSystem *system, u32 floatingPlatformIndex);
static void FreeFloatingPlatformManagerTerrainAttrs(DistWorldSystem *system);
static u32 GetCurrentFloatingPlatformKind2(DistWorldSystem *system);
static u32 GetCurrentFloatingPlatformKind(DistWorldSystem *system);
static u32 GetCurrentFloatingPlatformKindSafely(DistWorldSystem *system, int tileX, int tileY, int tileZ);
static void LoadFloatingPlatformTerrainAttributes(DistWorldSystem *system, u32 distortionWorldAttrID);
static u16 GetCurrentFloatingPlatformTileAttributesRelative(DistWorldSystem *system, int tileRelativeVerticalPos, int tileRelativeHorizontalPos);
static u16 GetCurrentFloatingPlatformTileAttributes(DistWorldSystem *system, int tileX, int tileY, int tileZ);
static void InitFloatingPlatformJumpPoint(DistWorldSystem *system);
static void ResetFloatingPlatformJumpPoint(DistWorldSystem *system);
static const DistWorldFloatingPlatformJumpPointTemplate *FindFloatingPlatformJumpPointAt(DistWorldSystem *system, int playerX, int playerY, int playerZ, enum FaceDirection playerDir);
static void InitCameraAngleTemplates(DistWorldSystem *system);
static void ResetCameraAngleTemplates(DistWorldSystem *system);
static const DistWorldCameraAngleTemplate *FindCameraAngleForPlayerPosition(DistWorldSystem *system, int playerX, int playerY, int playerZ, enum FaceDirection playerDir);
static void DistWorldGhostPropData_InitFromFile(DistWorldMapFile *file, DistWorldGhostPropData *data);
static void InitActiveGhostPropData(DistWorldSystem *system);
static void InitInactiveGhostPropData(DistWorldSystem *system);
static void InitAllGhostPropData(DistWorldSystem *system);
static void ResetActiveGhostPropData(DistWorldSystem *system);
static void ResetAllGhostPropData(DistWorldSystem *system);
static void ResetInactiveGhostPropData(DistWorldSystem *system);
static void MoveActiveGhostPropDataToInactive(DistWorldSystem *system);
static void MoveInactiveGhostPropDataToActive(DistWorldSystem *system);
static const DistWorldGhostPropHeader *GetActiveGhostPropHeader(DistWorldSystem *system);
static const DistWorldGhostPropHeader *GetInactiveGhostPropHeader(DistWorldSystem *system);
static const DistWorldGhostPropTemplate *GetActiveGhostPropTemplates(DistWorldSystem *system);
static const DistWorldGhostPropTemplate *GetInactiveGhostPropTemplates(DistWorldSystem *system);
static const DistWorldGhostPropTrigger *GetActiveGhostPropTriggers(DistWorldSystem *system);
static void InitialLoadInactiveFloor(DistWorldSystem *system);
static void FreeInactiveFloor(DistWorldSystem *system);
static void LoadInactiveFloorNext(DistWorldSystem *system);
static void LoadInactiveFloorPrevious(DistWorldSystem *system);
static void StartLoadFloorTask(DistWorldSystem *system);
static void FinishLoadFloorTask(DistWorldSystem *system);
static void Task_LoadFloor(SysTask *sysTask, void *sysTaskParam);
static void Dummy0224CC4C(DistWorldSystem *system);
static void LoadFloor(DistWorldSystem *system, DistWorldMovingPlatformPropAnimator *movingPlatformAnimator, enum FloorLoadDirection loadDir);
static BOOL IsFloorLoaderActive(DistWorldSystem *system);
static BOOL HandleElevatorPlatformPropAnimatorAt(DistWorldSystem *system, int playerX, int playerY, int playerZ);
static void CreateElevatorPlatformHandlerTask(DistWorldSystem *system, DistWorldMovingPlatformPropAnimator *animator);
static BOOL CallElevatorPlatformHandler(FieldTask *task);
static const DistWorldMapConnections *GetConnectionsForMap(int mapHeaderID);
static void InitPropRenderBuffers(DistWorldSystem *system);
static void LoadProp3DModel(DistWorldSystem *system, u32 propKind);
static void FreeProp3DModel(DistWorldSystem *system, u32 propKind);
static Simple3DModel *GetProp3DModel(DistWorldSystem *system, u32 propKind);
static void LoadPropAnimSet(DistWorldSystem *system, u32 animKind);
static void FreePropAnimSet(DistWorldSystem *system, u32 animKind);
static void FreePropRenderBuffers(DistWorldSystem *system);
static void LoadRenderBuffersForPropEx(DistWorldSystem *system, u32 propKind, u32 animKind, Simple3DRenderObj *renderObj, Simple3DAnimation *animation);
static void LoadRenderBuffersForProp(DistWorldSystem *system, int propKind, Simple3DRenderObj *renderObj, Simple3DAnimation *animation);
static void SetPropOpacityAndPolygonID(DistWorldSystem *system, int propKind, int opacity, int polygonID);
static void SetPropOpacity(DistWorldSystem *system, int propKind, int opacity);
static void SetPropPolygonID(DistWorldSystem *system, int propKind, int polygonID);
static BOOL DistWorldPropAnimInfo_IsAnimKindValid(int propKind);
static BOOL DistWorldPropAnimInfo_IsStatic(int propKind);
static void FreeUnusedPropRenderers(DistWorldSystem *system);
static DistWorldPropRenderer *DistWorldPropRenderer_Init(DistWorldSystem *system, u32 propKind, BOOL *alreadyInit);
static void DistWorldPropRenderer_Invalidate(DistWorldSystem *system, DistWorldPropRenderer *propRenderer);
static void DistWorldPropRenderer_InvalidateAnimated(DistWorldSystem *system, DistWorldPropRenderer *propRenderer);
static void InvalidateAllPropRenderersOfKind(DistWorldSystem *system, int propKind);
static BOOL IsPropInView(DistWorldSystem *system, int propKind, VecFx32 *pos);
static void ResetMovingPlatformManager(DistWorldSystem *system);
static void FinishAllMovingPlatformPropAnimators(DistWorldSystem *system);
static void FinishMovingPlatformPropAnimatorForMap(DistWorldSystem *system, u32 mapHeaderID);
static void InitMovingPlatformPropsForCurrentAndNextMaps(DistWorldSystem *system);
static void InitMovingPlatformPropsForMap(DistWorldSystem *system, u32 mapHeaderID);
static void InitMovingPlatformPropsForMapEx(DistWorldSystem *system, const DistWorldMovingPlatformMapTemplates *mapTemplates, u32 mapHeaderID);
static void InitSpecificMovingPlatformPropForMap(DistWorldSystem *system, u32 mapHeaderID, int index);
static DistWorldMovingPlatformPropAnimator *FindUnusedMovingPlatformPropAnimator(DistWorldSystem *system);
static DistWorldMovingPlatformPropAnimator *GetAnimatorForMovingPlatform(DistWorldSystem *system, u32 index, u32 mapHeaderID);
static const DistWorldMovingPlatformMapTemplates *GetMovingPlatformsTemplatesForMap(u32 mapHeaderID);
static const DistWorldMovingPlatformTemplate *GetMovingPlatformTemplateForMap(u32 mapHeaderID, u32 index);
static const DistWorldElevatorPlatformPath *GetMovingPlatformElevatorPath(u32 index);
static MapObject *AddMovingPlatformMapObject(DistWorldSystem *system, int tileX, int tileY, int tileZ, int index, int elevatorPathIndex, u32 mapHeaderID);
static void DistWorldMovingPlatformPropAnimator_InitFromMapObject(DistWorldSystem *system, DistWorldMovingPlatformPropAnimator *animator, MapObject *mapObj);
static OverworldAnimManager *InitAnimManagerForMovingPlatform(DistWorldSystem *system, DistWorldMovingPlatformPropAnimator *animator);
static void DistWorldMovingPlatformPropAnimator_InitFromTemplate(DistWorldSystem *system, DistWorldMovingPlatformPropAnimator *animator, const DistWorldMovingPlatformTemplate *movingPlatformTemplate, u32 mapHeaderID);
static void DistWorldMovingPlatformPropAnimator_Finish(DistWorldSystem *system, DistWorldMovingPlatformPropAnimator *animator);
static void DistWorldMovingPlatformPropAnimator_FinishAndDeleteMapObject(DistWorldSystem *system, DistWorldMovingPlatformPropAnimator *animator);
static void DistWorldMovingPlatformPropAnimator_ChangeMaps(DistWorldSystem *system, DistWorldMovingPlatformPropAnimator *animator, u32 mapHeaderID);
static void DistWorldMovingPlatformPropAnimator_SetPreventDeletion(DistWorldMovingPlatformPropAnimator *animator, BOOL preventDeletion);
static BOOL HasActiveMovingPlatformProp2(DistWorldSystem *system, u32 propKind);
static BOOL HasActiveMovingPlatformPropAnim(DistWorldSystem *system, u32 animKind);
static BOOL HasActiveMovingPlatformProp(DistWorldSystem *system, int propKind);
static DistWorldMovingPlatformPropAnimator *FindMovingPlatformPropAnimatorAt(DistWorldSystem *system, int tileX, int tileY, int tileZ, u32 mapHeaderID);
static VecFx32 *GetMovingPlatformPropPos(OverworldAnimManager *animMan);
static void UnloadEvent(DistWorldSystem *system);
static void Dummy0224E34C(DistWorldSystem *system);
static void LoadEvent(DistWorldSystem *system, const DistWorldEventCmd *cmds);
static void *ResetLoadedEventDataBuffer(DistWorldSystem *system, u32 size);
static void *GetLoadedEventDataBuffer(DistWorldSystem *system);
static BOOL CallLoadedEventHandler(DistWorldSystem *system, FieldTask *task);
static BOOL HandleEventAt(DistWorldSystem *system, int playerX, int playerY, int playerZ);
static void RunEventCommands(DistWorldSystem *system, const DistWorldEventCmd *cmds);
static void RunEvent(DistWorldSystem *system, const DistWorldEvent *event);
static BOOL FieldTask_CallLoadedEventHandler(FieldTask *task);
static void LoadGiratinaShadowPropRenderer(DistWorldSystem *system);
static void FreeGiratinaShadowPropRenderer(DistWorldSystem *system);
static void LoadGiratinaShadowPropAnimation(DistWorldSystem *system, const DistWorldGiratinaShadowTemplate *giratinaTemplate);
static BOOL IsGiratinaShadowAnimationFinished(DistWorldSystem *system);
static void Dummy0224E984(DistWorldSystem *system);
static void FinishGiratinaShadowPropRenderer(DistWorldSystem *system);
static BOOL IsGiratinaShadowPropRendererValid2(DistWorldSystem *system, u32 propKind);
static BOOL IsGiratinaShadowPropRendererAnimValid(DistWorldSystem *system, u32 animKind);
static BOOL IsGiratinaShadowPropRendererValid(DistWorldSystem *system, int propKind);
static void InitSimplePropsForCurrentAndNextMaps(DistWorldSystem *system);
static void FinishAllSimplePropAnimators(DistWorldSystem *system);
static void DistWorldMapSimplePropAnimator_Finish(DistWorldSimplePropAnimator *animator);
static void InitSimplePropsFromTemplates(DistWorldSystem *system, const DistWorldSimplePropMapTemplates *mapTemplates);
static void InitSimplePropsForMap(DistWorldSystem *system, u32 mapHeaderID);
static DistWorldSimplePropAnimator *FindUnusedSimplePropAnimator(DistWorldSystem *system);
static void FinishSimplePropAnimatorForMap(DistWorldSystem *system, u32 mapHeaderID);
static BOOL HasActiveSimpleProp(DistWorldSystem *system, int propKind);
static BOOL HasActiveSimpleProp2(DistWorldSystem *system, u32 propKind);
static BOOL HasActiveSimplePropAnim(DistWorldSystem *system, u32 animKind);
static void AddMapObjectsForCurrentAndNextMap(DistWorldSystem *system);
static void Dummy0224EE6C(DistWorldSystem *system);
static void DeleteMapObject(DistWorldSystem *system, MapObject *mapObj);
static MapObject **FindFreeMapObjectSlot(DistWorldSystem *system);
static BOOL CheckFlagConditionForObjectEvent(DistWorldSystem *system, const DistWorldObjectEvent *objEvent, BOOL isManual);
static BOOL AddMapObjectFromEvent(DistWorldSystem *system, MapObject **mapObj, const DistWorldObjectEvent *objEvent, u32 mapHeaderID, u16 isManual);
static BOOL AddMapObjectsFromIter(DistWorldSystem *system, const DistWorldObjectEvent **objEventsIter, u32 mapHeaderID);
static void AddMapObjectsForMap(DistWorldSystem *system, u32 mapHeaderID);
static void DeleteMapObjectsForMap(DistWorldSystem *system, u32 mapHeaderID);
static MapObject *AddMapObjectWithLocalID(DistWorldSystem *system, u32 mapHeaderID, u16 mapObjLocalID);
static BOOL IsMapObjectManaged(DistWorldSystem *system, MapObject *mapObj);
static void InitSkyBackgroundDarkness(DistWorldSystem *system);
static void Dummy0224F760(DistWorldSystem *system);
static void RecalculateSkyBackgroundDarkness(DistWorldSystem *system);
static void UpdateSkyPalettes(DistWorldSystem *system);
static void SetSkyBackgroundDarknessCalculationDisabled(DistWorldSystem *system, BOOL disabled);
static void SetSkyBackgroundDarknessLevel(DistWorldSystem *system, s16 level);
static void CalculateTintedColor(GXRgb baseRawColor, GXRgb tintRawColor, u16 tintLevel, GXRgb *outColor);
static BOOL DistWorldBounds_AreCoordinatesInBounds(int tileX, int tileY, int tileZ, const DistWorldBounds *bounds);
static int CalculateCameraAngleDelta(u16 currentAngleComponent, u16 targetAngleComponent);
static void ApplyRotationToTarget(s16 *target, s16 angle);
static void ApplyRotationToTargetFx32(fx32 *target, fx32 angle);
static void GetPlayerPos(DistWorldSystem *system, int *playerX, int *playerY, int *playerZ);
static u32 DistWorldSystem_GetMapHeaderID(DistWorldSystem *system);
static enum AvatarDistortionState GetAvatarDistortionStateForFloatingPlatformKind(u32 platformKind);
static BOOL CheckFlagCondition(DistWorldSystem *system, enum FlagCondition flagCond, u32 val);
static void PlaySoundIfNotActive(u16 seqID);
static void SetMapObjectPos(MapObject *mapObj, const VecFx32 *pos);

#if defined(SDK_PORT) || defined(NONMATCHING)
extern const OverworldAnimManagerFuncs sSkyCloudsAnimFuncs __asm__("dp_plat_overlay009_ov9_02249960_sSkyCloudsAnimFuncs");
#else
extern const OverworldAnimManagerFuncs sSkyCloudsAnimFuncs;
#endif
#if defined(SDK_PORT) || defined(NONMATCHING)
extern const OverworldAnimManagerFuncs sMovingPlatformPropAnimFuncs __asm__("dp_plat_overlay009_ov9_02249960_sMovingPlatformPropAnimFuncs");
#else
extern const OverworldAnimManagerFuncs sMovingPlatformPropAnimFuncs;
#endif
#if defined(SDK_PORT) || defined(NONMATCHING)
extern const OverworldAnimManagerFuncs sGiratinaShadowPropAnimFuncs __asm__("dp_plat_overlay009_ov9_02249960_sGiratinaShadowPropAnimFuncs");
#else
extern const OverworldAnimManagerFuncs sGiratinaShadowPropAnimFuncs;
#endif
#if defined(SDK_PORT) || defined(NONMATCHING)
extern const OverworldAnimManagerFuncs sSimplePropAnimFuncs __asm__("dp_plat_overlay009_ov9_02249960_sSimplePropAnimFuncs");
#else
extern const OverworldAnimManagerFuncs sSimplePropAnimFuncs;
#endif
#if defined(SDK_PORT) || defined(NONMATCHING)
extern const fx32 sFloatingPlatformJumpOffsets[MAP_OBJECT_TILE_SIZE / FX32_ONE] __asm__("dp_plat_overlay009_ov9_02249960_sFloatingPlatformJumpOffsets");
#else
extern const fx32 sFloatingPlatformJumpOffsets[MAP_OBJECT_TILE_SIZE / FX32_ONE];
#endif
#if defined(SDK_PORT) || defined(NONMATCHING)
extern const FloatingPlatformJumpPointHandler sFloatingPlatformJumpPointHandlers[1] __asm__("dp_plat_overlay009_ov9_02249960_sFloatingPlatformJumpPointHandlers");
#else
extern const FloatingPlatformJumpPointHandler sFloatingPlatformJumpPointHandlers[1];
#endif
#if defined(SDK_PORT) || defined(NONMATCHING)
extern const int sSkyCloudsCharNARCIndexes[SKY_CLOUD_RESOURCE_COUNT] __asm__("dp_plat_overlay009_ov9_02249960_sSkyCloudsCharNARCIndexes");
#else
extern const int sSkyCloudsCharNARCIndexes[SKY_CLOUD_RESOURCE_COUNT];
#endif
#if defined(SDK_PORT) || defined(NONMATCHING)
extern const int sSkyCloudsCellNARCIndexes[SKY_CLOUD_RESOURCE_COUNT] __asm__("dp_plat_overlay009_ov9_02249960_sSkyCloudsCellNARCIndexes");
#else
extern const int sSkyCloudsCellNARCIndexes[SKY_CLOUD_RESOURCE_COUNT];
#endif
#if defined(SDK_PORT) || defined(NONMATCHING)
extern const int sSkyCloudsAnimNARCIndexes[SKY_CLOUD_RESOURCE_COUNT] __asm__("dp_plat_overlay009_ov9_02249960_sSkyCloudsAnimNARCIndexes");
#else
extern const int sSkyCloudsAnimNARCIndexes[SKY_CLOUD_RESOURCE_COUNT];
#endif
#if defined(SDK_PORT) || defined(NONMATCHING)
extern const int sSkyCloudsPlttNARCIndexes[1] __asm__("dp_plat_overlay009_ov9_02249960_sSkyCloudsPlttNARCIndexes");
#else
extern const int sSkyCloudsPlttNARCIndexes[1];
#endif
#if defined(SDK_PORT) || defined(NONMATCHING)
extern const DistWorldSkyCloudResourceIDs sSkyCloudsResIDs[SKY_CLOUD_RESOURCE_COUNT] __asm__("dp_plat_overlay009_ov9_02249960_sSkyCloudsResIDs");
#else
extern const DistWorldSkyCloudResourceIDs sSkyCloudsResIDs[SKY_CLOUD_RESOURCE_COUNT];
#endif
#if defined(SDK_PORT) || defined(NONMATCHING)
extern const DistWorldSkyCloudTemplate sSkyCloudsTemplates[SKY_CLOUD_COUNT] __asm__("dp_plat_overlay009_ov9_02249960_sSkyCloudsTemplates");
#else
extern const DistWorldSkyCloudTemplate sSkyCloudsTemplates[SKY_CLOUD_COUNT];
#endif
#if defined(SDK_PORT) || defined(NONMATCHING)
extern const fx32 sSkyCloudsRotAngleDeltas[SKY_KIND_COUNT][SKY_CLOUD_GROUP_COUNT] __asm__("dp_plat_overlay009_ov9_02249960_sSkyCloudsRotAngleDeltas");
#else
extern const fx32 sSkyCloudsRotAngleDeltas[SKY_KIND_COUNT][SKY_CLOUD_GROUP_COUNT];
#endif
#if defined(SDK_PORT) || defined(NONMATCHING)
extern const u32 sProp3DModelNARCIndexByKind[PROP_KIND_COUNT] __asm__("dp_plat_overlay009_ov9_02249960_sProp3DModelNARCIndexByKind");
#else
extern const u32 sProp3DModelNARCIndexByKind[PROP_KIND_COUNT];
#endif
#if defined(SDK_PORT) || defined(NONMATCHING)
extern const u32 sPropAnimSetNARCIndexByKind[PROP_ANIM_KIND_COUNT] __asm__("dp_plat_overlay009_ov9_02249960_sPropAnimSetNARCIndexByKind");
#else
extern const u32 sPropAnimSetNARCIndexByKind[PROP_ANIM_KIND_COUNT];
#endif
#if defined(SDK_PORT) || defined(NONMATCHING)
extern const DistWorldPropAnimInfo sPropAnimInfoByKind[PROP_KIND_COUNT] __asm__("dp_plat_overlay009_ov9_02249960_sPropAnimInfoByKind");
#else
extern const DistWorldPropAnimInfo sPropAnimInfoByKind[PROP_KIND_COUNT];
#endif
#if defined(SDK_PORT) || defined(NONMATCHING)
extern const VecFx32 sPropInitialPosOffsetByKind[PROP_KIND_COUNT] __asm__("dp_plat_overlay009_ov9_02249960_sPropInitialPosOffsetByKind");
#else
extern const VecFx32 sPropInitialPosOffsetByKind[PROP_KIND_COUNT];
#endif
#if defined(SDK_PORT) || defined(NONMATCHING)
extern const VecFx32 sPropScaleByKind[PROP_KIND_COUNT] __asm__("dp_plat_overlay009_ov9_02249960_sPropScaleByKind");
#else
extern const VecFx32 sPropScaleByKind[PROP_KIND_COUNT];
#endif
#if defined(SDK_PORT) || defined(NONMATCHING)
extern const OverworldAnimManagerFuncs *const sPropAnimFuncsByKind[PROP_KIND_COUNT] __asm__("dp_plat_overlay009_ov9_02249960_sPropAnimFuncsByKind");
#else
extern const OverworldAnimManagerFuncs *const sPropAnimFuncsByKind[PROP_KIND_COUNT];
#endif
#if defined(SDK_PORT) || defined(NONMATCHING)
extern const DistWorldMapConnections sDistWorldMapConnectionList[DISTORTION_WORLD_MAP_COUNT] __asm__("dp_plat_overlay009_ov9_02249960_sDistWorldMapConnectionList");
#else
extern const DistWorldMapConnections sDistWorldMapConnectionList[DISTORTION_WORLD_MAP_COUNT];
#endif
#if defined(SDK_PORT) || defined(NONMATCHING)
extern const DistWorldMovingPlatformMapTemplates sMovingPlatformsMapTemplates[MOVING_PLATFORM_MAP_COUNT] __asm__("dp_plat_overlay009_ov9_02249960_sMovingPlatformsMapTemplates");
#else
extern const DistWorldMovingPlatformMapTemplates sMovingPlatformsMapTemplates[MOVING_PLATFORM_MAP_COUNT];
#endif
#if defined(SDK_PORT) || defined(NONMATCHING)
extern const DistWorldElevatorPlatformPath sElevatorPlatformPaths[ELEVATOR_PLATFORM_PATH_COUNT] __asm__("dp_plat_overlay009_ov9_02249960_sElevatorPlatformPaths");
#else
extern const DistWorldElevatorPlatformPath sElevatorPlatformPaths[ELEVATOR_PLATFORM_PATH_COUNT];
#endif
#if defined(SDK_PORT) || defined(NONMATCHING)
extern const DistWorldEventCmdHandler *sEventCmdHandlers[EVENT_CMD_KIND_COUNT] __asm__("dp_plat_overlay009_ov9_02249960_sEventCmdHandlers");
#else
extern const DistWorldEventCmdHandler *sEventCmdHandlers[EVENT_CMD_KIND_COUNT];
#endif
#if defined(SDK_PORT) || defined(NONMATCHING)
extern const DistWorldMapEvents sMapEvents[] __asm__("dp_plat_overlay009_ov9_02249960_sMapEvents");
#else
extern const DistWorldMapEvents sMapEvents[];
#endif
#if defined(SDK_PORT) || defined(NONMATCHING)
extern const DistWorldEventCmd sMapEventB4F_Waterfall[] __asm__("dp_plat_overlay009_ov9_02249960_sMapEventB4F_Waterfall");
#else
extern const DistWorldEventCmd sMapEventB4F_Waterfall[];
#endif
#if defined(SDK_PORT) || defined(NONMATCHING)
extern const DistWorldEventCmd sMapEventB5F_Waterfall[] __asm__("dp_plat_overlay009_ov9_02249960_sMapEventB5F_Waterfall");
#else
extern const DistWorldEventCmd sMapEventB5F_Waterfall[];
#endif
#if defined(SDK_PORT) || defined(NONMATCHING)
extern const DistWorldSimplePropMapTemplates sSimplePropsMapTemplates[] __asm__("dp_plat_overlay009_ov9_02249960_sSimplePropsMapTemplates");
#else
extern const DistWorldSimplePropMapTemplates sSimplePropsMapTemplates[];
#endif
#if defined(SDK_PORT) || defined(NONMATCHING)
extern const DistWorldMapObjectEvents sMapObjectEvents[] __asm__("dp_plat_overlay009_ov9_02249960_sMapObjectEvents");
#else
extern const DistWorldMapObjectEvents sMapObjectEvents[];
#endif

void DistWorld_DynamicMapFeaturesInit(FieldSystem *fieldSystem);

void DistWorld_DynamicMapFeaturesFree(FieldSystem *fieldSystem);

void LoadNextFloorElements(DistWorldSystem *system);

void LoadPreviousFloorElements(DistWorldSystem *system);

void PrepareUnloadingActiveFloor(DistWorldSystem *system, u32 mapHeaderID);

void FinishLoadingInactiveFloor(DistWorldSystem *system, u32 mapHeaderID);

void PrepareUnloadingInactiveFloor(DistWorldSystem *system, u32 mapHeaderID);

void FinishLoadingActiveFloor(DistWorldSystem *system, u32 mapHeaderID);

void OpenArchives(DistWorldSystem *system);

void CloseArchives(DistWorldSystem *system);

void InitPersistedData(DistWorldSystem *system);

void SetPersistedCameraAngles(DistWorldSystem *system, u16 angleX, u16 angleY, u16 angleZ);

void GetPersistedCameraAngles(DistWorldSystem *system, u16 *angleX, u16 *angleY, u16 *angleZ);

BOOL IsPersistedDataValid(DistWorldSystem *system);

void SetPersistedHiddenGhostPropGroups(DistWorldSystem *system, u32 hiddenGhostPropGroups);

u32 GetPersistedHiddenGhostPropGroups(DistWorldSystem *system);

void SetPersistedMovingPlatformFlags(DistWorldSystem *system, u32 movingPlatformFlags);

void SetPersistedMovingPlatformFlag(DistWorldSystem *system, u32 index);

void ClearPersistedMovingPlatformFlag(DistWorldSystem *system, u32 index);

BOOL CheckPersistedMovingPlatformFlag(DistWorldSystem *system, u32 index);

void SetPersistedBoulderPuzzleFlag(DistWorldSystem *system, u32 index);

void ClearPersistedBoulderPuzzleFlag(DistWorldSystem *system, u32 index);

BOOL CheckPersistedBoulderPuzzleFlag(DistWorldSystem *system, u32 index);

void SetPersistedCurrentFloatingPlatformIndex(DistWorldSystem *system, u32 floatingPlatformIndex);

u32 GetPersistedCurrentFloatingPlatformIndex(DistWorldSystem *system);

BOOL DistWorld_DynamicMapFeaturesCheckCollision(FieldSystem *fieldSystem, const int tileX, const int tileZ, const fx32 height, BOOL *isColliding);

void StartCalculateTask(DistWorldSystem *system);

void FinishCalculateTask(DistWorldSystem *system);

void Task_Calculate(SysTask *sysTask, void *sysTaskParam);

void StartSkyPalettesUpdateTask(DistWorldSystem *system);

void FinishSkyPalettesUpdateTask(DistWorldSystem *system);

void Task_SkyPalettesUpdate(SysTask *sysTask, void *sysTaskParam);

void InitEdgeColors(DistWorldSystem *system);

void Dummy02249F84(DistWorldSystem *system);

void InitMapObjectFlags(DistWorldSystem *system);

void Dummy02249F98(DistWorldSystem *system);

void DistWorld_UpdateCameraAngle(FieldSystem *fieldSystem);

void DistWorld_ResetPersistedCameraAngles(FieldSystem *fieldSystem);

void CameraInit(DistWorldSystem *system);

void CameraFree(DistWorldSystem *system);

void CameraTransitionTask(SysTask *sysTask, void *sysTaskParam);

BOOL DoCameraTransition(DistWorldSystem *system, const DistWorldCameraAngleTemplate *cameraAngleTemplate);

void InitMapObjectRotatorManager(DistWorldSystem *system, int rotatorCount);

void DistWorldMapObjectRotatorManager_PrepareRotator(DistWorldMapObjectRotatorManager *mapObjRotatorMan, DistWorldMapObjectRotator *mapObjRotator, Billboard *billboard);

void DistWorldMapObjectRotatorManager_FreeRotator(DistWorldMapObjectRotatorManager *mapObjRotatorMan, DistWorldMapObjectRotator *mapObjRotator);

void DistWorldMapObjectRotatorManager_ResetRotator(DistWorldMapObjectRotatorManager *mapObjRotatorMan, DistWorldMapObjectRotator *mapObjRotator);

void DistWorldMapObjectRotatorManager_TryPrepareRotator(DistWorldMapObjectRotatorManager *mapObjRotatorMan, DistWorldMapObjectRotator *mapObjRotator);

int DistWorldMapObjectRotator_GetValidity(DistWorldMapObjectRotator *mapObjRotator);

void FreeMapObjectRotatorManager(DistWorldSystem *system);

void DistWorldMapObjectRotator_Init(DistWorldMapObjectRotator *mapObjRotator, MapObject *mapObj, int initialAngle);

void BindMapObjectRotator(DistWorldSystem *system, MapObject *mapObj, int initialAngle);

void BindMapObjectRotatorWithBillboard(DistWorldSystem *system, Billboard *billboard, int initialAngle);

void UnbindMapObjectRotatorWithBillboard(DistWorldSystem *system, const Billboard *billboard);

void TickMapObjectRotator(DistWorldSystem *system, DistWorldMapObjectRotatorManager *mapObjRotatorMan, DistWorldMapObjectRotator *mapObjRotator);

void TickAllMapObjectRotators(DistWorldSystem *system);

void MapObjectRotatorBillboardCallback(Billboard *billboard, void *cbParam);

void RotateMapObject(DistWorldSystem *system, MapObject *mapObj, int angle, int animSteps);

int DistWorld_GetMapObjectRotatorAnimFrame(FieldSystem *fieldSystem, MapObject *mapObj);

void DistWorld_BindMapObjectRotator(FieldSystem *fieldSystem, Billboard *billboard, int initialAngle);

void DistWorld_UnbindMapObjectRotator(FieldSystem *fieldSystem, const Billboard *billboard);

void FieldTaskContextNoOp1(DistWorldSystem *system);

void FieldTaskContextNoOp2(DistWorldSystem *system);

void *InitFieldTaskContext(DistWorldSystem *system, int ctxSize);

void *GetFieldTaskContext(DistWorldSystem *system);

BOOL DistWorld_HandlePlayerMoved(FieldSystem *fieldSystem, enum FaceDirection playerDir);

BOOL DistWorld_HandlePlayerMovementEnd(FieldSystem *fieldSystem, enum FaceDirection playerDir);

BOOL DistWorld_HandlePlayerPositionChanged(FieldSystem *fieldSystem);

BOOL DistWorld_CheckMapTransition(FieldSystem *fieldSystem, enum FaceDirection transitionDir);

BOOL ApplyCameraAngleForPlayerPosition(DistWorldSystem *system, int playerX, int playerY, int playerZ, enum FaceDirection playerDir);

void InitPlayer(DistWorldSystem *system);

void ResetPlayer(DistWorldSystem *system);

BOOL HandleFloatingPlatformJumpPointAt(DistWorldSystem *system, int playerX, int playerY, int playerZ, enum FaceDirection playerDir);

void CreateJumpOnFloatingPlatformTask(DistWorldSystem *system, const DistWorldFloatingPlatformJumpPointTemplate *template);

BOOL JumpOnFloatingPlatform(FieldTask *task);

BOOL TickJumpOnFloatingPlatformMovementAnimation(DistWorldFloatingPlatformJumpTaskContext *ctx, MapObject *playerMapObj);

void InitSkyBackground(DistWorldSystem *system);

void FinishSkyBackground(DistWorldSystem *system);

void InitSkyClouds(DistWorldSystem *system, DistWorldSkyClouds *clouds, NARC *etcNARC);

void FreeSkyClouds(DistWorldSkyClouds *clouds);

void Task_SkyCloudSpritesUpdate(SysTask *sysTask, void *sysTaskParam);

Sprite *CreateSkyCloudSprite(DistWorldSkyClouds *clouds, const VecFx32 *pos, u32 charResID, u32 plttResID, u32 cellResID, u32 animResID, int headerPriority, int listPriority);

void InitSkyCloudAnimators(DistWorldSystem *system, FieldEffectManager *fieldEffMan, DistWorldSkyClouds *clouds);

BOOL DistWorldSkyCloudAnimator_AnimInit(OverworldAnimManager *animMan, void *context);

void DistWorldSkyCloudAnimator_AnimExit(OverworldAnimManager *animMan, void *context);

void DistWorldSkyCloudAnimator_AnimTick(OverworldAnimManager *animMan, void *context);

void DistWorldSkyCloudAnimator_AnimRender(OverworldAnimManager *animMan, void *context);

extern const OverworldAnimManagerFuncs sSkyCloudsAnimFuncs;

void InitFog(DistWorldSystem *system);

void Dummy0224B3F4(DistWorldSystem *system);

void InitGhostPropManager(DistWorldSystem *system, DistWorldGhostPropManager *ghostPropMan, const DistWorldGhostPropHeader *header, const DistWorldGhostPropTemplate *ghostPropTemplateList, int mapHeaderID, u32 hiddenGhostPropGroups);

void InitActiveGhostPropManager(DistWorldSystem *system, BOOL useDefaultVisibility);

void InitInactiveGhostPropManager(DistWorldSystem *system);

void InitAllGhostPropManagers(DistWorldSystem *system)
{
    InitActiveGhostPropManager(system, FALSE);
    InitInactiveGhostPropManager(system);
}

void FinishGhostPropManager(DistWorldGhostPropManager *ghostPropMan);

void FinishAllGhostPropManagers(DistWorldSystem *system);

void FinishActiveGhostPropManager(DistWorldSystem *system);

void FinishInactiveGhostPropManager(DistWorldSystem *system);

void ResetActiveGhostPropManager(DistWorldSystem *system);

void ResetInactiveGhostPropManager(DistWorldSystem *system);

void MoveActiveGhostPropManagerToInactive(DistWorldSystem *system);

void MoveInactiveGhostPropManagerToActive(DistWorldSystem *system);

void HideGhostPropGroup(DistWorldSystem *system, u32 groupID);

void ShowGhostPropGroup(DistWorldSystem *system, u32 groupID);

BOOL IsActiveGhostPropGroupHidden(DistWorldSystem *system, u32 groupID);

BOOL IsInactiveGhostPropGroupHidden(DistWorldSystem *system, u32 groupID);

void PersistActiveHiddenGhostPropGroups(DistWorldSystem *system);

void InitAllGhostPropAnimManagers(DistWorldSystem *system, DistWorldGhostPropManager *ghostPropMan, const DistWorldGhostPropTemplate *iter, int mapHeaderID);

OverworldAnimManager *InitGhostPropAnimManager(DistWorldSystem *system, int animManIndex, int mapHeaderID, const DistWorldGhostPropTemplate *ghostPropTemplate);

void HandleGhostPropTriggerAt(DistWorldSystem *system, int tileX, int tileY, int tileZ, enum FaceDirection direction);

BOOL HasActiveGhostProp2(DistWorldSystem *system, u32 propKind);

BOOL HasActiveGhostPropAnim(DistWorldSystem *system, u32 animKind);

BOOL HasActiveGhostProp(DistWorldSystem *system, int propKind);

u16 GetAnimManagerGhostPropKind(OverworldAnimManager *animMan);

BOOL DistWorldPlatformProp_AnimInit(OverworldAnimManager *animMan, void *context);

void DistWorldPlatformProp_AnimExit(OverworldAnimManager *animMan, void *context);

extern const fx32 sPlatformPropAnimOffsets[PLATFORM_PROP_ANIM_TIMING_COUNT];

void DistWorldPlatformProp_AnimTick(OverworldAnimManager *animMan, void *context);

void DistWorldPlatformProp_AnimRender(OverworldAnimManager *animMan, void *context);

BOOL DistWorldObstacleProp_AnimInit(OverworldAnimManager *animMan, void *context);

void DistWorldObstacleProp_AnimExit(OverworldAnimManager *animMan, void *context);

void DistWorldObstacleProp_AnimTick(OverworldAnimManager *animMan, void *context);

void DistWorldObstacleProp_AnimRender(OverworldAnimManager *animMan, void *context);

void InitMapElements(DistWorldSystem *system);

void FreeMapElements(DistWorldSystem *system);

void PrepareLoadingActiveFloor(DistWorldSystem *system, u32 mapHeaderID);

void PrepareLoadingInactiveFloor(DistWorldSystem *system, u32 mapHeaderID);

void DistWorldMapInfoFile_Load(NARC *mainNARC, DistWorldMapInfoFile *mapInfoFile);

void DistWorldMapInfoFile_LoadSafe(DistWorldSystem *system);

void DistWorldMapInfoFile_Free(DistWorldMapInfoFile *mapInfoFile);

void FreeMapInfoFile(DistWorldSystem *system);

const DistWorldMapInfo *DistWorldMapInfoFile_FindForMap(const DistWorldMapInfoFile *mapInfoFile, enum MapHeaderID mapHeaderID);

const DistWorldMapInfo *FindMapInfo(DistWorldSystem *system, enum MapHeaderID mapHeaderID);

u32 FindMapFileIndex(DistWorldSystem *system, enum MapHeaderID mapHeaderID);

void DistWorldMapInfoFile_FindMapOffsets(const DistWorldMapInfoFile *mapInfoFile, int mapHeaderID, int *offsetTileX, int *offsetAltitude, int *offsetTileZ);

void FindMapOffsets(DistWorldSystem *system, int mapHeaderID, int *offsetTileX, int *offsetAltitude, int *offsetTileZ);

void DistWorldMapFile_Load(DistWorldSystem *system, DistWorldMapFile *file, enum MapHeaderID mapHeaderID);

void LoadMapFiles(DistWorldSystem *system, enum MapHeaderID mapHeaderID, int nextMapHeaderID);

void LoadActiveMapFile(DistWorldSystem *system, enum MapHeaderID mapHeaderID);

void LoadInactiveMapFile(DistWorldSystem *system, enum MapHeaderID mapHeaderID);

void DistWorldMapFile_Invalidate(DistWorldMapFile *file);

void DistWorldMapFile_Free(DistWorldMapFile *file);

void FreeMapFiles(DistWorldSystem *system);

void FreeActiveMapFile(DistWorldSystem *system);

void FreeInactiveMapFile(DistWorldSystem *system);

void MoveActiveMapFileToInactive(DistWorldSystem *system);

void MoveInactiveMapFileToActive(DistWorldSystem *system);

int DistWorldMapFile_GetFloatingPlatformSectionSize(DistWorldMapFile *file);

int DistWorldMapFile_GetFloatingPlatformCount(DistWorldMapFile *file);

DistWorldFloatingPlatformTemplate *DistWorldMapFile_GetFloatingPlatformSectionTemplates(DistWorldMapFile *file);

int DistWorldMapFile_GetFloatingPlatformJumpPointSectionSize(DistWorldMapFile *file);

int DistWorldMapFile_GetFloatingPlatformJumpPointCount(DistWorldMapFile *file);

DistWorldFloatingPlatformJumpPointTemplate *DistWorldMapFile_GetFloatingPlatformJumpPointTemplates(DistWorldMapFile *file);

int DistWorldMapFile_GetCameraAngleSectionSize(DistWorldMapFile *file);

int DistWorldMapFile_GetCameraAngleCount(DistWorldMapFile *file);

DistWorldCameraAngleTemplate *DistWorldMapFile_GetCameraAngleTemplates(DistWorldMapFile *file);

int GetActiveGhostPropFileSectionSize(DistWorldSystem *system);

int GetInactiveGhostPropFileSectionSize(DistWorldSystem *system);

const DistWorldGhostPropHeader *DistWorldMapFile_GetGhostPropHeader(DistWorldMapFile *file);

const DistWorldGhostPropTemplate *DistWorldMapFile_GetGhostPropTemplates(DistWorldMapFile *file);

const DistWorldGhostPropTrigger *DistWorldMapFile_GetGhostPropTriggers(DistWorldMapFile *file);

void InitFloatingPlatformManager(DistWorldSystem *system);

void ResetFloatingPlatformManager(DistWorldSystem *system);

BOOL HasFloatingPlatformAtCoords(DistWorldSystem *system, int tileX, int tileY, int tileZ, s16 floatingPlatformKind);

void FindAndPrepareNewCurrentFloatingPlatform(DistWorldSystem *system, int tileX, int tileY, int tileZ, s16 floatingPlatformKind);

void PrepareNewCurrentFloatingPlatform(DistWorldSystem *system, u32 floatingPlatformIndex);

void FreeFloatingPlatformManagerTerrainAttrs(DistWorldSystem *system);

u32 GetCurrentFloatingPlatformKind2(DistWorldSystem *system);

u32 GetCurrentFloatingPlatformKind(DistWorldSystem *system);

u32 GetCurrentFloatingPlatformKindSafely(DistWorldSystem *system, int tileX, int tileY, int tileZ);

void LoadFloatingPlatformTerrainAttributes(DistWorldSystem *system, u32 distortionWorldAttrID);

u16 GetCurrentFloatingPlatformTileAttributesRelative(DistWorldSystem *system, int tileRelativeVerticalPos, int tileRelativeHorizontalPos);

u16 GetCurrentFloatingPlatformTileAttributes(DistWorldSystem *system, int tileX, int tileY, int tileZ);

void InitFloatingPlatformJumpPoint(DistWorldSystem *system);

void ResetFloatingPlatformJumpPoint(DistWorldSystem *system);

const DistWorldFloatingPlatformJumpPointTemplate *FindFloatingPlatformJumpPointAt(DistWorldSystem *system, int playerX, int playerY, int playerZ, enum FaceDirection playerDir);

void InitCameraAngleTemplates(DistWorldSystem *system);

void ResetCameraAngleTemplates(DistWorldSystem *system);

const DistWorldCameraAngleTemplate *FindCameraAngleForPlayerPosition(DistWorldSystem *system, int playerX, int playerY, int playerZ, enum FaceDirection playerDir);

void DistWorldGhostPropData_InitFromFile(DistWorldMapFile *file, DistWorldGhostPropData *data);

void InitActiveGhostPropData(DistWorldSystem *system);

void InitInactiveGhostPropData(DistWorldSystem *system);

void InitAllGhostPropData(DistWorldSystem *system);

void DistWorldGhostPropData_Reset(DistWorldGhostPropData *data);

void ResetActiveGhostPropData(DistWorldSystem *system);

void ResetInactiveGhostPropData(DistWorldSystem *system);

void ResetAllGhostPropData(DistWorldSystem *system);

void MoveActiveGhostPropDataToInactive(DistWorldSystem *system);

void MoveInactiveGhostPropDataToActive(DistWorldSystem *system);

const DistWorldGhostPropHeader *GetActiveGhostPropHeader(DistWorldSystem *system);

const DistWorldGhostPropHeader *GetInactiveGhostPropHeader(DistWorldSystem *system);

const DistWorldGhostPropTemplate *GetActiveGhostPropTemplates(DistWorldSystem *system);

const DistWorldGhostPropTemplate *GetInactiveGhostPropTemplates(DistWorldSystem *system);

const DistWorldGhostPropTrigger *GetActiveGhostPropTriggers(DistWorldSystem *system);

void InitialLoadInactiveFloor(DistWorldSystem *system);

void FreeInactiveFloor(DistWorldSystem *system);

void RenderInactiveFloor(DistWorldSystem *system);

void DistWorld_RenderInactiveFloor(FieldSystem *fieldSystem);

void DistWorld_TickInactiveFloor(FieldSystem *fieldSystem);

void LoadInactiveFloorNext(DistWorldSystem *system);

void LoadInactiveFloorPrevious(DistWorldSystem *system);

#if defined(SDK_PORT) || defined(NONMATCHING)
extern const FloorLoadHandler sLoadNextFloorHandlers[FLOOR_LOAD_NEXT_STATE_COUNT] __asm__("dp_plat_overlay009_ov9_02249960_sLoadNextFloorHandlers");
#else
extern const FloorLoadHandler sLoadNextFloorHandlers[FLOOR_LOAD_NEXT_STATE_COUNT];
#endif
#if defined(SDK_PORT) || defined(NONMATCHING)
extern const FloorLoadHandler sLoadPreviousFloorHandlers[FLOOR_LOAD_PREVIOUS_STATE_COUNT] __asm__("dp_plat_overlay009_ov9_02249960_sLoadPreviousFloorHandlers");
#else
extern const FloorLoadHandler sLoadPreviousFloorHandlers[FLOOR_LOAD_PREVIOUS_STATE_COUNT];
#endif

void SetAllLoadedMapsValid(LandDataManager *landDataMan, BOOL valid);

void StartLoadFloorTask(DistWorldSystem *system);

void FinishLoadFloorTask(DistWorldSystem *system);

void Task_LoadFloor(SysTask *sysTask, void *sysTaskParam);

void Dummy0224CC4C(DistWorldSystem *system);

void LoadFloor(DistWorldSystem *system, DistWorldMovingPlatformPropAnimator *movingPlatformAnimator, enum FloorLoadDirection loadDir);

BOOL IsFloorLoaderActive(DistWorldSystem *system);

int FloorLoadNext_PrepareUnloadActive(DistWorldSystem *system, DistWorldFloorLoader *floorLoader);

int FloorLoadNext_MoveInactiveToActive(DistWorldSystem *system, DistWorldFloorLoader *floorLoader);

int FloorLoadNext_PrepareLoadInactive(DistWorldSystem *system, DistWorldFloorLoader *floorLoader);

int FloorLoadNext_LoadInactive(DistWorldSystem *system, DistWorldFloorLoader *floorLoader);

int FloorLoadNext_Finish(DistWorldSystem *system, DistWorldFloorLoader *floorLoader);

extern const FloorLoadHandler sLoadNextFloorHandlers[FLOOR_LOAD_NEXT_STATE_COUNT];

int FloorLoadPrevious_PrepareUnloadInactive(DistWorldSystem *system, DistWorldFloorLoader *floorLoader);

int FloorLoadPrevious_PrepareLoadActive(DistWorldSystem *system, DistWorldFloorLoader *floorLoader);

int FloorLoadPrevious_LoadActive(DistWorldSystem *system, DistWorldFloorLoader *floorLoader);

int FloorLoadPrevious_Finish(DistWorldSystem *system, DistWorldFloorLoader *floorLoader);

extern const FloorLoadHandler sLoadPreviousFloorHandlers[FLOOR_LOAD_PREVIOUS_STATE_COUNT];

BOOL HandleElevatorPlatformPropAnimatorAt(DistWorldSystem *system, int playerX, int playerY, int playerZ);

#if defined(SDK_PORT) || defined(NONMATCHING)
extern const ElevatorPlatformHandler sElevatorPlatformHandlers[ELEVATOR_PLATFORM_STATE_COUNT] __asm__("dp_plat_overlay009_ov9_02249960_sElevatorPlatformHandlers");
#else
extern const ElevatorPlatformHandler sElevatorPlatformHandlers[ELEVATOR_PLATFORM_STATE_COUNT];
#endif

void CreateElevatorPlatformHandlerTask(DistWorldSystem *system, DistWorldMovingPlatformPropAnimator *animator);

BOOL CallElevatorPlatformHandler(FieldTask *task);

int DistWorldElevatorPlatform_BeginMovement(DistWorldSystem *system, DistWorldElevatorPlatform *elevatorPlatform);

int DistWorldElevatorPlatform_Vibrate(DistWorldSystem *system, DistWorldElevatorPlatform *elevatorPlatform);

int DistWorldElevatorPlatform_MoveFirstHalf(DistWorldSystem *system, DistWorldElevatorPlatform *elevatorPlatform);

int DistWorldElevatorPlatform_ChangeMaps(DistWorldSystem *system, DistWorldElevatorPlatform *elevatorPlatform);

int DistWorldElevatorPlatform_MoveSecondHalf(DistWorldSystem *system, DistWorldElevatorPlatform *elevatorPlatform);

int DistWorldElevatorPlatform_EndMovement(DistWorldSystem *system, DistWorldElevatorPlatform *elevatorPlatform);

extern const MapObjectAnimCmd sCyrusB4FLeftmostAnimCmds[3];

extern const MapObjectAnimCmd sCyrusB4FMiddleAnimCmds[3];

extern const MapObjectAnimCmd sCyrusB4FRightmostAnimCmds[2];

extern const MapObjectAnimCmd *const sCyrusB4FAnimCmds[3];

int DistWorldElevatorPlatform_CyrusB4FStartAnimation(DistWorldSystem *system, DistWorldElevatorPlatform *elevatorPlatform);

int DistWorldElevatorPlatform_CyrusB4FEndAnimation(DistWorldSystem *system, DistWorldElevatorPlatform *elevatorPlatform);

extern const ElevatorPlatformHandler sElevatorPlatformHandlers[ELEVATOR_PLATFORM_STATE_COUNT];

const DistWorldMapConnections *GetConnectionsForMap(int mapHeaderID);

void InitPropRenderBuffers(DistWorldSystem *system);

void LoadProp3DModel(DistWorldSystem *system, u32 propKind);

void FreeProp3DModel(DistWorldSystem *system, u32 propKind);

Simple3DModel *GetProp3DModel(DistWorldSystem *system, u32 propKind);

void LoadPropAnimSet(DistWorldSystem *system, u32 animKind);

void FreePropAnimSet(DistWorldSystem *system, u32 animKind);

DistWorldPropRenderer *DistWorldPropRenderer_Init(DistWorldSystem *system, u32 propKind, BOOL *alreadyInit);

void DistWorldPropRenderer_Invalidate(DistWorldSystem *system, DistWorldPropRenderer *propRenderer);

void DistWorldPropRenderer_InvalidateAnimated(DistWorldSystem *system, DistWorldPropRenderer *propRenderer);

void InvalidateAllPropRenderersOfKind(DistWorldSystem *system, int propKind);

void FreePropRenderBuffers(DistWorldSystem *system);

void LoadRenderBuffersForPropEx(DistWorldSystem *system, u32 propKind, u32 animKind, Simple3DRenderObj *renderObj, Simple3DAnimation *animation);

void LoadRenderBuffersForProp(DistWorldSystem *system, int propKind, Simple3DRenderObj *renderObj, Simple3DAnimation *animation);

void SetPropOpacityAndPolygonID(DistWorldSystem *system, int propKind, int opacity, int polygonID);

void SetPropOpacity(DistWorldSystem *system, int propKind, int opacity);

void SetPropPolygonID(DistWorldSystem *system, int propKind, int polygonID);

BOOL DistWorldPropAnimInfo_IsAnimKindValid(int propKind);

BOOL DistWorldPropAnimInfo_IsStatic(int propKind);

void FreeUnusedPropRenderers(DistWorldSystem *system);

BOOL IsPropInView(DistWorldSystem *system, int propKind, VecFx32 *pos);

void ResetMovingPlatformManager(DistWorldSystem *system);

void FinishAllMovingPlatformPropAnimators(DistWorldSystem *system);

void FinishMovingPlatformPropAnimatorForMap(DistWorldSystem *system, u32 mapHeaderID);

void InitMovingPlatformPropsForCurrentAndNextMaps(DistWorldSystem *system);

void InitMovingPlatformPropsForMap(DistWorldSystem *system, u32 mapHeaderID);

void InitMovingPlatformPropsForMapEx(DistWorldSystem *system, const DistWorldMovingPlatformMapTemplates *mapTemplates, u32 mapHeaderID);

void InitSpecificMovingPlatformPropForMap(DistWorldSystem *system, u32 mapHeaderID, int index);

DistWorldMovingPlatformPropAnimator *FindUnusedMovingPlatformPropAnimator(DistWorldSystem *system);

DistWorldMovingPlatformPropAnimator *GetAnimatorForMovingPlatform(DistWorldSystem *system, u32 index, u32 mapHeaderID);

const DistWorldMovingPlatformMapTemplates *GetMovingPlatformsTemplatesForMap(u32 mapHeaderID);

const DistWorldMovingPlatformTemplate *GetMovingPlatformTemplateForMap(u32 mapHeaderID, u32 index);

const DistWorldElevatorPlatformPath *GetMovingPlatformElevatorPath(u32 index);

MapObject *AddMovingPlatformMapObject(DistWorldSystem *system, int tileX, int tileY, int tileZ, int index, int elevatorPathIndex, u32 mapHeaderID);

void DistWorldMovingPlatformPropAnimator_InitFromMapObject(DistWorldSystem *system, DistWorldMovingPlatformPropAnimator *animator, MapObject *mapObj);

OverworldAnimManager *InitAnimManagerForMovingPlatform(DistWorldSystem *system, DistWorldMovingPlatformPropAnimator *animator);

void DistWorldMovingPlatformPropAnimator_InitFromTemplate(DistWorldSystem *system, DistWorldMovingPlatformPropAnimator *animator, const DistWorldMovingPlatformTemplate *movingPlatformTemplate, u32 mapHeaderID);

void DistWorldMovingPlatformPropAnimator_Finish(DistWorldSystem *system, DistWorldMovingPlatformPropAnimator *animator);

void DistWorldMovingPlatformPropAnimator_FinishAndDeleteMapObject(DistWorldSystem *system, DistWorldMovingPlatformPropAnimator *animator);

void DistWorldMovingPlatformPropAnimator_ChangeMaps(DistWorldSystem *system, DistWorldMovingPlatformPropAnimator *animator, u32 mapHeaderID);

void DistWorldMovingPlatformPropAnimator_SetPreventDeletion(DistWorldMovingPlatformPropAnimator *animator, BOOL preventDeletion);

BOOL HasActiveMovingPlatformProp2(DistWorldSystem *system, u32 propKind);

BOOL HasActiveMovingPlatformPropAnim(DistWorldSystem *system, u32 animKind);

BOOL HasActiveMovingPlatformProp(DistWorldSystem *system, int propKind);

DistWorldMovingPlatformPropAnimator *FindMovingPlatformPropAnimatorAt(DistWorldSystem *system, int tileX, int tileY, int tileZ, u32 mapHeaderID);

int DistWorldMovingPlatformProp_AnimInit(OverworldAnimManager *animMan, void *context);

void DistWorldMovingPlatformProp_AnimExit(OverworldAnimManager *animMan, void *context);

void DistWorldMovingPlatformProp_AnimTick(OverworldAnimManager *animMan, void *context);

void DistWorldMovingPlatformProp_AnimRender(OverworldAnimManager *animMan, void *context);

extern const OverworldAnimManagerFuncs sMovingPlatformPropAnimFuncs;

VecFx32 *GetMovingPlatformPropPos(OverworldAnimManager *animMan);

void UnloadEvent(DistWorldSystem *system);

void Dummy0224E34C(DistWorldSystem *system);

void LoadEvent(DistWorldSystem *system, const DistWorldEventCmd *cmds);

void *ResetLoadedEventDataBuffer(DistWorldSystem *system, u32 size);

void *GetLoadedEventDataBuffer(DistWorldSystem *system);

BOOL CallLoadedEventHandler(DistWorldSystem *system, FieldTask *task);

const DistWorldEvent *GetEventsForMap(u32 mapHeaderID);

BOOL HandleEventAt(DistWorldSystem *system, int playerX, int playerY, int playerZ);

void RunEventCommands(DistWorldSystem *system, const DistWorldEventCmd *cmds);

void RunEvent(DistWorldSystem *system, const DistWorldEvent *event);

BOOL FieldTask_CallLoadedEventHandler(FieldTask *task);

int EventCmdSetMapObjectAnimation_Init(DistWorldSystem *system, FieldTask *task, u16 *cmdState, const void *params);

int EventCmdSetMapObjectAnimation_Start(DistWorldSystem *system, FieldTask *task, u16 *cmdState, const void *params);

int EventCmdSetMapObjectAnimation_Finish(DistWorldSystem *system, FieldTask *task, u16 *cmdState, const void *params);

extern const DistWorldEventCmdHandler sSetMapObjectAnimationHandlers[];

int EventCmdMovePlatform_BeginMovement(DistWorldSystem *system, FieldTask *task, u16 *cmdState, const void *params);

int EventCmdMovePlatform_Vibrate(DistWorldSystem *system, FieldTask *task, u16 *cmdState, const void *params);

int EventCmdMovePlatform_Move(DistWorldSystem *system, FieldTask *task, u16 *cmdState, const void *params);

int EventCmdMovePlatform_EndMovement(DistWorldSystem *system, FieldTask *task, u16 *cmdState, const void *params);

extern const DistWorldEventCmdHandler sMovePlatformHandlers[];

int EventCmdAddMapObjWithLocalID_Handle(DistWorldSystem *system, FieldTask *task, u16 *cmdState, const void *params);

extern const DistWorldEventCmdHandler sAddMapObjWithLocalIDHandlers[1];

int EventCmdDeleteMapObjWithLocalID_Handle(DistWorldSystem *system, FieldTask *task, u16 *cmdState, const void *params);

extern const DistWorldEventCmdHandler sDeleteMapObjWithLocalIDHandlers[1];

extern const DistWorldGiratinaShadowTemplate sGiratinaShadowExternal[GIRATINA_SHADOW_EXTERNAL_COUNT];

void DistWorld_StartGiratinaShadowEvent(FieldSystem *fieldSystem, u16 eventIndex);

void DistWorld_FinishGiratinaShadowEvent(FieldSystem *fieldSystem);

void LoadGiratinaShadowPropRenderer(DistWorldSystem *system);

void FreeGiratinaShadowPropRenderer(DistWorldSystem *system);

void LoadGiratinaShadowPropAnimation(DistWorldSystem *system, const DistWorldGiratinaShadowTemplate *giratinaTemplate);

BOOL IsGiratinaShadowAnimationFinished(DistWorldSystem *system);

void Dummy0224E984(DistWorldSystem *system);

void FinishGiratinaShadowPropRenderer(DistWorldSystem *system);

BOOL IsGiratinaShadowPropRendererValid2(DistWorldSystem *system, u32 propKind);

BOOL IsGiratinaShadowPropRendererAnimValid(DistWorldSystem *system, u32 animKind);

BOOL IsGiratinaShadowPropRendererValid(DistWorldSystem *system, int propKind);

extern const Simple3DRotationAngles sGiratinaShadowPropRotAngles[5];

BOOL DistWorldGiratinaShadowProp_AnimInit(OverworldAnimManager *animMan, void *context);

void DistWorldGiratinaShadowProp_AnimExit(OverworldAnimManager *animMan, void *context);

void DistWorldGiratinaShadowProp_AnimTick(OverworldAnimManager *animMan, void *context);

void DistWorldGiratinaShadowProp_AnimRender(OverworldAnimManager *animMan, void *context);

extern const OverworldAnimManagerFuncs sGiratinaShadowPropAnimFuncs;

void InitSimplePropsForCurrentAndNextMaps(DistWorldSystem *system);

void FinishAllSimplePropAnimators(DistWorldSystem *system);

void DistWorldMapSimplePropAnimator_Finish(DistWorldSimplePropAnimator *animator);

void InitSimplePropAnimation(DistWorldSystem *system, DistWorldSimplePropAnimator *animator, const DistWorldSimplePropTemplate *simplePropTemplate, u32 mapHeaderID);

void InitSimplePropsFromTemplates(DistWorldSystem *system, const DistWorldSimplePropMapTemplates *mapTemplates);

void InitSimplePropsForMap(DistWorldSystem *system, u32 mapHeaderID);

DistWorldSimplePropAnimator *FindUnusedSimplePropAnimator(DistWorldSystem *system);

void FinishSimplePropAnimatorForMap(DistWorldSystem *system, u32 mapHeaderID);

BOOL HasActiveSimpleProp(DistWorldSystem *system, int propKind);

BOOL HasActiveSimpleProp2(DistWorldSystem *system, u32 propKind);

BOOL HasActiveSimplePropAnim(DistWorldSystem *system, u32 animKind);

BOOL DistWorldSimpleProp_AnimInit(OverworldAnimManager *animMan, void *context);

void DistWorldSimpleProp_AnimExit(OverworldAnimManager *animMan, void *context);

void DistWorldSimpleProp_AnimTick(OverworldAnimManager *animMan, void *context);

void DistWorldSimpleProp_AnimRender(OverworldAnimManager *animMan, void *context);

extern const OverworldAnimManagerFuncs sSimplePropAnimFuncs;

void AddMapObjectsForCurrentAndNextMap(DistWorldSystem *system);

void Dummy0224EE6C(DistWorldSystem *system);

void DeleteMapObject(DistWorldSystem *system, MapObject *mapObj);

MapObject **FindFreeMapObjectSlot(DistWorldSystem *system);

MapObject *FindExistingMapObjectByEvent(DistWorldSystem *system, const ObjectEvent *objEvent, u32 mapHeaderID);

BOOL CheckFlagConditionForObjectEvent(DistWorldSystem *system, const DistWorldObjectEvent *objEvent, BOOL isManual);

BOOL AddMapObjectFromEvent(DistWorldSystem *system, MapObject **mapObj, const DistWorldObjectEvent *objEvent, u32 mapHeaderID, u16 isManual);

BOOL AddMapObjectsFromIter(DistWorldSystem *system, const DistWorldObjectEvent **objEventsIter, u32 mapHeaderID);

void AddMapObjectsForMap(DistWorldSystem *system, u32 mapHeaderID);

void DeleteMapObjectsForMap(DistWorldSystem *system, u32 mapHeaderID);

MapObject *AddMapObjectWithLocalID(DistWorldSystem *system, u32 mapHeaderID, u16 mapObjLocalID);

void DistWorld_AddMapObjectWithLocalID(FieldSystem *fieldSystem, u16 mapObjLocalID);

void DistWorld_DeleteMapObjectWithLocalID(FieldSystem *fieldSystem, u16 mapObjLocalID);

BOOL IsMapObjectManaged(DistWorldSystem *system, MapObject *mapObj);

extern const DistWorldBoulderFallLocation sBoulderFallLocations[15];

BOOL FindBoulderFallLocationFlag(u32 mapHeaderID, int boulderTileX, int boulderTileZ, u32 *flagIndex);

BOOL DistWorld_WillBoulderBeAtFallLocation(const MapObject *boulderMapObj, enum FaceDirection boulderDir);

BOOL FindMapObjectBoulderFallLocationFlag(const MapObject *boulderMapObj, u32 *flagIndex);

BOOL DistWorld_IsBoulderAtFallLocation(const MapObject *boulderMapObj);

DistWorldFallingBoulder *DistWorldFallingBoulder_New(FieldSystem *fieldSystem, FieldTask *boulderFieldTask, MapObject *boulderMapObj);

BOOL DistWorldFallingBoulder_TickToB6F(DistWorldFallingBoulder *boulder);

BOOL DistWorldFallingBoulder_TickToCorrectPit(DistWorldFallingBoulder *boulder);

BOOL DistWorldFallingBoulder_TickToWrongPit(DistWorldFallingBoulder *boulder);

BOOL DistWorldFallingBoulder_Tick(DistWorldFallingBoulder *boulder);

void InitSkyBackgroundDarkness(DistWorldSystem *system);

void Dummy0224F760(DistWorldSystem *system);

void RecalculateSkyBackgroundDarkness(DistWorldSystem *system);

void UpdateSkyPalettes(DistWorldSystem *system);

void SetSkyBackgroundDarknessCalculationDisabled(DistWorldSystem *system, BOOL disabled);

void SetSkyBackgroundDarknessLevel(DistWorldSystem *system, s16 level);

void CalculateTintedColor(GXRgb baseRawColor, GXRgb tintRawColor, u16 tintLevel, GXRgb *outColor);

void CmdRunDataCascadeBase_InitFromParams(DistWorldSystem *system, CmdRunDataCascadeBase *runData, const CmdParamsCascadeBase *params, const VecFx32 *playerPos);

void CmdRunDataCascadeBase_InitBobbing(CmdRunDataCascadeBase *runData, enum Axis axis, fx32 delta, fx32 max);

BOOL CmdRunDataCascadeBase_Update(DistWorldSystem *system, CmdRunDataCascadeBase *runData);

extern const DistWorldCameraAngleTemplate sCascadeDownFirstCameraAngle;

extern const DistWorldCameraAngleTemplate sCascadeDownSecondCameraAngle;

void UpdateCascadeDownCamera(DistWorldSystem *system, CmdRunDataCascadeDown *runData);

int EventCmdCascadeDown_Init(DistWorldSystem *system, FieldTask *task, u16 *cmdState, const void *params);

int EventCmdCascadeDown_RotatePlayer(DistWorldSystem *system, FieldTask *task, u16 *cmdState, const void *params);

int EventCmdCascadeDown_CascadeDown(DistWorldSystem *system, FieldTask *task, u16 *cmdState, const void *params);

int EventCmdCascadeDown_FinishCascading(DistWorldSystem *system, FieldTask *task, u16 *cmdState, const void *params);

int EventCmdCascadeDown_MoveAway(DistWorldSystem *system, FieldTask *task, u16 *cmdState, const void *params);

extern const DistWorldEventCmdHandler sCascadeDownHandlers[];

extern const DistWorldCameraAngleTemplate sCascadeUpCameraAngle;

void UpdateCascadeUpCamera(DistWorldSystem *system, CmdRunDataCascadeUp *runData);

int EventCmdCascadeUp_Init(DistWorldSystem *system, FieldTask *task, u16 *cmdState, const void *params);

int EventCmdCascadeUp_RotatePlayer(DistWorldSystem *system, FieldTask *task, u16 *cmdState, const void *params);

int EventCmdCascadeUp_CascadeUp(DistWorldSystem *system, FieldTask *task, u16 *cmdState, const void *params);

int EventCmdCascadeUp_FinishCascading(DistWorldSystem *system, FieldTask *task, u16 *cmdState, const void *params);

int EventCmdCascadeUp_MoveAway(DistWorldSystem *system, FieldTask *task, u16 *cmdState, const void *params);

extern const DistWorldEventCmdHandler sCascadeUpHandlers[];

int EventCmdStartScript_Handle(DistWorldSystem *system, FieldTask *task, u16 *cmdState, const void *params);

int EventCmdStartScript_Finish(DistWorldSystem *system, FieldTask *task, u16 *cmdState, const void *params);

extern const DistWorldEventCmdHandler sStartScriptHandlers[2];

int EventCmdSetDistortionWorldProgress_Handle(DistWorldSystem *system, FieldTask *task, u16 *cmdState, const void *params);

extern const DistWorldEventCmdHandler sSetDistortionWorldProgressHandlers[1];

int EventCmdSetGiratinaAnimationFlag_Handle(DistWorldSystem *system, FieldTask *task, u16 *cmdState, const void *params);

extern const DistWorldEventCmdHandler sSetGiratinaAnimationFlagHandlers[1];

int EventCmdSetPuzzleFlag_Handle(DistWorldSystem *system, FieldTask *task, u16 *cmdState, const void *params);

extern const DistWorldEventCmdHandler sSetPuzzleFlagHandlers[1];

int EventCmdClearPuzzleFlag_Handle(DistWorldSystem *system, FieldTask *task, u16 *cmdState, const void *params);

extern const DistWorldEventCmdHandler sClearPuzzleFlagHandlers[1];

int EventCmdShowGiratinaShadow_Load(DistWorldSystem *system, FieldTask *task, u16 *cmdState, const void *params);

int EventCmdShowGiratinaShadow_Finish(DistWorldSystem *system, FieldTask *task, u16 *cmdState, const void *params);

extern const DistWorldEventCmdHandler sEventCmdShowGiratinaShadow[];

extern const GXRgb sGiratinaSpriteBasePalette[PALETTE_SIZE];

void CmdRunDataPlayGiratinaArrival_UpdateSpritePalette(CmdRunDataPlayGiratinaArrival *runData);

void DistWorld_ApplyGiratinaSpritePalette(FieldSystem *fieldSystem);

int EventCmdPlayGiratinaArrival_InitMapObject(DistWorldSystem *system, FieldTask *task, u16 *cmdState, const void *params);

int EventCmdPlayGiratinaArrival_InitSpriteAndSky(DistWorldSystem *system, FieldTask *task, u16 *cmdState, const void *params);

int EventCmdPlayGiratinaArrival_Descend(DistWorldSystem *system, FieldTask *task, u16 *cmdState, const void *params);

int EventCmdPlayGiratinaArrival_BrightenSprite(DistWorldSystem *system, FieldTask *task, u16 *cmdState, const void *params);

int EventCmdPlayGiratinaArrival_Wait(DistWorldSystem *system, FieldTask *task, u16 *cmdState, const void *params);

extern const DistWorldEventCmdHandler sPlayGiratinaArrivalHandlers[];

int EventCmdShowUxieBoulderTuto_Init(DistWorldSystem *system, FieldTask *task, u16 *cmdState, const void *params);

int EventCmdShowUxieBoulderTuto_Ascend(DistWorldSystem *system, FieldTask *task, u16 *cmdState, const void *params);

int EventCmdShowUxieBoulderTuto_MoveToBoulder(DistWorldSystem *system, FieldTask *task, u16 *cmdState, const void *params);

int EventCmdShowUxieBoulderTuto_Hover(DistWorldSystem *system, FieldTask *task, u16 *cmdState, const void *params);

int EventCmdShowUxieBoulderTuto_MoveAway(DistWorldSystem *system, FieldTask *task, u16 *cmdState, const void *params);

int EventCmdShowUxieBoulderTuto_Descend(DistWorldSystem *system, FieldTask *task, u16 *cmdState, const void *params);

extern const DistWorldEventCmdHandler sShowUxieBoulderTutoHandlers[];

extern const MapObjectAnimCmd sAzelfBoulderTutoAnimation[7];

int EventCmdShowAzelfBoulderTuto_Init(DistWorldSystem *system, FieldTask *task, u16 *cmdState, const void *params);

int EventCmdShowAzelfBoulderTuto_Ascend(DistWorldSystem *system, FieldTask *task, u16 *cmdState, const void *params);

int EventCmdShowAzelfBoulderTuto_WaitForAnimation(DistWorldSystem *system, FieldTask *task, u16 *cmdState, const void *params);

int EventCmdShowAzelfBoulderTuto_Descend(DistWorldSystem *system, FieldTask *task, u16 *cmdState, const void *params);

extern const DistWorldEventCmdHandler sShowAzelfBoulderTutoHandlers[];

extern const MapObjectAnimCmd sMespritBoulderTutoAnimationPokemonTop[18];

extern const MapObjectAnimCmd sMespritBoulderTutoAnimationPokemonBottom[19];

extern const MapObjectAnimCmd sMespritBoulderTutoAnimationPlayerTop[20];

extern const MapObjectAnimCmd sMespritBoulderTutoAnimationPlayerBottom[20];

int EventCmdShowMespritBoulderTuto_Init(DistWorldSystem *system, FieldTask *task, u16 *cmdState, const void *params);

int EventCmdShowMespritBoulderTuto_Ascend(DistWorldSystem *system, FieldTask *task, u16 *cmdState, const void *params);

int EventCmdShowMespritBoulderTuto_WaitForAnimation(DistWorldSystem *system, FieldTask *task, u16 *cmdState, const void *params);

int EventCmdShowMespritBoulderTuto_Descend(DistWorldSystem *system, FieldTask *task, u16 *cmdState, const void *params);

extern const DistWorldEventCmdHandler sShowMespritBoulderTutoHandlers[];

extern const DistWorldCameraAngleTemplate sGiratinaRoomPlatformsShownCameraAngle;

int EventCmdShowGiratinaRoomPlatforms_DoCameraTransition(DistWorldSystem *system, FieldTask *task, u16 *cmdState, const void *params);

int EventCmdShowGiratinaRoomPlatforms_ShowPlatforms(DistWorldSystem *system, FieldTask *task, u16 *cmdState, const void *params);

extern const DistWorldEventCmdHandler sShowGiratinaRoomPlatformsHandlers[];

int EventCmdHideGiratinaRoomPlatforms_Init(DistWorldSystem *system, FieldTask *task, u16 *cmdState, const void *params);

int EventCmdHideGiratinaRoomPlatforms_HidePlatforms(DistWorldSystem *system, FieldTask *task, u16 *cmdState, const void *params);

int EventCmdHideGiratinaRoomPlatforms_Wait(DistWorldSystem *system, FieldTask *task, u16 *cmdState, const void *params);

extern const DistWorldEventCmdHandler sHideGiratinaRoomPlatformsHandlers[];

BOOL DistWorldBounds_AreCoordinatesInBounds(int tileX, int tileY, int tileZ, const DistWorldBounds *bounds);

int CalculateCameraAngleDelta(u16 currentAngleComponent, u16 targetAngleComponent);

void ApplyRotationToTarget(s16 *target, s16 angle);

void ApplyRotationToTargetFx32(fx32 *target, fx32 angle);

void GetPlayerPos(DistWorldSystem *system, int *playerX, int *playerY, int *playerZ);

BOOL DistWorld_ArePersistedFeaturesInit(FieldSystem *fieldSystem);

BOOL DistWorld_CheckCollisionOnCurrentFloatingPlatform(FieldSystem *fieldSystem, int tileX, int tileY, int tileZ);

BOOL DistWorld_IsValidTileOnCurrentFloatingPlatform(FieldSystem *fieldSystem, int tileX, int tileY, int tileZ);

BOOL DistWorld_AreCoordsValidOnCurrentFloatingPlatformKind(FieldSystem *fieldSystem, int tileX, int tileY, int tileZ);

void DistWorld_FindAndPrepareNewCurrentFloatingPlatform(FieldSystem *fieldSystem, int tileX, int tileY, int tileZ);

BOOL DistWorld_GetTileBehaviorOnCurrentFloatingPlatform(FieldSystem *fieldSystem, int tileX, int tileY, int tileZ, u32 *tileBehavior);

void DistWorld_LoadFloorOffsets(int mapHeaderID, int *offsetTileX, int *offsetAltitude, int *offsetTileZ);

u32 DistWorldSystem_GetMapHeaderID(DistWorldSystem *system);

enum AvatarDistortionState GetAvatarDistortionStateForFloatingPlatformKind(u32 platformKind);

BOOL CheckFlagCondition(DistWorldSystem *system, enum FlagCondition flagCond, u32 val);

BOOL DistWorld_IsBlockedByCynthia(FieldSystem *fieldSystem, int tileX, int tileZ, int tileY);

void PlaySoundIfNotActive(u16 seqID);

void SetMapObjectPos(MapObject *mapObj, const VecFx32 *pos);

extern const fx32 sFloatingPlatformJumpOffsets[MAP_OBJECT_TILE_SIZE / FX32_ONE];

extern const FloatingPlatformJumpPointHandler sFloatingPlatformJumpPointHandlers[1];

extern const int sSkyCloudsCharNARCIndexes[SKY_CLOUD_RESOURCE_COUNT];

extern const int sSkyCloudsCellNARCIndexes[SKY_CLOUD_RESOURCE_COUNT];

extern const int sSkyCloudsAnimNARCIndexes[SKY_CLOUD_RESOURCE_COUNT];

extern const int sSkyCloudsPlttNARCIndexes[1];

extern const DistWorldSkyCloudResourceIDs sSkyCloudsResIDs[SKY_CLOUD_RESOURCE_COUNT];

extern const DistWorldSkyCloudTemplate sSkyCloudsTemplates[SKY_CLOUD_COUNT];

extern const fx32 sSkyCloudsRotAngleDeltas[SKY_KIND_COUNT][SKY_CLOUD_GROUP_COUNT];

extern const u32 sProp3DModelNARCIndexByKind[PROP_KIND_COUNT];

extern const u32 sPropAnimSetNARCIndexByKind[PROP_ANIM_KIND_COUNT];

// clang-format off
extern const DistWorldPropAnimInfo sPropAnimInfoByKind[PROP_KIND_COUNT];
// clang-format on

extern const VecFx32 sPropInitialPosOffsetByKind[PROP_KIND_COUNT];

extern const VecFx32 sPropScaleByKind[PROP_KIND_COUNT];

extern const OverworldAnimManagerFuncs sPlatformPropAnimFuncs;

extern const OverworldAnimManagerFuncs sObstaclePropAnimFuncs;

extern const OverworldAnimManagerFuncs *const sPropAnimFuncsByKind[PROP_KIND_COUNT];

// clang-format off
extern const DistWorldMapConnections sDistWorldMapConnectionList[DISTORTION_WORLD_MAP_COUNT];
// clang-format on

extern const DistWorldMovingPlatformTemplate sMovingPlatformMapTemplate1F_1;

extern const DistWorldMovingPlatformTemplate *sMovingPlatformsMapTemplates1F[2];

extern const DistWorldMovingPlatformTemplate sMovingPlatformMapTemplateB1F_1;

extern const DistWorldMovingPlatformTemplate sMovingPlatformMapTemplateB1F_2;

extern const DistWorldMovingPlatformTemplate *sMovingPlatformsMapTemplatesB1F[3];

extern const DistWorldMovingPlatformTemplate sMovingPlatformMapTemplateB2F_1;

extern const DistWorldMovingPlatformTemplate sMovingPlatformMapTemplateB2F_2;

extern const DistWorldMovingPlatformTemplate sMovingPlatformMapTemplateB2F_3;

extern const DistWorldMovingPlatformTemplate sMovingPlatformMapTemplateB2F_4;

extern const DistWorldMovingPlatformTemplate sMovingPlatformMapTemplateB2F_5;

extern const DistWorldMovingPlatformTemplate sMovingPlatformMapTemplateB2F_6;

extern const DistWorldMovingPlatformTemplate sMovingPlatformMapTemplateB2F_7;

extern const DistWorldMovingPlatformTemplate sMovingPlatformMapTemplateB2F_8;

extern const DistWorldMovingPlatformTemplate sMovingPlatformMapTemplateB2F_9;

extern const DistWorldMovingPlatformTemplate sMovingPlatformMapTemplateB2F_10;

extern const DistWorldMovingPlatformTemplate sMovingPlatformMapTemplateB2F_11;

extern const DistWorldMovingPlatformTemplate sMovingPlatformMapTemplateB2F_12;

extern const DistWorldMovingPlatformTemplate sMovingPlatformMapTemplateB2F_13;

extern const DistWorldMovingPlatformTemplate sMovingPlatformMapTemplateB2F_14;

extern const DistWorldMovingPlatformTemplate sMovingPlatformMapTemplateB2F_15;

extern const DistWorldMovingPlatformTemplate sMovingPlatformMapTemplateB2F_16;

extern const DistWorldMovingPlatformTemplate sMovingPlatformMapTemplateB2F_17;

extern const DistWorldMovingPlatformTemplate sMovingPlatformMapTemplateB2F_18;

extern const DistWorldMovingPlatformTemplate *sMovingPlatformsMapTemplatesB2F[19];

extern const DistWorldMovingPlatformTemplate sMovingPlatformMapTemplateB3F_1;

extern const DistWorldMovingPlatformTemplate sMovingPlatformMapTemplateB3F_2;

extern const DistWorldMovingPlatformTemplate sMovingPlatformMapTemplateB3F_3;

extern const DistWorldMovingPlatformTemplate sMovingPlatformMapTemplateB3F_4;

extern const DistWorldMovingPlatformTemplate *sMovingPlatformsMapTemplatesB3F[5];

extern const DistWorldMovingPlatformTemplate sMovingPlatformMapTemplateB4F_1;

extern const DistWorldMovingPlatformTemplate sMovingPlatformMapTemplateB4F_2;

extern const DistWorldMovingPlatformTemplate sMovingPlatformMapTemplateB4F_3;

extern const DistWorldMovingPlatformTemplate *sMovingPlatformsMapTemplatesB4F[4];

extern const DistWorldMovingPlatformTemplate sMovingPlatformMapTemplateB5F_1;

extern const DistWorldMovingPlatformTemplate sMovingPlatformMapTemplateB5F_2;

extern const DistWorldMovingPlatformTemplate sMovingPlatformMapTemplateB5F_3;

extern const DistWorldMovingPlatformTemplate *sMovingPlatformsMapTemplatesB5F[4];

extern const DistWorldMovingPlatformTemplate sMovingPlatformMapTemplateB6F_1;

extern const DistWorldMovingPlatformTemplate sMovingPlatformMapTemplateB6F_2;

extern const DistWorldMovingPlatformTemplate *sMovingPlatformsMapTemplatesB6F[3];

extern const DistWorldMovingPlatformTemplate sMovingPlatformMapTemplateB7F_1;

extern const DistWorldMovingPlatformTemplate *sMovingPlatformsMapTemplatesB7F[2];

extern const DistWorldMovingPlatformMapTemplates sMovingPlatformsMapTemplates[MOVING_PLATFORM_MAP_COUNT];

extern const DistWorldElevatorPlatformPath sElevatorPlatformPaths[ELEVATOR_PLATFORM_PATH_COUNT];

extern const DistWorldEventCmdHandler *sEventCmdHandlers[EVENT_CMD_KIND_COUNT];

extern const CmdParamsStartScript sMapEventCmdParams1F_CynthiaElevatorText_1;

extern const CmdParamsSetDistortionWorldProgress sMapEventCmdParams1F_CynthiaElevatorText_2;

extern const DistWorldEventCmd sMapEvent1F_CynthiaElevatorText[3];

extern const DistWorldEvent sMapEvents1F[2];

extern const CmdParamsStartScript sMapEventCmdParamsB1F_Mesprit_1;

extern const CmdParamsSetDistortionWorldProgress sMapEventCmdParamsB1F_Mesprit_2;

extern const CmdParamsAddMapObjWithLocalID sMapEventCmdParamsB1F_Mesprit_3;

extern const DistWorldEventCmd sMapEventB1F_Mesprit[4];

extern const DistWorldEvent sMapEventsB1F[2];

extern const CmdParamsMovePlatform sMapEventCmdParamsB2F_P2N_1;

extern const CmdParamsSetMapObjectAnimation sMapEventCmdParamsB2F_P2N_2;

extern const CmdParamsMovePlatform sMapEventCmdParamsB2F_P2N_3;

extern const DistWorldEventCmd sMapEventB2F_P2N[4];

extern const CmdParamsMovePlatform sMapEventCmdParamsB2F_P3S_1;

extern const CmdParamsSetMapObjectAnimation sMapEventCmdParamsB2F_P3S_2;

extern const CmdParamsMovePlatform sMapEventCmdParamsB2F_P3S_3;

extern const DistWorldEventCmd sMapEventB2F_P3S[4];

extern const CmdParamsMovePlatform sMapEventCmdParamsB2F_P3N_1;

extern const CmdParamsSetMapObjectAnimation sMapEventCmdParamsB2F_P3N_2;

extern const CmdParamsMovePlatform sMapEventCmdParamsB2F_P3N_3;

extern const DistWorldEventCmd sMapEventB2F_P3N[4];

extern const CmdParamsMovePlatform sMapEventCmdParamsB2F_P4S_1;

extern const CmdParamsSetMapObjectAnimation sMapEventCmdParamsB2F_P4S_2;

extern const CmdParamsMovePlatform sMapEventCmdParamsB2F_P4S_3;

extern const DistWorldEventCmd sMapEventB2F_P4S[4];

extern const CmdParamsMovePlatform sMapEventCmdParamsB2F_P4E_1;

extern const CmdParamsSetMapObjectAnimation sMapEventCmdParamsB2F_P4E_2;

extern const CmdParamsMovePlatform sMapEventCmdParamsB2F_P4E_3;

extern const DistWorldEventCmd sMapEventB2F_P4E[4];

extern const CmdParamsMovePlatform sMapEventCmdParamsB2F_P5W_1;

extern const CmdParamsSetMapObjectAnimation sMapEventCmdParamsB2F_P5W_2;

extern const CmdParamsMovePlatform sMapEventCmdParamsB2F_P5W_3;

extern const DistWorldEventCmd sMapEventB2F_P5W[4];

extern const CmdParamsMovePlatform sMapEventCmdParamsB2F_P6S_1;

extern const CmdParamsSetMapObjectAnimation sMapEventCmdParamsB2F_P6S_2;

extern const CmdParamsMovePlatform sMapEventCmdParamsB2F_P6S_3;

extern const DistWorldEventCmd sMapEventB2F_P6S[4];

extern const CmdParamsMovePlatform sMapEventCmdParamsB2F_P9N_1;

extern const CmdParamsSetMapObjectAnimation sMapEventCmdParamsB2F_P9N_2;

extern const CmdParamsMovePlatform sMapEventCmdParamsB2F_P9N_3;

extern const DistWorldEventCmd sMapEventB2F_P9N[4];

extern const CmdParamsMovePlatform sMapEventCmdParamsB2F_P7E_1;

extern const CmdParamsSetMapObjectAnimation sMapEventCmdParamsB2F_P7E_2;

extern const CmdParamsMovePlatform sMapEventCmdParamsB2F_P7E_3;

extern const DistWorldEventCmd sMapEventB2F_P7E[4];

extern const CmdParamsMovePlatform sMapEventCmdParamsB2F_P8W_1;

extern const CmdParamsSetMapObjectAnimation sMapEventCmdParamsB2F_P8W_2;

extern const CmdParamsMovePlatform sMapEventCmdParamsB2F_P8W_3;

extern const DistWorldEventCmd sMapEventB2F_P8W[4];

extern const CmdParamsMovePlatform sMapEventCmdParamsB2F_P10E_1;

extern const CmdParamsSetMapObjectAnimation sMapEventCmdParamsB2F_P10E_2;

extern const CmdParamsMovePlatform sMapEventCmdParamsB2F_P10E_3;

extern const DistWorldEventCmd sMapEventB2F_P10E[4];

extern const CmdParamsMovePlatform sMapEventCmdParamsB2F_P11W_1;

extern const CmdParamsSetMapObjectAnimation sMapEventCmdParamsB2F_P11W_2;

extern const CmdParamsMovePlatform sMapEventCmdParamsB2F_P11W_3;

extern const DistWorldEventCmd sMapEventB2F_P11W[4];

extern const CmdParamsMovePlatform sMapEventCmdParamsB2F_P11E_1;

extern const CmdParamsSetMapObjectAnimation sMapEventCmdParamsB2F_P11E_2;

extern const CmdParamsMovePlatform sMapEventCmdParamsB2F_P11E_3;

extern const DistWorldEventCmd sMapEventB2F_P11E[4];

extern const CmdParamsMovePlatform sMapEventCmdParamsB2F_P12W_1;

extern const CmdParamsSetMapObjectAnimation sMapEventCmdParamsB2F_P12W_2;

extern const CmdParamsMovePlatform sMapEventCmdParamsB2F_P12W_3;

extern const DistWorldEventCmd sMapEventB2F_P12W[4];

extern const CmdParamsMovePlatform sMapEventCmdParamsB2F_P12S_1;

extern const CmdParamsSetMapObjectAnimation sMapEventCmdParamsB2F_P12S_2;

extern const CmdParamsMovePlatform sMapEventCmdParamsB2F_P12S_3;

extern const DistWorldEventCmd sMapEventB2F_P12S[4];

extern const CmdParamsMovePlatform sMapEventCmdParamsB2F_P13N_1;

extern const CmdParamsSetMapObjectAnimation sMapEventCmdParamsB2F_P13N_2;

extern const CmdParamsMovePlatform sMapEventCmdParamsB2F_P13N_3;

extern const DistWorldEventCmd sMapEventB2F_P13N[4];

extern const CmdParamsMovePlatform sMapEventCmdParamsB2F_P13W_1;

extern const CmdParamsSetMapObjectAnimation sMapEventCmdParamsB2F_P13W_2;

extern const CmdParamsMovePlatform sMapEventCmdParamsB2F_P13W_3;

extern const DistWorldEventCmd sMapEventB2F_P13W[4];

extern const CmdParamsMovePlatform sMapEventCmdParamsB2F_P16E_1;

extern const CmdParamsSetMapObjectAnimation sMapEventCmdParamsB2F_P16E_2;

extern const CmdParamsMovePlatform sMapEventCmdParamsB2F_P16E_3;

extern const DistWorldEventCmd sMapEventB2F_P16E[4];

extern const CmdParamsMovePlatform sMapEventCmdParamsB2F_P14W_1;

extern const CmdParamsSetMapObjectAnimation sMapEventCmdParamsB2F_P14W_2;

extern const CmdParamsMovePlatform sMapEventCmdParamsB2F_P14W_3;

extern const DistWorldEventCmd sMapEventB2F_P14W[4];

extern const CmdParamsMovePlatform sMapEventCmdParamsB2F_P15E_1;

extern const CmdParamsSetMapObjectAnimation sMapEventCmdParamsB2F_P15E_2;

extern const CmdParamsMovePlatform sMapEventCmdParamsB2F_P15E_3;

extern const DistWorldEventCmd sMapEventB2F_P15E[4];

extern const CmdParamsMovePlatform sMapEventCmdParamsB2F_P18N_1;

extern const CmdParamsSetMapObjectAnimation sMapEventCmdParamsB2F_P18N_2;

extern const CmdParamsMovePlatform sMapEventCmdParamsB2F_P18N_3;

extern const DistWorldEventCmd sMapEventB2F_P18N[4];

extern const CmdParamsMovePlatform sMapEventCmdParamsB2F_P7S_1;

extern const CmdParamsSetMapObjectAnimation sMapEventCmdParamsB2F_P7S_2;

extern const CmdParamsMovePlatform sMapEventCmdParamsB2F_P7S_3;

extern const DistWorldEventCmd sMapEventB2F_P7S[4];

extern const CmdParamsMovePlatform sMapEventCmdParamsB2F_P17E_1;

extern const CmdParamsSetMapObjectAnimation sMapEventCmdParamsB2F_P17E_2;

extern const CmdParamsMovePlatform sMapEventCmdParamsB2F_P17E_3;

extern const DistWorldEventCmd sMapEventB2F_P17E[4];

extern const CmdParamsMovePlatform sMapEventCmdParamsB2F_P2W_1;

extern const CmdParamsSetMapObjectAnimation sMapEventCmdParamsB2F_P2W_2;

extern const CmdParamsMovePlatform sMapEventCmdParamsB2F_P2W_3;

extern const DistWorldEventCmd sMapEventB2F_P2W[4];

// All the events in B2F are triggers for the moving platforms.
// As such, the following naming scheme has been adopted to name the event
// structs and related command parameter structs:
//
// - Event structs: `sMapEventB2F_P<Platform><Cardinal>`
// - Command parameter structs: `sMapEventCmdParamsB2F_P<Platform><Cardinal>_<Event command #>`
//
// Using the following variables:
//
// - `<Platform>`: the platform number on which the event trigger is located
// - `<Cardinal>`: the first letter of the cardinal direction where the event

extern const DistWorldEvent sMapEventsB2F[25];

extern const CmdParamsStartScript sMapEventCmdParamsB3F_Cyrus_1;

extern const CmdParamsSetDistortionWorldProgress sMapEventCmdParamsB3F_Cyrus_2;

extern const DistWorldEventCmd sMapEventB3F_Cyrus[3];

extern const DistWorldEvent sMapEventsB3F[3];

extern const CmdParamsCascadeDown sMapEventCmdParamsB4F_Waterfall;

extern const DistWorldEventCmd sMapEventB4F_Waterfall[2];

extern const DistWorldGiratinaShadowTemplate sMapEventCmdParamsB4F_Giratina1_1;

extern const CmdParamsSetGiratinaAnimationFlag sMapEventCmdParamsB4F_Giratina1_2;

extern const DistWorldEventCmd sMapEventB4F_Giratina1[3];

extern const DistWorldGiratinaShadowTemplate sMapEventCmdParamsB4F_Giratina2_1;

extern const CmdParamsSetGiratinaAnimationFlag sMapEventCmdParamsB4F_Giratina2_2;

extern const DistWorldEventCmd sMapEventB4F_Giratina2[3];

extern const DistWorldEvent sMapEventsB4F[4];

extern const CmdParamsCascadeUp sMapEventCmdParamsB5F_Waterfall;

extern const DistWorldEventCmd sMapEventB5F_Waterfall[2];

extern const DistWorldEventCmd sMapEventB5F_UxieTuto[2];

extern const DistWorldEventCmd sMapEventB5F_AzelfTuto[2];

extern const DistWorldEventCmd sMapEventB5F_MespritTuto[2];

extern const DistWorldEvent sMapEventsB5F[7];

extern const CmdParamsStartScript sMapEventCmdParamsB7F_CynthiaCyrus_1;

extern const CmdParamsSetDistortionWorldProgress sMapEventCmdParamsB7F_CynthiaCyrus_2;

extern const DistWorldEventCmd sMapEventB7F_CynthiaCyrus[3];

extern const DistWorldEvent sMapEventsB7F[4];

extern const CmdParamsPuzzleFlag sMapEventCmdParamsGiratinaRoom_ShowPlatforms_2;

extern const DistWorldEventCmd sMapEventGiratinaRoom_ShowPlatforms[3];

extern const CmdParamsPuzzleFlag sMapEventCmdParamsGiratinaRoom_HidePlatforms_2;

extern const DistWorldEventCmd sMapEventGiratinaRoom_HidePlatforms[3];

extern const CmdParamsStartScript sMapEventCmdParamsGiratinaRoom_FirstShadow_1;

extern const DistWorldGiratinaShadowTemplate sMapEventCmdParamsGiratinaRoom_FirstShadow_2;

extern const CmdParamsSetDistortionWorldProgress sMapEventCmdParamsGiratinaRoom_FirstShadow_3;

extern const DistWorldEventCmd sMapEventGiratinaRoom_FirstShadow[4];

extern const DistWorldGiratinaShadowTemplate sMapEventCmdParamsGiratinaRoom_SecondShadow_1;

extern const CmdParamsSetDistortionWorldProgress sMapEventCmdParamsGiratinaRoom_SecondShadow_2;

extern const DistWorldEventCmd sMapEventGiratinaRoom_SecondShadow[3];

extern const CmdParamsSetDistortionWorldProgress sMapEventCmdParamsGiratinaRoom_Arrival_1;

extern const CmdParamsStartScript sMapEventCmdParamsGiratinaRoom_Arrival_3;

extern const DistWorldEventCmd sMapEventGiratinaRoom_Arrival[4];

extern const DistWorldEvent sMapEventsGiratinaRoom[6];

extern const DistWorldMapEvents sMapEvents[9];

extern const DistWorldSimplePropTemplate sSimpleProps1F[2];

extern const DistWorldSimplePropTemplate sSimplePropsB5F[2];

extern const DistWorldSimplePropTemplate sSimplePropsGiratinaRoom[2];

extern const DistWorldSimplePropTemplate sSimplePropsTurnbackCaveRoom[2];

extern const DistWorldSimplePropMapTemplates sSimplePropsMapTemplates[5];

extern const DistWorldObjectEvent sMapObjectEvent1F_CynthiaPortal;

extern const DistWorldObjectEvent sMapObjectEvent1F_CynthiaElevator;

extern const DistWorldObjectEvent *sMapObjectEvents1F[3];

extern const DistWorldObjectEvent sMapObjectEventB1F_Mesprit;

extern const DistWorldObjectEvent *sMapObjectEventsB1F[2];

extern const DistWorldObjectEvent sMapObjectEventB2F_Cynthia1;

extern const DistWorldObjectEvent sMapObjectEventB2F_Cynthia2;

extern const DistWorldObjectEvent *sMapObjectEventsB2F[3];

extern const DistWorldObjectEvent sMapObjectEventB3F_Cyrus;

extern const DistWorldObjectEvent *sMapObjectEventsB3F[2];

extern const DistWorldObjectEvent sMapObjectEventB4F_Cyrus;

extern const DistWorldObjectEvent *sMapObjectEventsB4F[2];

extern const DistWorldObjectEvent sMapObjectEventB5F_MespritBoulder;

extern const DistWorldObjectEvent sMapObjectEventB5F_AzelfBoulder;

extern const DistWorldObjectEvent sMapObjectEventB5F_UxieBoulder;

extern const DistWorldObjectEvent sMapObjectEventB5F_Uxie;

extern const DistWorldObjectEvent sMapObjectEventB5F_Azelf;

extern const DistWorldObjectEvent sMapObjectEventB5F_Mesprit;

extern const DistWorldObjectEvent *sMapObjectEventsB5F[7];

extern const DistWorldObjectEvent sMapObjectEventB6F_MespritBoulderOutside;

extern const DistWorldObjectEvent sMapObjectEventB6F_AzelfBoulderOutside;

extern const DistWorldObjectEvent sMapObjectEventB6F_UxieBoulderOutside;

extern const DistWorldObjectEvent sMapObjectEventB6F_Mesprit;

extern const DistWorldObjectEvent sMapObjectEventB6F_Uxie;

extern const DistWorldObjectEvent sMapObjectEventB6F_Azelf;

extern const DistWorldObjectEvent sMapObjectEventB6F_Cynthia;

extern const DistWorldObjectEvent sMapObjectEventB6F_CynthiaElevator;

extern const DistWorldObjectEvent sMapObjectEventB6F_MespritBoulderPitText1;

extern const DistWorldObjectEvent sMapObjectEventB6F_MespritBoulderPitText2;

extern const DistWorldObjectEvent sMapObjectEventB6F_MespritBoulderPitText3;

extern const DistWorldObjectEvent sMapObjectEventB6F_UxieBoulderPitText1;

extern const DistWorldObjectEvent sMapObjectEventB6F_UxieBoulderPitText2;

extern const DistWorldObjectEvent sMapObjectEventB6F_UxieBoulderPitText3;

extern const DistWorldObjectEvent sMapObjectEventB6F_AzelfBoulderPitText1;

extern const DistWorldObjectEvent sMapObjectEventB6F_AzelfBoulderPitText2;

extern const DistWorldObjectEvent sMapObjectEventB6F_AzelfBoulderPitText3;

extern const DistWorldObjectEvent sMapObjectEventB6F_MespritBoulderInPit;

extern const DistWorldObjectEvent sMapObjectEventB6F_AzelfBoulderInPit;

extern const DistWorldObjectEvent sMapObjectEventB6F_UxieBoulderInPit;

extern const DistWorldObjectEvent *sMapObjectEventsB6F[21];

extern const DistWorldObjectEvent sMapObjectEventB7F_CynthiaInitial;

extern const DistWorldObjectEvent sMapObjectEventB7F_CynthiaTalking;

extern const DistWorldObjectEvent sMapObjectEventB7F_CynthiaPostBattle;

extern const DistWorldObjectEvent sMapObjectEventB7F_CyrusInitial;

extern const DistWorldObjectEvent sMapObjectEventB7F_CyrusTalking;

extern const DistWorldObjectEvent *sMapObjectEventsB7F[6];

extern const DistWorldObjectEvent sMapObjectEventGiratinaRoom_Giratina;

extern const DistWorldObjectEvent sMapObjectEventGiratinaRoom_Cynthia;

extern const DistWorldObjectEvent sMapObjectEventGiratinaRoom_Cyrus;

extern const DistWorldObjectEvent sMapObjectEventGiratinaRoom_Portal;

extern const DistWorldObjectEvent sMapObjectEventGiratinaRoom_CynthiaText;

extern const DistWorldObjectEvent *sMapObjectEventsGiratinaRoom[6];

extern const DistWorldObjectEvent sMapObjectEventTurnbackCaveRoom_Portal;

extern const DistWorldObjectEvent sMapObjectEventTurnbackCaveRoom_GriseousOrbItem;

extern const DistWorldObjectEvent *sMapObjectEventsTurnbackCaveRoom[3];

extern const DistWorldMapObjectEvents sMapObjectEvents[11];
