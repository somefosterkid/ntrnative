#include "battle_anim/script_funcs_0.h"

#include <nitro.h>

#include "constants/battle.h"
#include "constants/battle/battle_anim.h"
#include "constants/graphics.h"

#include "battle_anim/battle_anim_helpers.h"
#include "battle_anim/battle_anim_system.h"
#include "battle_anim/battle_anim_util.h"

#include "battle_script_battlers.h"
#include "bg_window.h"
#include "heap.h"
#include "math_util.h"
#include "palette.h"
#include "pltt_transfer.h"
#include "pokemon_sprite.h"
#include "sprite.h"
#include "sprite_system.h"
#include "sys_task_manager.h"

// -------------------------------------------------------------------
// String Shot Sprite
// -------------------------------------------------------------------
typedef struct StringShotSpriteContext {
    u8 state;
    u8 spriteCounters[3];
    u8 delay;
    u8 spriteAlpha;
    u8 bgAlpha;
    BattleAnimSystem *battleAnimSystem;
    SpriteSystem *spriteSys;
    SpriteManager *spriteMan;
    ManagedSprite *sprites[3];
    XYTransformContext scale;
} StringShotSpriteContext;

enum StringShotSpriteState {
    STRING_SHOT_SPRITE_STATE_BLINK = 0,
    STRING_SHOT_SPRITE_STATE_SCALE,
    STRING_SHOT_SPRITE_STATE_WAIT_FOR_SCALE,
    STRING_SHOT_SPRITE_STATE_FADE_OUT,
};

#define STRING_SHOT_SPRITE_INIT_SPRITE_ALPHA 15
#define STRING_SHOT_SPRITE_INIT_BG_ALPHA     0
#define STRING_SHOT_SPRITE_END_SPRITE_ALPHA  0
#define STRING_SHOT_SPRITE_END_BG_ALPHA      15
#define STRING_SHOT_SPRITE_BASE_Y            32
#define STRING_SHOT_SPRITE_OFFSET            4
#define STRING_SHOT_SPRITE_TIMING_DELAY      0
#define STRING_SHOT_SPRITE_TIMING_INTERVAL   1
#define STRING_SHOT_SPRITE_TIMING_COUNT      2
#define STRING_SHOT_SPRITE_BLINK_FRAMES      45
#define STRING_SHOT_SPRITE_WAIT_FRAMES       45
#define STRING_SHOT_SPRITE_SCALE_SX          100
#define STRING_SHOT_SPRITE_SCALE_EX          60
#define STRING_SHOT_SPRITE_SCALE_FRAMES      10

#define STRING_SHOT_SPRITE_VAR_SPRITE_COUNT 0

// -------------------------------------------------------------------
// Strength
// -------------------------------------------------------------------
typedef struct StrengthContext {
    u8 state;
    s16 baseY;
    int spriteHeight;
    u8 blinkCounter;
    BattleAnimSystem *battleAnimSys;
    PokemonSprite *sprite;
    XYTransformContext scale;
    XYTransformContext shake;
} StrengthContext;

enum StrengthState {
    STRENGTH_STATE_SHRINK = 0,
    STRENGTH_STATE_FADE_TO_RED,
    STRENGTH_STATE_FADE_TO_NORMAL,
    STRENGTH_STATE_WAIT_FOR_FADE,
    STRENGTH_STATE_GROW,
    STRENGTH_STATE_CLEANUP,
};

#define STRENGTH_SHAKE_X        2
#define STRENGTH_SHAKE_Y        0
#define STRENGTH_SHAKE_INTERVAL 0
#define STRENGTH_SHAKE_AMOUNT   10
#define STRENGTH_BLINK_COLOR    COLOR_RED
#define STRENGTH_BLINK_ALPHA    10
#define STRENGTH_BLINK_COUNT    3

#define STRENGTH_VAR_SHRINK_SCALE  0
#define STRENGTH_VAR_GROW_SCALE    1
#define STRENGTH_VAR_SHRINK_FRAMES 2
#define STRENGTH_VAR_GROW_FRAMES   3

// -------------------------------------------------------------------

// -------------------------------------------------------------------
typedef struct BulkUpContext {
    u8 state;
    s16 baseY;
    int spriteHeight;
    BattleAnimSystem *battleAnimSys;
    PokemonSprite *sprite;
    XYTransformContext scale;
    XYTransformContext unused;
} BulkUpContext;

enum BulkUpState {
    BULK_UP_STATE_SQUISH_Y = 0,
    BULK_UP_STATE_SQUISH_X,
    BULK_UP_STATE_RETURN_TO_NORMAL,
    BULK_UP_STATE_GROW,
    BULK_UP_STATE_SHRINK,
};

#define BULK_UP_STRETCH_X               150
#define BULK_UP_SQUISH_X                50
#define BULK_UP_STRETCH_Y               150
#define BULK_UP_SQUISH_Y                50
#define BULK_UP_SQUISH_STRETCH_FRAMES   10
#define BULK_UP_RETURN_TO_NORMAL_FRAMES 5
#define BULK_UP_GROW_FRAMES             5
#define BULK_UP_SHRINK_FRAMES           5

// -------------------------------------------------------------------

// -------------------------------------------------------------------
#define DOUBLE_TEAM_SPRITE_COUNT 4

typedef struct DoubleTeamContext {
    u8 iteration;
    u8 state;
    u16 unused1;
    u8 blendA;
    u8 blendB;
    u16 unused2;
    s16 attackerX;
    s16 attackerY;
    BattleAnimSystem *battleAnimSys;
    PokemonSprite *attackerSprite;
    SpriteManager *pokemonSpriteManager;
    ManagedSprite *monSprites[DOUBLE_TEAM_SPRITE_COUNT];
    XYTransformContext pos[DOUBLE_TEAM_SPRITE_COUNT];
} DoubleTeamContext;

enum DoubleTeamState {
    DOUBLE_TEAM_STATE_INIT = 0,
    DOUBLE_TEAM_STATE_UPDATE_SPRITES,
    DOUBLE_TEAM_STATE_FADE_OUT_SPRITES,
};

// If X is the attacker sprite, double team performs the following transformations simultaneously:
// (Longer arrow means takes more frames)
// L1 <-  X  -> R1
// L2 <-- X --> R2
#define DOUBLE_TEAM_SPRITE_R1 0
#define DOUBLE_TEAM_SPRITE_L1 1
#define DOUBLE_TEAM_SPRITE_R2 2
#define DOUBLE_TEAM_SPRITE_L2 3

#define DOUBLE_TEAM_BLEND_A            8
#define DOUBLE_TEAM_BLEND_B            6
#define DOUBLE_TEAM_MON_1_PRIORITY     10
#define DOUBLE_TEAM_MON_2_PRIORITY     20
#define DOUBLE_TEAM_MON_1_TINT_R       128
#define DOUBLE_TEAM_MON_1_TINT_G       128
#define DOUBLE_TEAM_MON_1_TINT_B       128
#define DOUBLE_TEAM_MON_2_TINT_R       196
#define DOUBLE_TEAM_MON_2_TINT_G       196
#define DOUBLE_TEAM_MON_2_TINT_B       196
#define DOUBLE_TEAM_BASEPOS            0
#define DOUBLE_TEAM_RANGE_X            32
#define DOUBLE_TEAM_ITERATION_FRAMES_1 7
#define DOUBLE_TEAM_ITERATION_FRAMES_2 10

// One iteration is either a single outwards or inwards movement of all sprites
#define DOUBLE_TEAM_MAX_MOVE_ITERATIONS 8

// -------------------------------------------------------------------
// Growth
// -------------------------------------------------------------------
typedef struct GrowthContext {
    u8 state;
    u8 iterations;
    u8 scaleState;
    BattleAnimSystem *battleAnimSys;
    PokemonSprite *sprite;
    XYTransformContext scale;
} GrowthContext;

enum GrowthState {
    GROWTH_STATE_SCALE_FADE = 0,
    GROWTH_STATE_WAIT,
};

#define GROWTH_SCALE        115
#define GROWTH_SCALE_FRAMES 6
#define GROWTH_SCALE_CYCLES 2
#define GROWTH_BLINK_COLOR  COLOR_WHITE
#define GROWTH_BLINK_ALPHA  6

// -------------------------------------------------------------------
// Meditate
// -------------------------------------------------------------------
typedef struct MeditateContext {
    u8 state;
    u8 iterations;
    s16 attackerY;
    s16 attackerHeight;
    BattleAnimSystem *battleAnimSys;
    PokemonSprite *attackerSprite;
    XYTransformContext scale;
} MeditateContext;

enum MeditateState {
    MEDITATE_STATE_SCALE,
    MEDITATE_STATE_WAIT_FOR_SCALE,
};

#define MEDITATE_STRETCH_SCALE_X 150
#define MEDITATE_STRETCH_SCALE_Y 50
#define MEDITATE_SQUISH_SCALE_X  50
#define MEDITATE_SQUISH_SCALE_Y  150
#define MEDITATE_STRETCH_FRAMES  8
#define MEDITATE_SQUISH_FRAMES   8
#define MEDITATE_REVERT_FRAMES   8

// -------------------------------------------------------------------
// Teleport
// -------------------------------------------------------------------
typedef struct TeleportContext {
    u8 state;
    u8 scaleType;
    s16 attackerY;
    s16 baseY;
    s16 attackerHeight;
    BattleAnimSystem *battleAnimSys;
    PokemonSprite *attackerSprite;
    XYTransformContext scale;
} TeleportContext;

enum TeleportState {
    TELEPORT_STATE_SETUP_SQUISH = 0,
    TELEPORT_STATE_SQUISH,
    TELEPORT_STATE_SETUP_MOVE,
    TELEPORT_STATE_MOVE,
    TELEPORT_STATE_SETUP_SHRINK,
    TELEPORT_STATE_SHRINK,
};

#define TELEPORT_SQUISH_SCALE_X    10
#define TELEPORT_SQUISH_SCALE_Y    180
#define TELEPORT_SHRINK_SCALE_X    10
#define TELEPORT_SHRINK_SCALE_Y    0
#define TELEPORT_SQUISH_FRAMES     10
#define TELEPORT_SHRINK_FRAMES     5
#define TELEPORT_REVERT_POS_X      0
#define TELEPORT_REVERT_POS_Y      0
#define TELEPORT_REVERT_POS_FRAMES 5

// -------------------------------------------------------------------

// -------------------------------------------------------------------
typedef struct FlashContext {
    u8 state;
    u8 delay;
    PaletteData *paletteData;
    BattleAnimSystem *battleAnimSys;
    PaletteFadeContext *unused;
    PokemonSprite *attackerSprite;
} FlashContext;

enum FlashState {
    FLASH_STATE_SETUP_FADE_OUT = 0,
    FLASH_STATE_FADE_OUT,
    FLASH_STATE_HOLD,
    FLASH_STATE_SETUP_FADE_IN,
    FLASH_STATE_FADE_IN,
};

#define FLASH_PALETTE_FADE_BUFFERS PLTTBUF_MAIN_BG_F
#define FLASH_FADE_START_ALPHA     0
#define FLASH_FADE_END_ALPHA       16
#define FLASH_PALETTE_FADE_DELAY   (-2)
#define FLASH_POKEMON_FADE_DELAY   0
#define FLASH_PALETTE_FADE_COLOR   COLOR_WHITE
#define FLASH_POKEMON_FADE_COLOR   COLOR_BLACK
#define FLASH_HOLD_FRAMES          5

// -------------------------------------------------------------------
// Splash
// -------------------------------------------------------------------
typedef struct SplashContext {
    u8 state;
    u8 iteration;
    u8 cycles;
    s16 attackerY;
    s16 attackerHeight;
    BattleAnimSystem *battleAnimSys;
    PokemonSprite *attackerSprite;
    XYTransformContext scale;
    XYTransformContext pos;
} SplashContext;

enum SplashState {
    SPLASH_STATE_SETUP_ANIMS = 0,
    SPLASH_STATE_WAIT_FOR_ANIMS,
};

#define SPLASH_CYCLES        3
#define SPLASH_BASE_SCALE    BASE_SCALE_XY
#define SPLASH_STRETCH_SCALE 120
#define SPLASH_SQUISH_SCALE  80
#define SPLASH_ANIM_FRAMES   5
#define SPLASH_BASE_POS_Y    0
#define SPLASH_OFFSET_POS_Y  16

// -------------------------------------------------------------------
// Harden
// -------------------------------------------------------------------
typedef struct HardenContext {
    u8 state;
    u8 timer;
    BattleAnimSystem *battleAnimSys;
    SpriteManager *pokemonSpriteManager;
    ManagedSprite *attackerSprite1;
    ManagedSprite *attackerSprite2;
} HardenContext;

enum HardenState {
    HARDEN_STATE_WAIT = 0,
    HARDEN_STATE_ENABLE_SPRITES,
    HARDEN_STATE_WAIT_DRAW,
};

#define HARDEN_TINT_R      256
#define HARDEN_TINT_G      256
#define HARDEN_TINT_B      256
#define HARDEN_START_DELAY 10

// -------------------------------------------------------------------
// Minimize
// -------------------------------------------------------------------
#define MINIMIZE_SPRITE_COUNT 3

typedef struct MinimizeSprite {
    u8 state;
    u8 frameCounter;
    ManagedSprite *sprite;
    XYTransformContext scale;
} MinimizeSprite;

typedef struct MinimizeContext {
    u8 state;
    u8 cycles;
    s16 attackerY;
    int attackerSpriteHeight;
    s8 spriteDir;
    PokemonSprite *attackerSprite;
    BattleAnimSystem *battleAnimSys;
    SpriteManager *pokemonSpriteManager;
    MinimizeSprite sprites[MINIMIZE_SPRITE_COUNT];
} MinimizeContext;

enum MiminizeSpriteState {
    MINIMIZE_SPRITE_STATE_INIT = 0,
    MINIMIZE_SPRITE_STATE_SHRINK,
};

enum MinimizeState {
    MINIMIZE_STATE_INIT = 0,
    MINIMIZE_STATE_SHRINK,
    MINIMIZE_STATE_SETUP_GROW,
    MINIMIZE_STATE_GROW,
};

#define MINIMIZE_SPRITE_ALPHA   12
#define MINIMIZE_BG_ALPHA       6
#define MINIMIZE_SHRINK_SCALE_X 5
#define MINIMIZE_SHRINK_SCALE_Y 5
#define MINIMIZE_SHRINK_FRAMES  5
#define MINIMIZE_SHRINK_CYCLES  3

// -------------------------------------------------------------------
// Earthquake
// -------------------------------------------------------------------
typedef struct EarthquakeContext {
    u8 state;
    u8 shakeCount;
    u8 flashFlag;
    u8 flashDuration;
    int spriteCount;
    BgConfig *bgConfig;
    BattleAnimSystem *battleAnimSys;
    SpriteManager *pokemonSpriteManager;
    BattleAnimSpriteInfo sprites[MAX_BATTLERS];
    BattleAnimSpriteInfo unused[MAX_BATTLERS];
    XYTransformContext shake;
} EarthquakeContext;

enum EarthquakeState {
    EARTHQUAKE_STATE_INIT = 0,
    EARTHQUAKE_STATE_FADE_BG,
    EARTHQUAKE_STATE_FLASH,
    EARTHQUAKE_STATE_SHAKE,
};

#define EARTHQUAKE_BG_FADE_DELAY         1
#define EARTHQUAKE_BG_FADE_ALPHA         10
#define EARTHQUAKE_BG_FADE_COLOR         COLOR_BLACK
#define EARTHQUAKE_BG_FLASH_FRAMES       3
#define EARTHQUAKE_BG_FLASH_PALETTES     0xFF
#define EARTHQUAKE_BG_FLASH_ALPHA        10
#define EARTHQUAKE_BG_FLASH_OFF_ALPHA    0
#define EARTHQUAKE_BG_FLASH_OFF_COLOR    COLOR_BLACK
#define EARTHQUAKE_BG_FLASH_0_COLOR      COLOR_BLACK
#define EARTHQUAKE_BG_FLASH_1_COLOR      COLOR_WHITE
#define EARTHQUAKE_SPRITE_SHAKE_EXTENT_Y 0
#define EARTHQUAKE_SPRITE_SHAKE_INTERVAL 0
#define EARTHQUAKE_SPRITE_SHAKE_AMOUNT   5

// -------------------------------------------------------------------
// Nightmare
// -------------------------------------------------------------------
typedef struct NightmareContext {
    u8 state;
    u8 unused;
    u8 unused1;
    u8 unused2;
    Point2D monPos;
    BgConfig *bgConfig;
    BattleAnimSystem *system;
    SpriteManager *pokemonSpriteManager;
    PokemonSprite *monSprite;
    ManagedSprite *xluSprite;
    XYTransformContext shake; // Never initialized so it doesn't do anything
    XYTransformContext pos;
    AlphaFadeContext alpha;
} NightmareContext;

#define NIGHTMARE_SPRITE_START_ALPHA   31
#define NIGHTMARE_SPRITE_END_ALPHA     0
#define NIGHTMARE_BG_START_ALPHA       0
#define NIGHTMARE_BG_END_ALPHA         31
#define NIGHTMARE_SPRITE_OFFSET_X      (-20)
#define NIGHTMARE_SPRITE_OFFSET_Y      (20)
#define NIGHTMARE_SPRITE_OFFSET_FRAMES 20
#define NIGHTMARE_SPRITE_ALPHA_FRAMES  (NIGHTMARE_SPRITE_OFFSET_FRAMES - 5)
#define NIGHTMARE_VAR_MOVE_ATTACKER    0

// -------------------------------------------------------------------
// Flail (animation), used by Struggle, Flail, Frustration, etc.
// -------------------------------------------------------------------
typedef struct FlailContext {
    BattleAnimScriptFuncCommon common;
    SpriteShakeInfo shakeInfo;
    PokemonSprite *battlerSprites[2];
    s64 unused;
    XYTransformContext shake;
    ValueLerpContext angle;
} FlailContext;

enum FlailState {
    FLAIL_MODE_ATTACKER_STATE_SETUP_ROTATION = 0,
    FLAIL_MODE_ATTACKER_STATE_ROTATE,

    FLAIL_MODE_DEFENDER_STATE_SETUP_SHAKE = 0,
    FLAIL_MODE_DEFENDER_STATE_SHAKE,
};

#define FLAIL_WIGGLES            5
#define FLAIL_WIGGLE_PIVOT_Y     100
#define FLAIL_VAR_MODE           0
#define FLAIL_VAR_SHAKE_EXTENT_X 1
#define FLAIL_VAR_SHAKE_EXTENT_Y 2
#define FLAIL_VAR_SHAKE_INTERVAL 3
#define FLAIL_VAR_SHAKE_AMOUNT   4

// -------------------------------------------------------------------
// Magnitude
// -------------------------------------------------------------------
typedef struct MagnitudeContext {
    BattleAnimScriptFuncCommon common;
    SpriteShakeInfo unused;
    Point2D battlerPositions[MAX_BATTLERS];
    PokemonSprite *battlerSprites[MAX_BATTLERS];
    int power;
    XYTransformContext shake;
} MagnitudeContext;

enum MagnitudeState {
    MAGNITUDE_STATE_INIT = 0,
    MAGNITUDE_STATE_SHAKE,
};

#define MAGNITUDE_POWER150_SHAKE_EXTENT 6
#define MAGNITUDE_POWER110_SHAKE_EXTENT 5
#define MAGNITUDE_POWER90_SHAKE_EXTENT  4
#define MAGNITUDE_POWER70_SHAKE_EXTENT  3
#define MAGNITUDE_POWER50_SHAKE_EXTENT  2
#define MAGNITUDE_POWER30_SHAKE_EXTENT  1
#define MAGNITUDE_DEFAULT_SHAKE_EXTENT  0
#define MAGNITUDE_SHAKE_BASE_EXTENT     2
#define MAGNITUDE_SHAKE_INTERVAL        0
#define MAGNITUDE_SHAKE_AMOUNT          10

// -------------------------------------------------------------------

// -------------------------------------------------------------------
typedef struct OdorSleuthContext {
    BattleAnimScriptFuncCommon common;
    SpriteShakeInfo unused;
    Point2D spritePositions[NUM_BATTLE_SIDES];
    PokemonSprite *battlerSprites[NUM_BATTLE_SIDES];
    ManagedSprite *monSprites[NUM_BATTLE_SIDES];
    XYTransformContext shake[NUM_BATTLE_SIDES];
} OdorSleuthContext;

enum OdorSleuthState {
    ODOR_SLEUTH_STATE_INIT = 0,
    ODOR_SLEUTH_STATE_SHAKE,
};

#define ODOR_SLEUTH_ATTACKER_SHAKE_EXTENT_X 20
#define ODOR_SLEUTH_ATTACKER_SHAKE_EXTENT_Y 0
#define ODOR_SLEUTH_ATTACKER_SHAKE_INTERVAL 0
#define ODOR_SLEUTH_ATTACKER_SHAKE_AMOUNT   10
#define ODOR_SLEUTH_DEFENDER_SHAKE_EXTENT_X 2 // Note: These "defender" values aren't actually used/applied.
#define ODOR_SLEUTH_DEFENDER_SHAKE_EXTENT_Y 0
#define ODOR_SLEUTH_DEFENDER_SHAKE_INTERVAL 0
#define ODOR_SLEUTH_DEFENDER_SHAKE_AMOUNT   10

// -------------------------------------------------------------------
// Icicle Spear Sprite
// -------------------------------------------------------------------
typedef struct IcicleSpearSpriteContext {
    int unused1;
    int movementFrames;
    int arcRadius;
    Point2D targetOffset;
    BattleAnimScriptFuncCommon common;
    SpriteShakeInfo unused2;
    ManagedSprite *sprite;
    BattleAnimSpriteInfo spriteInfo[4];
    XYTransformContext pos[2];
    ValueLerpContext angle;
} IcicleSpearSpriteContext;

#define ICICLE_SPEAR_SPRITE_VAR_TARGET_OFFSET_X 0
#define ICICLE_SPEAR_SPRITE_VAR_TARGET_OFFSET_Y 1
#define ICICLE_SPEAR_SPRITE_VAR_MOVEMENT_FRAMES 2
#define ICICLE_SPEAR_SPRITE_VAR_ARC_RADIUS      3
#define ICICLE_SPEAR_SPRITE_START_ANGLE         DEG_TO_IDX(20)
#define ICICLE_SPEAR_SPRITE_END_ANGLE           DEG_TO_IDX(130)
#define ICICLE_SPEAR_SPRITE_RSTART_ANGLE        DEG_TO_IDX(90) // Start angle when reversed (enemy to player)
#define ICICLE_SPEAR_SPRITE_REND_ANGLE          DEG_TO_IDX(130) // End angle when reversed (enemy to player)
#define ICICLE_SPEAR_SPRITE_ROTATION_FRAMES     10

// -------------------------------------------------------------------
// Surf
// -------------------------------------------------------------------
typedef struct SurfContext {
    int state;
    int holdTimer;
    int unused0;
    u8 alphaStart;
    u8 alphaBg;
    u8 alphaEnd;
    u8 alphaReset;
    u8 alphaTargetStart;
    u8 alphaTargetBg;
    s16 dir;
    Point2D spritePos;
    BattleAnimScriptFuncCommon common;
    SpriteShakeInfo unused1;
    ManagedSprite *currentSprite;
    ManagedSprite *sprites[2];
    BattleAnimSpriteInfo unused2[4];
    XYTransformContext scale;
    ValueLerpContext unused3;
} SurfContext;

enum SurfState {
    SURF_STATE_COMPRESS = 0,
    SURF_STATE_STRETCH,
    SURF_STATE_HOLD,
    SURF_STATE_RESTORE,
};

#define SURF_CONTEST_X             (255 - 76)
#define SURF_CONTEST_Y             120
#define SURF_PLAYER_SIDE_X         76
#define SURF_PLAYER_SIDE_Y         120
#define SURF_ENEMY_SIDE_X          144
#define SURF_ENEMY_SIDE_Y          64
#define SURF_SCALE_INITIAL         100
#define SURF_SCALE_COMPRESSED      60
#define SURF_SCALE_STRETCHED       150
#define SURF_SCALE_FRAMES_INITIAL  5
#define SURF_SCALE_FRAMES_STRETCH  150
#define SURF_SCALE_FRAMES_COMPRESS 10
#define SURF_SCALE_FRAMES_GROW     12
#define SURF_HOLD_FRAMES           4
#define SURF_ALPHA_TRANSPARENT     0
#define SURF_ALPHA_OPAQUE          31
#define SURF_ALPHA_TARGET          4
#define SURF_SPRITE_HEIGHT         16

// -------------------------------------------------------------------
// Trick Sprite
// -------------------------------------------------------------------
#define TRICK_SPRITE_MAX_CUP_COUNT 2

typedef struct TrickCupSprite {
    ManagedSprite *sprite;
    XYTransformContext arc[2];
} TrickCupSprite;

typedef struct TrickSpriteContext {
    u8 state;
    u8 delay;
    int cupAlpha;
    int bgAlpha;
    u8 iteration;
    BattleAnimSystem *battleAnimSys;
    SpriteSystem *spriteSys;
    SpriteManager *spriteMan;
    PokemonSprite *attackerSprite;
    s16 attackerY;
    int attackerOffset;
    u16 unused;
    fx32 radius;
    TrickCupSprite cupSprites[TRICK_SPRITE_MAX_CUP_COUNT];
    s16 mx;
    s16 my;
    XYTransformContext attackerScale;
} TrickSpriteContext;

enum TrickSpriteState {
    TRICK_SPRITE_STATE_INIT_SCALE = 0,
    TRICK_SPRITE_STATE_SCALE,
    TRICK_SPRITE_STATE_DELAY_1,
    TRICK_SPRITE_STATE_CUP_RISE_1,
    TRICK_SPRITE_STATE_SET_RISE_2,
    TRICK_SPRITE_STATE_CALC_ARC_PARAMS,
    TRICK_SPRITE_STATE_INIT_ARC,
    TRICK_SPRITE_STATE_ARC,
    TRICK_SPRITE_STATE_FADE_OUT,
};

#define TRICK_SPRITE_VAR_CUP_COUNT      0
#define TRICK_SPRITE_CUP_1_X            100
#define TRICK_SPRITE_CUP_1_Y            54
#define TRICK_SPRITE_CUP_2_X            180
#define TRICK_SPRITE_CUP_2_Y            39
#define TRICK_SPRITE_SCALE_ITERATIONS   3
#define TRICK_SPRITE_CUP_END_OFFSET_Y   50
#define TRICK_SPRITE_CUP_OFFSET_Y_STEP  2
#define TRICK_SPRITE_DELAY_1            1
#define TRICK_SPRITE_DELAY_2            0
#define TRICK_SPRITE_CUP_1_OFFSET_DELAY 10
#define TRICK_SPRITE_CUP_2_OFFSET_DELAY 12
#define TRICK_SPRITE_CUP_TARGET_ALPHA   16
#define TRICK_SPRITE_BG_TARGET_ALPHA    0
#define TRICK_SPRITE_CUP_END_ALPHA      0
#define TRICK_SPRITE_BG_END_ALPHA       16
#define TRICK_SPRITE_CUP_FADEOUT_STEP   2
#define TRICK_SPRITE_CUP_SWITCH_COUNT   5
#define TRICK_SPRITE_CUP_SWITCH_FRAMES  10

extern const u8 sStringShotSpriteTimings[3][STRING_SHOT_SPRITE_TIMING_COUNT];

void BattleAnimTask_StringShotSprite(SysTask *task, void *param);

void BattleAnimSpriteFunc_StringShot(BattleAnimSystem *system, SpriteSystem *spriteSys, SpriteManager *spriteMan, ManagedSprite *sprite);

void BattleAnimTask_Strength(SysTask *task, void *param);

void BattleAnimScriptFunc_Strength(BattleAnimSystem *system);

void BattleAnimTask_BulkUp(SysTask *task, void *param);

void BattleAnimScriptFunc_BulkUp(BattleAnimSystem *system);

enum DoubleTeamTableIndex {
    DOUBLE_TEAM_TABLE_BASEPOS = 0,
    DOUBLE_TEAM_TABLE_RANGE_X,
    DOUBLE_TEAM_TABLE_ITERATION_FRAMES,
    DOUBLE_TEAM_TABLE_COUNT
};

extern const s16 sDoubleTeamPositions[4][DOUBLE_TEAM_TABLE_COUNT];

void BattleAnimTask_DoubleTeam(SysTask *task, void *param);

void BattleAnimScriptFunc_DoubleTeam(BattleAnimSystem *system);

enum {
    GROWTH_TABLE_SCALE_START = 0,
    GROWTH_TABLE_SCALE_END,
    GROWTH_TABLE_FRAMES,
    GROWTH_TABLE_COUNT
};

extern const u8 sGrowthScaleTable[2][GROWTH_TABLE_COUNT];

void BattleAnimTask_Growth(SysTask *task, void *param);

void BattleAnimScriptFunc_Growth(BattleAnimSystem *system);

enum {
    MEDITATE_TABLE_SCALE_SX = 0,
    MEDITATE_TABLE_SCALE_EX,
    MEDITATE_TABLE_SCALE_SY,
    MEDITATE_TABLE_SCALE_EY,
    MEDITATE_TABLE_SCALE_FRAMES,
    MEDITATE_TABLE_COUNT
};

extern const u8 sMeditateScaleTable[3][MEDITATE_TABLE_COUNT];

void BattleAnimTask_Meditate(SysTask *task, void *param);

void BattleAnimScriptFunc_Meditate(BattleAnimSystem *system);

enum {
    TELEPORT_TABLE_SCALE_SX = 0,
    TELEPORT_TABLE_SCALE_EX,
    TELEPORT_TABLE_SCALE_SY,
    TELEPORT_TABLE_SCALE_EY,
    TELEPORT_TABLE_SCALE_FRAMES,
    TELEPORT_TABLE_COUNT
};

extern const u8 sTeleportScaleTable[2][TELEPORT_TABLE_COUNT];

void BattleAnimTask_Teleport(SysTask *task, void *param);

void BattleAnimScriptFunc_Teleport(BattleAnimSystem *system);

void BattleAnimTask_Flash(SysTask *task, void *param);

void BattleAnimScriptFunc_Flash(BattleAnimSystem *system);

enum {
    SPLASH_TABLE_SCALE_SX = 0,
    SPLASH_TABLE_SCALE_EX,
    SPLASH_TABLE_SCALE_SY,
    SPLASH_TABLE_SCALE_EY,
    SPLASH_TABLE_SCALE_FRAMES,
    SPLASH_TABLE_SCALE_COUNT,

    SPLASH_TABLE_POS_SY = 0,
    SPLASH_TABLE_POS_EY,
    SPLASH_TABLE_POS_FRAMES,
    SPLASH_TABLE_POS_COUNT
};

extern const u8 sSplashScaleTable[3][SPLASH_TABLE_SCALE_COUNT];

extern const u8 sSplashPosTable[3][SPLASH_TABLE_POS_COUNT];

void BattleAnimTask_Splash(SysTask *task, void *param);

void BattleAnimScriptFunc_Splash(BattleAnimSystem *system)
{
    SplashContext *ctx = BattleAnimUtil_Alloc(system, sizeof(SplashContext));

    ctx->state = SPLASH_STATE_SETUP_ANIMS;
    ctx->iteration = 0;
    ctx->battleAnimSys = system;
    ctx->attackerSprite = BattleAnimSystem_GetBattlerSprite(ctx->battleAnimSys, BattleAnimSystem_GetAttacker(ctx->battleAnimSys));
    ctx->attackerY = PokemonSprite_GetAttribute(ctx->attackerSprite, MON_SPRITE_Y_CENTER);
    ctx->attackerHeight = BattleAnimSystem_GetBattlerSpriteOffset(ctx->battleAnimSys, BattleAnimSystem_GetAttacker(ctx->battleAnimSys));

    BattleAnimSystem_StartAnimTask(ctx->battleAnimSys, BattleAnimTask_Splash, ctx);
}

void BattleAnimTask_Harden(SysTask *task, void *param)
{
    HardenContext *ctx = param;

    switch (ctx->state) {
    case HARDEN_STATE_WAIT:
        if (++ctx->timer >= HARDEN_START_DELAY) {
            ctx->timer = 0;
            ctx->state++;
        }
        break;
    case HARDEN_STATE_ENABLE_SPRITES:
        ManagedSprite_SetDrawFlag(ctx->attackerSprite1, TRUE);
        ManagedSprite_SetDrawFlag(ctx->attackerSprite2, TRUE);
        ManagedSprite_SetExplicitOamMode(ctx->attackerSprite2, GX_OAM_MODE_OBJWND);
        ctx->state++;
        break;
    case HARDEN_STATE_WAIT_DRAW:
        if (++ctx->timer >= HARDEN_START_DELAY) {
            G2_SetWndOutsidePlane(BATTLE_BG_WNDMASK_ALL | GX_WND_PLANEMASK_OBJ, FALSE);
            G2_SetWndOBJInsidePlane(BATTLE_BG_WNDMASK_ALL | GX_WND_PLANEMASK_OBJ, FALSE);
            ManagedSprite_SetDrawFlag(ctx->attackerSprite1, FALSE);
            ManagedSprite_SetDrawFlag(ctx->attackerSprite2, FALSE);
            ctx->timer = 0;
            ctx->state++;
        }
        break;
    default:
        GX_SetVisibleWnd(GX_WNDMASK_NONE);
        BattleAnimSystem_EndAnimTask(ctx->battleAnimSys, task);
        Heap_Free(ctx);
        return;
    }

    ManagedSprite_TickFrame(ctx->attackerSprite1);
    ManagedSprite_TickFrame(ctx->attackerSprite2);
    SpriteSystem_DrawSprites(ctx->pokemonSpriteManager);
}

void BattleAnimScriptFunc_Harden(BattleAnimSystem *system)
{
    HardenContext *ctx = BattleAnimUtil_Alloc(system, sizeof(HardenContext));

    ctx->battleAnimSys = system;
    ctx->pokemonSpriteManager = BattleAnimSystem_GetPokemonSpriteManager(ctx->battleAnimSys);
    ctx->attackerSprite1 = BattleAnimSystem_GetPokemonSprite(ctx->battleAnimSys, BATTLE_ANIM_MON_SPRITE_0);
    ctx->attackerSprite2 = BattleAnimSystem_GetPokemonSprite(ctx->battleAnimSys, BATTLE_ANIM_MON_SPRITE_1);

    GX_SetVisibleWnd(GX_WNDMASK_OW);
    G2_SetWndOutsidePlane(BATTLE_BG_WNDMASK_ALL | GX_WND_PLANEMASK_OBJ, FALSE);
    G2_SetWndOBJInsidePlane(BATTLE_BG_WNDMASK_WINDOW | GX_WND_PLANEMASK_OBJ, FALSE);

    int paletteIndex = BattleAnimSystem_GetBattlerSpritePaletteIndex(ctx->battleAnimSys, BattleAnimSystem_GetAttacker(ctx->battleAnimSys));
    int narcID = BattleAnimSystem_GetBattlerSpriteNarcID(ctx->battleAnimSys, BattleAnimSystem_GetAttacker(ctx->battleAnimSys));

    int palOffset = PlttTransfer_GetPlttOffset(Sprite_GetPaletteProxy(ctx->attackerSprite1->sprite), NNS_G2D_VRAM_TYPE_2DMAIN);
    PaletteData_LoadBufferFromFileStartWithTint(
        BattleAnimSystem_GetPaletteData(ctx->battleAnimSys),
        narcID,
        paletteIndex,
        BattleAnimSystem_GetHeapID(system),
        PLTTBUF_MAIN_OBJ,
        PALETTE_SIZE_BYTES,
        PLTT_DEST(palOffset),
        HARDEN_TINT_R,
        HARDEN_TINT_G,
        HARDEN_TINT_B);

    ManagedSprite_SetDrawFlag(ctx->attackerSprite1, FALSE);
    ManagedSprite_SetDrawFlag(ctx->attackerSprite2, FALSE);

    BattleAnimSystem_StartAnimTask(ctx->battleAnimSys, BattleAnimTask_Harden, ctx);
}

extern const u8 sMinimizeSpriteDelays[4];

void BattleAnimTask_Minimize(SysTask *task, void *param)
{
    int i;
    int done;
    MinimizeContext *ctx = param;

    switch (ctx->state) {
    case MINIMIZE_STATE_INIT:
        PokemonSprite_SetAttribute(ctx->attackerSprite, MON_SPRITE_PARTIAL_DRAW, TRUE);
        ctx->state++;
        break;
    case MINIMIZE_STATE_SHRINK:
        done = 0;

        for (i = 0; i < MINIMIZE_SPRITE_COUNT; i++) {
            switch (ctx->sprites[i].state) {
            case MINIMIZE_SPRITE_STATE_INIT:
                if (++ctx->sprites[i].frameCounter >= sMinimizeSpriteDelays[i]) {
                    ScaleLerpContext_InitXY(
                        &ctx->sprites[i].scale,
                        BASE_SCALE_XY,
                        MINIMIZE_SHRINK_SCALE_X,
                        BASE_SCALE_XY,
                        MINIMIZE_SHRINK_SCALE_Y,
                        BASE_SCALE_XY,
                        MINIMIZE_SHRINK_FRAMES);
                    ctx->sprites[i].state++;
                }
                break;
            case MINIMIZE_SPRITE_STATE_SHRINK:
                if (ScaleLerpContext_UpdateXY(&ctx->sprites[i].scale) == FALSE) {
                    ctx->sprites[i].state++;
                } else {
                    f32 scaleX, scaleY;
                    ScaleLerpContext_GetAffineScale(&ctx->sprites[i].scale, &scaleX, &scaleY);

                    ManagedSprite_SetAffineScale(ctx->sprites[i].sprite, scaleX * ctx->spriteDir, scaleY);
                    BattleAnimUtil_SetSpriteAnchoredPosition(
                        ctx->sprites[i].sprite,
                        ctx->attackerY,
                        ctx->attackerSpriteHeight,
                        ctx->sprites[i].scale.data[XY_PARAM_CUR_Y],
                        BATTLE_ANIM_ANCHOR_BOTTOM);
                }
                break;
            default:
                done++;
                break;
            }

            ManagedSprite_TickFrame(ctx->sprites[i].sprite);
        }

        if (done >= MINIMIZE_SPRITE_COUNT) {
            ctx->cycles++;

            if (ctx->cycles < MINIMIZE_SHRINK_CYCLES) {
                for (i = 0; i < MINIMIZE_SPRITE_COUNT; i++) {
                    s16 x, y;
                    ManagedSprite_GetPositionXY(ctx->sprites[i].sprite, &x, &y);
                    ManagedSprite_SetPositionXY(ctx->sprites[i].sprite, x, ctx->attackerY);
                    ManagedSprite_SetAffineScale(ctx->sprites[i].sprite, 1.0f * ctx->spriteDir, 1.0f);

                    ctx->sprites[i].state = MINIMIZE_SPRITE_STATE_INIT;
                    ctx->sprites[i].frameCounter = 0;
                }

                ctx->state--;
            } else {
                ctx->state++;
            }
        }
        break;
    case MINIMIZE_STATE_SETUP_GROW:
        for (i = 0; i < MINIMIZE_SPRITE_COUNT; i++) {
            ManagedSprite_SetExplicitOamMode(ctx->sprites[i].sprite, GX_OAM_MODE_NORMAL);
            ScaleLerpContext_InitXY(
                &ctx->sprites[i].scale,
                MINIMIZE_SHRINK_SCALE_X,
                BASE_SCALE_XY,
                MINIMIZE_SHRINK_SCALE_Y,
                BASE_SCALE_XY,
                BASE_SCALE_XY,
                MINIMIZE_SHRINK_FRAMES);
        }

        ctx->state++;
        break;
    case MINIMIZE_STATE_GROW:
        done = 0;

        for (i = 0; i < MINIMIZE_SPRITE_COUNT; i++) {
            if (ScaleLerpContext_UpdateXY(&ctx->sprites[i].scale) == FALSE) {
                done++;
            } else {
                f32 scaleX, scaleY;
                ScaleLerpContext_GetAffineScale(&ctx->sprites[i].scale, &scaleX, &scaleY);
                ManagedSprite_SetAffineScale(ctx->sprites[i].sprite, scaleX * ctx->spriteDir, scaleY);

                BattleAnimUtil_SetSpriteAnchoredPosition(
                    ctx->sprites[i].sprite,
                    ctx->attackerY,
                    ctx->attackerSpriteHeight,
                    ctx->sprites[i].scale.data[XY_PARAM_CUR_Y],
                    BATTLE_ANIM_ANCHOR_BOTTOM);
            }
        }

        if (done >= MINIMIZE_SPRITE_COUNT) {
            ctx->state++;
        }
        break;
    default:
        PokemonSprite_SetAttribute(ctx->attackerSprite, MON_SPRITE_PARTIAL_DRAW, 0);
        BattleAnimSystem_EndAnimTask(ctx->battleAnimSys, task);
        Heap_Free(ctx);
        return;
    }

    SpriteSystem_DrawSprites(ctx->pokemonSpriteManager);
}

void BattleAnimScriptFunc_Minimize(BattleAnimSystem *system)
{
    MinimizeContext *ctx = BattleAnimUtil_Alloc(system, sizeof(MinimizeContext));

    ctx->state = MINIMIZE_STATE_INIT;
    ctx->cycles = 0;
    ctx->battleAnimSys = system;
    ctx->pokemonSpriteManager = BattleAnimSystem_GetPokemonSpriteManager(ctx->battleAnimSys);
    ctx->attackerSprite = BattleAnimSystem_GetBattlerSprite(ctx->battleAnimSys, BattleAnimSystem_GetAttacker(ctx->battleAnimSys));
    ctx->attackerY = PokemonSprite_GetAttribute(ctx->attackerSprite, MON_SPRITE_Y_CENTER);
    ctx->attackerY -= PokemonSprite_GetAttribute(ctx->attackerSprite, MON_SPRITE_SHADOW_HEIGHT);
    ctx->attackerSpriteHeight = BattleAnimSystem_GetBattlerSpriteOffset(ctx->battleAnimSys, BattleAnimSystem_GetAttacker(ctx->battleAnimSys));

    BattleAnimUtil_SetSpriteBgBlending(ctx->battleAnimSys, BATTLE_ANIM_DEFAULT_ALPHA, BATTLE_ANIM_DEFAULT_ALPHA);
    G2_ChangeBlendAlpha(MINIMIZE_SPRITE_ALPHA, MINIMIZE_BG_ALPHA);

    for (int i = 0; i < MINIMIZE_SPRITE_COUNT; i++) {
        ctx->sprites[i].state = MINIMIZE_SPRITE_STATE_INIT;
        ctx->sprites[i].frameCounter = 0;
        ctx->sprites[i].sprite = BattleAnimSystem_GetPokemonSprite(ctx->battleAnimSys, i);

        ManagedSprite_SetAffineOverwriteMode(ctx->sprites[i].sprite, AFFINE_OVERWRITE_MODE_DOUBLE);
        ManagedSprite_SetExplicitOamMode(ctx->sprites[i].sprite, GX_OAM_MODE_XLU);
        ManagedSprite_SetPriority(ctx->sprites[i].sprite, i + 1);
    }

    if (BattleAnimSystem_ShouldBattlerSpriteBeFlipped(system, BATTLER_ROLE_ATTACKER) == TRUE) {
        ctx->spriteDir = -1;
    } else {
        ctx->spriteDir = +1;
    }

    for (int i = 0; i < MINIMIZE_SPRITE_COUNT; i++) {
        ManagedSprite_SetAffineScale(ctx->sprites[i].sprite, 1.0f * ctx->spriteDir, 1.0f);
    }

    BattleAnimSystem_StartAnimTask(ctx->battleAnimSys, BattleAnimTask_Minimize, ctx);
}

extern const s16 sEarthquakeShakeExtents[8];

void BattleAnimTask_Earthquake(SysTask *task, void *param)
{
    EarthquakeContext *ctx = param;

    switch (ctx->state) {
    case EARTHQUAKE_STATE_INIT:
        PaletteData_StartFade(
            BattleAnimSystem_GetPaletteData(ctx->battleAnimSys),
            PLTTBUF_MAIN_BG_F,
            BattleAnimSystem_GetBaseBgPalettes(ctx->battleAnimSys),
            EARTHQUAKE_BG_FADE_DELAY,
            0,
            EARTHQUAKE_BG_FADE_ALPHA,
            EARTHQUAKE_BG_FADE_COLOR);
        ctx->state++;
        break;
    case EARTHQUAKE_STATE_FADE_BG:
        if (PaletteData_GetSelectedBuffersMask(BattleAnimSystem_GetPaletteData(ctx->battleAnimSys)) != 0) {
            break;
        }

        ctx->state++;
    case EARTHQUAKE_STATE_FLASH:
        ShakeContext_Init(
            &ctx->shake,
            sEarthquakeShakeExtents[ctx->shakeCount],
            EARTHQUAKE_SPRITE_SHAKE_EXTENT_Y,
            EARTHQUAKE_SPRITE_SHAKE_INTERVAL,
            EARTHQUAKE_SPRITE_SHAKE_AMOUNT);

        if (ctx->flashFlag == 0) {
            PaletteData_BlendMulti(
                BattleAnimSystem_GetPaletteData(ctx->battleAnimSys),
                PLTTBUF_MAIN_BG,
                EARTHQUAKE_BG_FLASH_PALETTES,
                EARTHQUAKE_BG_FLASH_ALPHA,
                EARTHQUAKE_BG_FLASH_0_COLOR);
        } else {
            PaletteData_BlendMulti(
                BattleAnimSystem_GetPaletteData(ctx->battleAnimSys),
                PLTTBUF_MAIN_BG,
                EARTHQUAKE_BG_FLASH_PALETTES,
                EARTHQUAKE_BG_FLASH_ALPHA,
                EARTHQUAKE_BG_FLASH_1_COLOR);
        }

        ctx->flashDuration = EARTHQUAKE_BG_FLASH_FRAMES;
        ctx->flashFlag ^= 1;
        ctx->shakeCount++;
        ctx->state++;
    case EARTHQUAKE_STATE_SHAKE:
        if (ShakeContext_Update(&ctx->shake) == FALSE) {
            if (ctx->shakeCount >= NELEMS(sEarthquakeShakeExtents)) {
                ctx->state++;
            } else {
                ctx->state--;
            }
        }

        if (ctx->flashDuration > 0) {
            ctx->flashDuration--;

            if (ctx->flashDuration == 0) {
                PaletteData_BlendMulti(
                    BattleAnimSystem_GetPaletteData(ctx->battleAnimSys),
                    PLTTBUF_MAIN_BG,
                    EARTHQUAKE_BG_FLASH_PALETTES,
                    EARTHQUAKE_BG_FLASH_OFF_ALPHA,
                    EARTHQUAKE_BG_FLASH_OFF_COLOR);
            }
        }

        for (int i = 0; i < MAX_BATTLERS; i++) {
            if (ctx->sprites[i].monSprite == NULL) {
                continue;
            }

            PokemonSprite_SetAttribute(ctx->sprites[i].monSprite, MON_SPRITE_X_CENTER, ctx->sprites[i].basePos.x + ctx->shake.x);
        }

        Bg_SetOffset(ctx->bgConfig, BATTLE_BG_EFFECT, 0, ctx->shake.x);
        break;
    default:
        BattleAnimSystem_EndAnimTask(ctx->battleAnimSys, task);
        Heap_Free(ctx);
        break;
    }
}

void BattleAnimScriptFunc_Earthquake(BattleAnimSystem *system)
{
    EarthquakeContext *ctx = BattleAnimUtil_Alloc(system, sizeof(EarthquakeContext));

    ctx->state = EARTHQUAKE_STATE_INIT;
    ctx->shakeCount = 0;
    ctx->battleAnimSys = system;
    ctx->pokemonSpriteManager = BattleAnimSystem_GetPokemonSpriteManager(ctx->battleAnimSys);
    ctx->bgConfig = BattleAnimSystem_GetBgConfig(ctx->battleAnimSys);

    int sprites = BattleAnimSystem_IsDoubleBattle(ctx->battleAnimSys) == TRUE
        ? BATTLE_ANIM_ALL_BATTLERS
        : (BATTLE_ANIM_ATTACKER | BATTLE_ANIM_DEFENDER);
    BattleAnimUtil_GetBattlerSprites(system, sprites, &ctx->sprites[0], &ctx->spriteCount);

    for (int i = 0; i < ctx->spriteCount; i++) {
        ctx->sprites[i].basePos.x = PokemonSprite_GetAttribute(ctx->sprites[i].monSprite, MON_SPRITE_X_CENTER);
        ctx->sprites[i].basePos.y = PokemonSprite_GetAttribute(ctx->sprites[i].monSprite, MON_SPRITE_Y_CENTER);
    }

    BattleAnimSystem_StartAnimTask(ctx->battleAnimSys, BattleAnimTask_Earthquake, ctx);
}

void BattleAnimTask_Nightmare(SysTask *task, void *param)
{
    NightmareContext *ctx = param;

    switch (ctx->state) {
    case 0:
        if (PosLerpContext_Update(&ctx->pos) == FALSE) {
            ctx->state++;
        }

        // Doesn't do anything
        ShakeContext_Update(&ctx->shake);
        AlphaFadeContext_IsDone(&ctx->alpha);

        ManagedSprite_SetPositionXY(ctx->xluSprite, ctx->pos.x, ctx->pos.y);
        ManagedSprite_TickFrame(ctx->xluSprite);
        SpriteSystem_DrawSprites(ctx->pokemonSpriteManager);
        break;
    default:
        BattleAnimSystem_EndAnimTask(ctx->system, task);
        Heap_Free(ctx);
        break;
    }
}

void BattleAnimScriptFunc_Nightmare(BattleAnimSystem *system)
{
    NightmareContext *ctx = BattleAnimUtil_Alloc(system, sizeof(NightmareContext));

    ctx->state = 0;
    ctx->unused = 0;
    ctx->system = system;
    ctx->pokemonSpriteManager = BattleAnimSystem_GetPokemonSpriteManager(ctx->system);
    ctx->bgConfig = BattleAnimSystem_GetBgConfig(ctx->system);
    ctx->xluSprite = BattleAnimSystem_GetPokemonSprite(ctx->system, BATTLE_ANIM_MON_SPRITE_0);

    int battler;
    if (BattleAnimSystem_GetScriptVar(system, NIGHTMARE_VAR_MOVE_ATTACKER) == FALSE) {
        battler = BattleAnimSystem_GetDefender(ctx->system);
    } else {
        battler = BattleAnimSystem_GetAttacker(ctx->system);
    }

    ctx->monSprite = BattleAnimSystem_GetBattlerSprite(ctx->system, battler);
    BattleAnimUtil_GetMonSpritePos(ctx->monSprite, &ctx->monPos);
    ctx->monPos.y -= PokemonSprite_GetAttribute(ctx->monSprite, MON_SPRITE_SHADOW_HEIGHT);

    int dirX = BattleAnimUtil_GetTransformDirectionX(ctx->system, battler);
    int dirY = BattleAnimUtil_GetTransformDirectionY(ctx->system, battler);

    PosLerpContext_Init(
        &ctx->pos,
        ctx->monPos.x,
        ctx->monPos.x + NIGHTMARE_SPRITE_OFFSET_X * dirX,
        ctx->monPos.y,
        ctx->monPos.y + NIGHTMARE_SPRITE_OFFSET_Y * dirY,
        NIGHTMARE_SPRITE_OFFSET_FRAMES);

    BattleAnimUtil_SetSpriteBlending(
        ctx->system,
        (1 << BattleAnimSystem_GetBgID(system, BATTLE_ANIM_BG_EFFECT)) | GX_BLEND_PLANEMASK_BD | (1 << BattleAnimSystem_GetBgID(system, BATTLE_ANIM_BG_BASE)) | GX_WND_PLANEMASK_BG0,
        BATTLE_ANIM_DEFAULT_ALPHA,
        BATTLE_ANIM_DEFAULT_ALPHA);

    AlphaFadeContext_Init(
        &ctx->alpha,
        NIGHTMARE_SPRITE_START_ALPHA,
        NIGHTMARE_SPRITE_END_ALPHA,
        NIGHTMARE_BG_START_ALPHA,
        NIGHTMARE_BG_END_ALPHA,
        NIGHTMARE_SPRITE_ALPHA_FRAMES);

    ManagedSprite_SetExplicitOamMode(ctx->xluSprite, GX_OAM_MODE_XLU);
    BattleAnimSystem_StartAnimTask(ctx->system, BattleAnimTask_Nightmare, ctx);
}

enum {
    FLAIL_ANGLE_TABLE_ANGLE = 0,
    FLAIL_ANGLE_TABLE_FRAMES,
};

extern const int sFlailAngles[5][2];

void BattleAnimTask_FlailAttackerMode(SysTask *task, void *param);

void BattleAnimTask_FlailDefenderMode(SysTask *task, void *param);

void BattleAnimScriptFunc_Flail(BattleAnimSystem *system);

void BattleAnimTask_Magnitude(SysTask *task, void *param1);

void BattleAnimScriptFunc_Magnitude(BattleAnimSystem *system);

void BattleAnimTask_OdorSleuth(SysTask *task, void *param);

void BattleAnimScriptFunc_OdorSleuth(BattleAnimSystem *system);

void BattleAnimTask_IcicleSpearSprite(SysTask *task, void *param);

void BattleAnimSpriteFunc_IcicleSpear(BattleAnimSystem *system, SpriteSystem *spriteSys, SpriteManager *spriteMan, ManagedSprite *sprite);

void BattleAnimTask_Surf(SysTask *task, void *param);

void BattleAnimScriptFunc_Surf(BattleAnimSystem *system);

static const struct {
    u8 sx, ex;
    u8 sy, ey;
    u8 frames;
} sTrickCupScales[] = {
    { .sx = 100, .ex = 100, .sy = 100, .ey = 70, .frames = 8 },
    { .sx = 100, .ex = 100, .sy = 70, .ey = 120, .frames = 3 },
    { .sx = 100, .ex = 100, .sy = 120, .ey = 100, .frames = 3 }
};

void BattleAnimTask_TrickSprite(SysTask *task, void *param);

void BattleAnimSpriteFunc_Trick(BattleAnimSystem *system, SpriteSystem *spriteSys, SpriteManager *spriteMan, ManagedSprite *sprite);
