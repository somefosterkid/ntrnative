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

void BattleAnimScriptFunc_Splash(BattleAnimSystem *system);

void BattleAnimTask_Harden(SysTask *task, void *param);

void BattleAnimScriptFunc_Harden(BattleAnimSystem *system);

extern const u8 sMinimizeSpriteDelays[4];

void BattleAnimTask_Minimize(SysTask *task, void *param);

void BattleAnimScriptFunc_Minimize(BattleAnimSystem *system);

extern const s16 sEarthquakeShakeExtents[8];

void BattleAnimTask_Earthquake(SysTask *task, void *param);

void BattleAnimScriptFunc_Earthquake(BattleAnimSystem *system);

void BattleAnimTask_Nightmare(SysTask *task, void *param);

void BattleAnimScriptFunc_Nightmare(BattleAnimSystem *system);

enum {
    FLAIL_ANGLE_TABLE_ANGLE = 0,
    FLAIL_ANGLE_TABLE_FRAMES,
};

extern const int sFlailAngles[5][2];

void BattleAnimTask_FlailAttackerMode(SysTask *task, void *param);

void BattleAnimTask_FlailDefenderMode(SysTask *task, void *param)
{
    FlailContext *ctx = param;

    switch (ctx->common.state) {
    case FLAIL_MODE_DEFENDER_STATE_SETUP_SHAKE:
        ShakeContext_Init(
            &ctx->shake,
            ctx->shakeInfo.extentX,
            ctx->shakeInfo.extentY,
            ctx->shakeInfo.interval,
            ctx->shakeInfo.amount);
        ctx->common.state++;
        break;
    case FLAIL_MODE_DEFENDER_STATE_SHAKE: {
        Point2D pos;
        BattleAnimUtil_GetMonSpritePos(ctx->battlerSprites[BATTLER_ROLE_DEFENDER], &pos);

        if (ShakeContext_UpdateAndApplyToMon(&ctx->shake, pos.x, pos.y, ctx->battlerSprites[BATTLER_ROLE_DEFENDER]) == FALSE) {
            ctx->common.state++;
        }

        break;
    }
    default:
        BattleAnimSystem_EndAnimTask(ctx->common.battleAnimSys, task);
        Heap_Free(ctx);
        break;
    }
}

void BattleAnimScriptFunc_Flail(BattleAnimSystem *system)
{
    FlailContext *ctx = BattleAnimUtil_Alloc(system, sizeof(FlailContext));
    BattleAnimSystem_GetCommonData(system, &ctx->common);

    ctx->battlerSprites[BATTLER_ROLE_ATTACKER] = BattleAnimSystem_GetBattlerSprite(
        ctx->common.battleAnimSys,
        BattleAnimSystem_GetAttacker(ctx->common.battleAnimSys));
    ctx->battlerSprites[BATTLER_ROLE_DEFENDER] = BattleAnimSystem_GetBattlerSprite(
        ctx->common.battleAnimSys,
        BattleAnimSystem_GetDefender(ctx->common.battleAnimSys));

    PokemonSprite_SetAttribute(ctx->battlerSprites[BATTLER_ROLE_ATTACKER], MON_SPRITE_Y_PIVOT, FLAIL_WIGGLE_PIVOT_Y);

    int mode = BattleAnimSystem_GetScriptVar(system, FLAIL_VAR_MODE);

    ctx->shakeInfo.extentX = BattleAnimSystem_GetScriptVar(system, FLAIL_VAR_SHAKE_EXTENT_X);
    ctx->shakeInfo.extentY = BattleAnimSystem_GetScriptVar(system, FLAIL_VAR_SHAKE_EXTENT_Y);
    ctx->shakeInfo.interval = BattleAnimSystem_GetScriptVar(system, FLAIL_VAR_SHAKE_INTERVAL);
    ctx->shakeInfo.amount = BattleAnimSystem_GetScriptVar(system, FLAIL_VAR_SHAKE_AMOUNT);
    ctx->shakeInfo.targets = BattleAnimSystem_GetScriptVar(system, 5);

    if (mode == FLAIL_MODE_ATTACKER) {
        BattleAnimSystem_StartAnimTask(ctx->common.battleAnimSys, BattleAnimTask_FlailAttackerMode, ctx);
    } else {
        BattleAnimSystem_StartAnimTask(ctx->common.battleAnimSys, BattleAnimTask_FlailDefenderMode, ctx);
    }
}

void BattleAnimTask_Magnitude(SysTask *task, void *param1)
{
    MagnitudeContext *ctx = param1;

    switch (ctx->common.state) {
    case MAGNITUDE_STATE_INIT:
        ShakeContext_Init(
            &ctx->shake,
            MAGNITUDE_SHAKE_BASE_EXTENT + ctx->power,
            ctx->power,
            MAGNITUDE_SHAKE_INTERVAL,
            MAGNITUDE_SHAKE_AMOUNT);
        ctx->common.state++;
        break;
    case MAGNITUDE_STATE_SHAKE:
        if (ShakeContext_Update(&ctx->shake) == FALSE) {
            ctx->common.state++;
        } else {
            for (int battler = 0; battler < MAX_BATTLERS; battler++) {
                if (ctx->battlerSprites[battler] == NULL) {
                    continue;
                }

                PokemonSprite_SetAttribute(
                    ctx->battlerSprites[battler],
                    MON_SPRITE_X_CENTER,
                    ctx->battlerPositions[battler].x + ctx->shake.x);
            }

            Bg_SetOffset(ctx->common.bgConfig, BATTLE_BG_EFFECT, BG_OFFSET_UPDATE_SET_X, ctx->shake.x);
            Bg_SetOffset(ctx->common.bgConfig, BATTLE_BG_EFFECT, BG_OFFSET_UPDATE_SET_Y, ctx->shake.y);
        }
        break;
    default:
        BattleAnimSystem_EndAnimTask(ctx->common.battleAnimSys, task);
        Heap_Free(ctx);
        break;
    }
}

void BattleAnimScriptFunc_Magnitude(BattleAnimSystem *system)
{
    MagnitudeContext *ctx = BattleAnimUtil_Alloc(system, sizeof(MagnitudeContext));
    BattleAnimSystem_GetCommonData(system, &ctx->common);

    int power = BattleAnimSystem_GetMoveInfo(ctx->common.battleAnimSys, BATTLE_ANIM_MOVE_INFO_POWER);
    switch (power) {
    case 150:
        ctx->power = MAGNITUDE_POWER150_SHAKE_EXTENT;
        break;
    case 110:
        ctx->power = MAGNITUDE_POWER110_SHAKE_EXTENT;
        break;
    case 90:
        ctx->power = MAGNITUDE_POWER90_SHAKE_EXTENT;
        break;
    case 70:
        ctx->power = MAGNITUDE_POWER70_SHAKE_EXTENT;
        break;
    case 50:
        ctx->power = MAGNITUDE_POWER50_SHAKE_EXTENT;
        break;
    case 30:
        ctx->power = MAGNITUDE_POWER30_SHAKE_EXTENT;
        break;
    default:
        ctx->power = MAGNITUDE_DEFAULT_SHAKE_EXTENT;
        break;
    }

    for (int battler = 0; battler < MAX_BATTLERS; battler++) {
        ctx->battlerSprites[battler] = BattleAnimSystem_GetBattlerSprite(ctx->common.battleAnimSys, battler);
        if (ctx->battlerSprites[battler] == NULL) {
            continue;
        }

        BattleAnimUtil_GetMonSpritePos(ctx->battlerSprites[battler], &ctx->battlerPositions[battler]);
    }

    BattleAnimSystem_StartAnimTask(ctx->common.battleAnimSys, BattleAnimTask_Magnitude, ctx);
}

void BattleAnimTask_OdorSleuth(SysTask *task, void *param)
{
    OdorSleuthContext *ctx = param;

    switch (ctx->common.state) {
    case 0:
        ShakeContext_Init(
            &ctx->shake[BATTLER_ROLE_ATTACKER],
            ODOR_SLEUTH_ATTACKER_SHAKE_EXTENT_X,
            ODOR_SLEUTH_ATTACKER_SHAKE_EXTENT_Y,
            ODOR_SLEUTH_ATTACKER_SHAKE_INTERVAL,
            ODOR_SLEUTH_ATTACKER_SHAKE_AMOUNT);
        ShakeContext_Init(
            &ctx->shake[BATTLER_ROLE_DEFENDER],
            ODOR_SLEUTH_DEFENDER_SHAKE_EXTENT_X,
            ODOR_SLEUTH_DEFENDER_SHAKE_EXTENT_Y,
            ODOR_SLEUTH_DEFENDER_SHAKE_INTERVAL,
            ODOR_SLEUTH_DEFENDER_SHAKE_AMOUNT);
        ctx->common.state++;
        break;
    case 1:
        if (ShakeContext_Update(&ctx->shake[BATTLER_ROLE_ATTACKER]) == FALSE) {
            ctx->common.state++;
        } else {
            ManagedSprite_SetPositionXY(
                ctx->monSprites[BATTLER_ROLE_ATTACKER],
                +ctx->spritePositions[BATTLER_ROLE_DEFENDER].x + ctx->shake[BATTLER_ROLE_ATTACKER].x,
                ctx->spritePositions[BATTLER_ROLE_DEFENDER].y + ctx->shake[BATTLER_ROLE_ATTACKER].y);
            ManagedSprite_SetPositionXY(
                ctx->monSprites[BATTLER_ROLE_DEFENDER],
                -ctx->spritePositions[BATTLER_ROLE_DEFENDER].x + ctx->shake[BATTLER_ROLE_ATTACKER].x,
                ctx->spritePositions[BATTLER_ROLE_DEFENDER].y + ctx->shake[BATTLER_ROLE_ATTACKER].y);

            ManagedSprite_TickFrame(ctx->monSprites[BATTLER_ROLE_ATTACKER]);
            ManagedSprite_TickFrame(ctx->monSprites[BATTLER_ROLE_DEFENDER]);
        }

        SpriteSystem_DrawSprites(ctx->common.pokemonSpriteManager);
        break;
    default:
        BattleAnimSystem_EndAnimTask(ctx->common.battleAnimSys, task);
        Heap_Free(ctx);
        break;
    }
}

void BattleAnimScriptFunc_OdorSleuth(BattleAnimSystem *system)
{
    OdorSleuthContext *ctx = BattleAnimUtil_Alloc(system, sizeof(OdorSleuthContext));

    BattleAnimSystem_GetCommonData(system, &ctx->common);

    ctx->monSprites[BATTLER_ROLE_ATTACKER] = BattleAnimSystem_GetPokemonSprite(ctx->common.battleAnimSys, BATTLE_ANIM_MON_SPRITE_0);
    ctx->monSprites[BATTLER_ROLE_DEFENDER] = BattleAnimSystem_GetPokemonSprite(ctx->common.battleAnimSys, BATTLE_ANIM_MON_SPRITE_1);
    ctx->battlerSprites[BATTLER_ROLE_ATTACKER] = BattleAnimSystem_GetBattlerSprite(ctx->common.battleAnimSys, BattleAnimSystem_GetAttacker(ctx->common.battleAnimSys));
    ctx->battlerSprites[BATTLER_ROLE_DEFENDER] = BattleAnimSystem_GetBattlerSprite(ctx->common.battleAnimSys, BattleAnimSystem_GetDefender(ctx->common.battleAnimSys));

    BattleAnimUtil_GetMonSpritePos(ctx->battlerSprites[BATTLER_ROLE_ATTACKER], &ctx->spritePositions[BATTLER_ROLE_ATTACKER]);
    BattleAnimUtil_GetMonSpritePos(ctx->battlerSprites[BATTLER_ROLE_DEFENDER], &ctx->spritePositions[BATTLER_ROLE_DEFENDER]);

    BattleAnimSystem_StartAnimTask(ctx->common.battleAnimSys, BattleAnimTask_OdorSleuth, ctx);
}

void BattleAnimTask_IcicleSpearSprite(SysTask *task, void *param)
{
    IcicleSpearSpriteContext *ctx = param;

    if (XYTransformContext_UpdateAndApplyParabolic(&ctx->pos[0], &ctx->pos[1], ctx->sprite) == FALSE) {
        Sprite_DeleteAndFreeResources(ctx->sprite);
        BattleAnimSystem_EndAnimTask(ctx->common.battleAnimSys, task);
        BattleAnimUtil_Free(ctx);
        ctx = NULL;
        return;
    }

    if (ValueLerpContext_Update(&ctx->angle) == TRUE) {
        ManagedSprite_SetAffineZRotation(ctx->sprite, ctx->angle.value);
    }

    ManagedSprite_TickFrame(ctx->sprite);
    SpriteSystem_DrawSprites(ctx->common.primarySpriteManager);
}

void BattleAnimSpriteFunc_IcicleSpear(BattleAnimSystem *system, SpriteSystem *spriteSys, SpriteManager *spriteMan, ManagedSprite *sprite)
{
    IcicleSpearSpriteContext *ctx = BattleAnimUtil_Alloc(system, sizeof(IcicleSpearSpriteContext));
    BattleAnimSystem_GetCommonData(system, &ctx->common);

    ctx->targetOffset.x = BattleAnimSystem_GetScriptVar(system, ICICLE_SPEAR_SPRITE_VAR_TARGET_OFFSET_X);
    ctx->targetOffset.y = BattleAnimSystem_GetScriptVar(system, ICICLE_SPEAR_SPRITE_VAR_TARGET_OFFSET_Y);
    ctx->movementFrames = BattleAnimSystem_GetScriptVar(system, ICICLE_SPEAR_SPRITE_VAR_MOVEMENT_FRAMES);
    ctx->arcRadius = BattleAnimSystem_GetScriptVar(system, ICICLE_SPEAR_SPRITE_VAR_ARC_RADIUS);

    int dir = BattleAnimUtil_GetTransformDirectionX(system, BattleAnimSystem_GetAttacker(system));
    ctx->sprite = sprite;

    ManagedSprite_SetAffineOverwriteMode(ctx->sprite, AFFINE_OVERWRITE_MODE_DOUBLE);

    ctx->spriteInfo[0].monSprite = BattleAnimSystem_GetBattlerSprite(system, BattleAnimSystem_GetAttacker(system));
    ctx->spriteInfo[1].monSprite = BattleAnimSystem_GetBattlerSprite(system, BattleAnimSystem_GetDefender(system));

    BattleAnimUtil_GetMonSpritePos(ctx->spriteInfo[0].monSprite, &ctx->spriteInfo[0].pos);
    BattleAnimUtil_GetMonSpritePos(ctx->spriteInfo[1].monSprite, &ctx->spriteInfo[1].pos);
    XYTransformContext_InitParabolic(&ctx->pos[0],
        &ctx->pos[1],
        ctx->spriteInfo[0].pos.x,
        ctx->spriteInfo[1].pos.x + (ctx->targetOffset.x * dir),
        ctx->spriteInfo[0].pos.y,
        ctx->spriteInfo[1].pos.y + (ctx->targetOffset.y * dir),
        ctx->movementFrames,
        ctx->arcRadius * FX32_ONE);

    if (BattleAnimSystem_GetBattlerType(system, BattleAnimSystem_GetAttacker(system)) == BATTLER_TYPE_PLAYER_SIDE_SLOT_2
        && BattleAnimSystem_GetBattlerType(system, BattleAnimSystem_GetDefender(system)) == BATTLER_TYPE_PLAYER_SIDE_SLOT_1) {
        dir *= -1;
    }

    if (BattleAnimSystem_GetBattlerType(system, BattleAnimSystem_GetAttacker(system)) == BATTLER_TYPE_ENEMY_SIDE_SLOT_2
        && BattleAnimSystem_GetBattlerType(system, BattleAnimSystem_GetDefender(system)) == BATTLER_TYPE_ENEMY_SIDE_SLOT_1) {
        dir *= -1;
    }

    if (dir > 0) {
        ValueLerpContext_Init(&ctx->angle,
            ICICLE_SPEAR_SPRITE_START_ANGLE * dir,
            ICICLE_SPEAR_SPRITE_END_ANGLE * dir,
            ICICLE_SPEAR_SPRITE_ROTATION_FRAMES);
    } else {
        ValueLerpContext_Init(&ctx->angle,
            ICICLE_SPEAR_SPRITE_RSTART_ANGLE * dir,
            ICICLE_SPEAR_SPRITE_REND_ANGLE * dir,
            ICICLE_SPEAR_SPRITE_ROTATION_FRAMES);
    }

    ManagedSprite_SetAffineZRotation(ctx->sprite, ctx->angle.value);
    XYTransformContext_UpdateAndApplyParabolic(&ctx->pos[0], &ctx->pos[1], ctx->sprite);

    ManagedSprite_TickFrame(ctx->sprite);
    BattleAnimSystem_StartAnimTask(ctx->common.battleAnimSys, BattleAnimTask_IcicleSpearSprite, ctx);
}

void BattleAnimTask_Surf(SysTask *task, void *param)
{
    SurfContext *ctx = param;

    switch (ctx->common.state) {
    case SURF_STATE_COMPRESS:
        ScaleLerpContext_InitXY(
            &ctx->scale,
            SURF_SCALE_INITIAL * ctx->dir,
            SURF_SCALE_COMPRESSED * ctx->dir,
            SURF_SCALE_FRAMES_INITIAL,
            SURF_SCALE_STRETCHED,
            SURF_SCALE_INITIAL,
            SURF_SCALE_FRAMES_GROW);

        ctx->common.state++;
        break;
    case SURF_STATE_STRETCH:
        if (ScaleLerpContext_UpdateXY(&ctx->scale) == FALSE) {
            ScaleLerpContext_InitXY(&ctx->scale, SURF_SCALE_COMPRESSED * ctx->dir, SURF_SCALE_STRETCHED * ctx->dir, SURF_SCALE_FRAMES_STRETCH, SURF_SCALE_FRAMES_COMPRESS, SURF_SCALE_INITIAL, SURF_SCALE_FRAMES_GROW);
            ctx->common.state++;
        } else {
            f32 scaleX, scaleY;
            ScaleLerpContext_GetAffineScale(&ctx->scale, &scaleX, &scaleY);
            ManagedSprite_SetAffineScale(ctx->currentSprite, scaleX, scaleY);
            s16 offsetY = BattleAnimUtil_GetGroundAnchoredScaleOffset(ctx->spritePos.y, SURF_SPRITE_HEIGHT, ctx->scale.data[4]);
            ManagedSprite_SetPositionXY(ctx->currentSprite, ctx->spritePos.x, ctx->spritePos.y + offsetY);

            if (ctx->alphaStart < ctx->alphaTargetStart) {
                ctx->alphaStart++;
            }

            if (ctx->alphaBg > ctx->alphaTargetBg) {
                ctx->alphaBg--;
            }

            G2_ChangeBlendAlpha(ctx->alphaStart, ctx->alphaBg);
        }
        break;
    case SURF_STATE_HOLD:
        if (++ctx->holdTimer >= SURF_HOLD_FRAMES) {
            ctx->common.state++;
        }
        break;
    case SURF_STATE_RESTORE:
        if (ScaleLerpContext_UpdateXY(&ctx->scale) == FALSE) {
            ctx->common.state++;
        } else {
            f32 scaleX, scaleY;
            ScaleLerpContext_GetAffineScale(&ctx->scale, &scaleX, &scaleY);
            ManagedSprite_SetAffineScale(ctx->currentSprite, scaleX, scaleY);
            s16 offsetY = BattleAnimUtil_GetGroundAnchoredScaleOffset(ctx->spritePos.y, SURF_SPRITE_HEIGHT, ctx->scale.data[4]);
            ManagedSprite_SetPositionXY(ctx->currentSprite, ctx->spritePos.x, ctx->spritePos.y + offsetY);

            if (ctx->alphaStart > ctx->alphaEnd) {
                ctx->alphaStart--;
            }

            if (ctx->alphaBg < ctx->alphaReset) {
                ctx->alphaBg++;
            }

            G2_ChangeBlendAlpha(ctx->alphaStart, ctx->alphaBg);
        }
        break;
    default:
        Sprite_DeleteAndFreeResources(ctx->sprites[0]);
        Sprite_DeleteAndFreeResources(ctx->sprites[1]);
        BattleAnimSystem_EndAnimTask(ctx->common.battleAnimSys, task);
        BattleAnimUtil_Free(ctx);
        (ctx) = NULL;
        return;
    }

    ManagedSprite_TickFrame(ctx->currentSprite);
    SpriteSystem_DrawSprites(ctx->common.primarySpriteManager);
}

void BattleAnimScriptFunc_Surf(BattleAnimSystem *system)
{
    SurfContext *ctx = BattleAnimUtil_Alloc(system, sizeof(SurfContext));

    BattleAnimSystem_GetCommonData(system, &ctx->common);

    ctx->sprites[0] = BattleAnimSystem_GetSprite(system, BATTLE_ANIM_MON_SPRITE_0);
    ctx->sprites[1] = BattleAnimSystem_GetSprite(system, BATTLE_ANIM_MON_SPRITE_1);

    BattleAnimUtil_SetSpriteBgBlending(ctx->common.battleAnimSys, BATTLE_ANIM_DEFAULT_ALPHA, BATTLE_ANIM_DEFAULT_ALPHA);

    if (BattleAnimSystem_GetScriptVar(system, 0) == 0) {
        ctx->alphaStart = SURF_ALPHA_TRANSPARENT;
        ctx->alphaBg = SURF_ALPHA_OPAQUE;
        ctx->alphaEnd = SURF_ALPHA_TRANSPARENT;
        ctx->alphaReset = SURF_ALPHA_OPAQUE;
        ctx->alphaTargetStart = SURF_ALPHA_OPAQUE;
        ctx->alphaTargetBg = SURF_ALPHA_TARGET;
    } else {
        ctx->alphaStart = SURF_ALPHA_TRANSPARENT;
        ctx->alphaBg = SURF_ALPHA_OPAQUE;
        ctx->alphaEnd = SURF_ALPHA_TRANSPARENT;
        ctx->alphaReset = SURF_ALPHA_OPAQUE;
        ctx->alphaTargetStart = SURF_ALPHA_OPAQUE;
        ctx->alphaTargetBg = SURF_ALPHA_TARGET;
    }

    if (BattleAnimSystem_IsContest(system) == TRUE) {
        ctx->currentSprite = ctx->sprites[0];
        ManagedSprite_SetDrawFlag(ctx->sprites[1], FALSE);
        ManagedSprite_SetAnim(ctx->currentSprite, 0);
        ctx->spritePos.x = SURF_CONTEST_X;
        ctx->spritePos.y = SURF_CONTEST_Y;
        ManagedSprite_SetExplicitPriority(
            ctx->currentSprite,
            BattleAnimSystem_GetPokemonSpritePriority(system) + 1);
        ctx->dir = -1;
    } else {
        if (BattleAnimUtil_GetBattlerSide(system, BattleAnimSystem_GetAttacker(system))
            == BTLSCR_ENEMY) {
            ctx->currentSprite = ctx->sprites[1];
            ManagedSprite_SetDrawFlag(ctx->sprites[0], FALSE);
            ManagedSprite_SetAnim(ctx->currentSprite, 1);
            ctx->spritePos.x = SURF_ENEMY_SIDE_X;
            ctx->spritePos.y = SURF_ENEMY_SIDE_Y;
        } else {
            ctx->currentSprite = ctx->sprites[0];
            ManagedSprite_SetDrawFlag(ctx->sprites[1], FALSE);
            ManagedSprite_SetAnim(ctx->currentSprite, 0);
            ctx->spritePos.x = SURF_PLAYER_SIDE_X;
            ctx->spritePos.y = SURF_PLAYER_SIDE_Y;
            ManagedSprite_SetExplicitPriority(
                ctx->currentSprite,
                BattleAnimSystem_GetPokemonSpritePriority(system) + 1);
        }

        ctx->dir = 1;
    }

    ManagedSprite_SetPositionXY(ctx->currentSprite, ctx->spritePos.x, ctx->spritePos.y);
    ManagedSprite_SetAffineOverwriteMode(ctx->currentSprite, AFFINE_OVERWRITE_MODE_DOUBLE);
    ManagedSprite_SetExplicitOamMode(ctx->currentSprite, GX_OAM_MODE_XLU);

    ScaleLerpContext_InitXY(
        &ctx->scale,
        SURF_SCALE_INITIAL * ctx->dir,
        SURF_SCALE_INITIAL * ctx->dir,
        SURF_SCALE_INITIAL,
        SURF_SCALE_FRAMES_INITIAL,
        SURF_SCALE_INITIAL,
        1);
    ScaleLerpContext_UpdateXY(&ctx->scale);

    f32 scaleX, scaleY;
    ScaleLerpContext_GetAffineScale(&ctx->scale, &scaleX, &scaleY);
    ManagedSprite_SetAffineScale(ctx->currentSprite, scaleX, scaleY);

    s16 offsetY = BattleAnimUtil_GetGroundAnchoredScaleOffset(
        ctx->spritePos.y,
        SURF_SPRITE_HEIGHT,
        ctx->scale.data[XY_PARAM_CUR_Y]);
    ManagedSprite_SetPositionXY(ctx->currentSprite, ctx->spritePos.x, ctx->spritePos.y + offsetY);

    BattleAnimSystem_StartAnimTask(ctx->common.battleAnimSys, BattleAnimTask_Surf, ctx);
}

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
