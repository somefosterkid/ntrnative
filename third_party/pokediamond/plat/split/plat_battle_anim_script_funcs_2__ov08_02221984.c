#include "battle_anim/script_funcs_2.h"

#include "nitro/gx/g2.h"
#include "nitro/hw/common/lcd.h"
#include <nitro.h>
#include <string.h>

#include "constants/battle.h"
#include "constants/battle/battle_anim.h"
#include "constants/graphics.h"

#include "battle_anim/battle_anim_helpers.h"
#include "battle_anim/battle_anim_system.h"
#include "battle_anim/battle_anim_util.h"
#include "pch/global_pch.h"

#include "battle_script_battlers.h"
#include "bg_window.h"
#include "brightness_controller.h"
#include "enums.h"
#include "heap.h"
#include "math_util.h"
#include "palette.h"
#include "pokemon_sprite.h"
#include "sprite.h"
#include "sprite_system.h"
#include "sys_task_manager.h"

// -------------------------------------------------------------------

// -------------------------------------------------------------------
#define QUICK_ATTACK_AFTERIMAGE_COUNT 2

typedef struct QuickAttackContext {
    BattleAnimSystem *battleAnimSys;
    SpriteManager *pokemonSpriteManager;
    PokemonSprite *attackerSprite;
    XYTransformContext rev;
    ManagedSprite *afterimageSprites[QUICK_ATTACK_AFTERIMAGE_COUNT];
    AfterimageContext afterImageCtx;
    s16 attackerX;
    s16 attackerY;
    s16 attackerShadowHeight;
} QuickAttackContext;

#define QUICK_ATTACK_REVOLUTION_FRAMES            8
#define QUICK_ATTACK_AFTERIMAGE_REVOLUTION_FRAMES 10
#define QUICK_ATTACK_SPRITE_PRIORITY              100
#define QUICK_ATTACK_SPRITE_EXP_PRIORITY          1
#define QUICK_ATTACK_AFTERIMAGE_DELAY             2

// -------------------------------------------------------------------

// -------------------------------------------------------------------
typedef struct DrillPeckContext {
    BattleAnimSystem *battleAnimSys;
    int state;
    s16 delay;
    PokemonSprite *attackerSprite;
    XYTransformContext pos;
    ValueLerpContext angle;
    s16 attackerX;
    s16 attackerY;
} DrillPeckContext;

enum DrillPeckState {
    DRILL_PECK_STATE_MOVE_BWD = 0,
    DRILL_PECK_STATE_ROTATE_FWD,
    DRILL_PECK_STATE_DELAY_1,
    DRILL_PECK_STATE_MOVE_FWD,
    DRILL_PECK_STATE_DELAY_2,
    DRILL_PECK_STATE_ROTATE_BWD,
    DRILL_PECK_STATE_CLEANUP,
};

#define DRILL_PECK_MOVE_BWD_X              (-32)
#define DRILL_PECK_MOVE_BWD_Y              0
#define DRILL_PECK_MOVE_BWD_FRAMES         3
#define DRILL_PECK_ROTATION_FWD_ANGLE      DEG_TO_IDX(20)
#define DRILL_PECK_ROTATION_FWD_FRAMES     8
#define DRILL_PECK_ROTATION_BWD_FRAMES     4
#define DRILL_PECK_MOVE_FWD_FRAMES         2
#define DRILL_PECK_POST_ROTATION_FWD_DELAY 2
#define DRILL_PECK_POST_MOVE_FWD_DELAY     32

// -------------------------------------------------------------------
// Kinesis Sprite
// -------------------------------------------------------------------

#define KINESIS_EXTRA_SPOON_COUNT 2

typedef struct KinesisSpoon {
    ManagedSprite *sprite;
    XYTransformContext revs;
    ValueLerpContext cosWave;
    s16 revStepSizeX;
    s16 posX;
    s16 posY;
    int state;
    BOOL active;
} KinesisSpoon;

enum KinesisSpoonState {
    KINESIS_SPOON_STATE_INIT_REVS = 0,
    KINESIS_SPOON_STATE_REV,
    KINESIS_SPOON_STATE_DONE,
};

typedef struct KinesisSpriteContext {
    BattleAnimSystem *battleAnimSys;
    SpriteSystem *spriteSys;
    SpriteManager *spriteMan;
    KinesisSpoon spoon;
    KinesisSpoon extraSpoons[KINESIS_EXTRA_SPOON_COUNT];
    int state;
    int delay;
    int activeSpoon;
    int spoonAlpha;
} KinesisSpriteContext;

enum KinesisSpriteState {
    KINESIS_SPRITE_STATE_INIT = 0,
    KINESIS_SPRITE_STATE_FADE_IN_SPOONS,
    KINESIS_SPRITE_STATE_FIX_ALPHA,
    KINESIS_SPRITE_STATE_MOVE_SPOONS,
    KINESIS_SPRITE_STATE_ANIMATE_SPOON,
    KINESIS_SPRITE_STATE_FADE_OUT_SPOONS,
    KINESIS_SPRITE_STATE_CLEANUP,
};

#define KINESIS_SPRITE_START_REV_X          DEG_TO_IDX(90)
#define KINESIS_SPRITE_END_REV_X            DEG_TO_IDX(270)
#define KINESIS_SPRITE_START_REV_Y          DEG_TO_IDX(90)
#define KINESIS_SPRITE_END_REV_Y            DEG_TO_IDX(270)
#define KINESIS_SPRITE_REV_RADIUS_X         FX32_CONST(-32)
#define KINESIS_SPRITE_REV_RADIUS_Y         FX32_CONST(-8)
#define KINESIS_SPRITE_REV_STEP             DEG_TO_IDX(10)
#define KINESIS_SPRITE_SPOON_START_ALPHA    0
#define KINESIS_SPRITE_BG_START_ALPHA       31
#define KINESIS_SPRITE_SPOON_END_ALPHA      31
#define KINESIS_SPRITE_ALPHA_SCALE          10
#define KINESIS_SPRITE_SPOON_STAGGER_FRAMES 8

// -------------------------------------------------------------------

// -------------------------------------------------------------------
typedef struct ConfusionContext {
    BattleAnimSystem *battleAnimSys;
    SpriteManager *pokemonSpriteManager;
    int state;
    int unused;
    XYTransformContext shake;
    XYTransformContext scale;
    ManagedSprite *monSprite;
    PokemonSprite *defenderSprite;
    s16 defenderX;
    s16 defenderY;
    s16 jitterDir;
    s16 defenderShadowHeight;
} ConfusionContext;

enum ConfusionState {
    CONFUSION_STATE_GROW = 0,
    CONFUSION_STATE_SHRINK,
    CONFUSION_STATE_CLEANUP,
};

#define CONFUSION_SHAKE_EXTENT_X      2
#define CONFUSION_SHAKE_EXTENT_Y      0
#define CONFUSION_SHAKE_INTERVAL      1
#define CONFUSION_SHAKE_CYCLES        6
#define CONFUSION_SPRITE_PRIORITY     100
#define CONFUSION_SPRITE_EXP_PRIORITY 1
#define CONFUSION_BASE_SCALE_X        10
#define CONFUSION_BASE_SCALE_Y        10
#define CONFUSION_SCALE_X             12
#define CONFUSION_SCALE_Y             15
#define CONFUSION_REFERENCE_SCALE     10
#define CONFUSION_SCALE_FRAMES        7
#define CONFUSION_SCALE_BACK_FRAMES   4
#define CONFUSION_BLEND_A             28
#define CONFUSION_BLEND_B             15
#define CONFUSION_SCALE_X_JITTER      0.1f

// -------------------------------------------------------------------

// -------------------------------------------------------------------
typedef struct AcidArmorContext {
    BattleAnimSystem *battleAnimSys;
    int state;
    int delay;
    PokemonSprite *attackerSprite;
    s16 attackerX;
    s16 attackerY;
    s16 scrollStartY;
    s16 scrollEndY;
    BgScrollContext *bgScroll;
    XYTransformContext pos;
    AlphaFadeContext alphaFade;
} AcidArmorContext;

enum AcidArmorState {
    ACID_ARMOR_STATE_SCROLL = 0,
    ACID_ARMOR_STATE_FADE,
    ACID_ARMOR_STATE_WAIT,
    ACID_ARMOR_STATE_FADE_BACK,
    ACID_ARMOR_STATE_CLEANUP,
};

#define ACID_ARMOR_MOVE_X                 80
#define ACID_ARMOR_MOVE_Y                 40
#define ACID_ARMOR_MOVE_FRAMES            24
#define ACID_ARMOR_SCROLL_CORRECTION      8
#define ACID_ARMOR_SCROLL_ANGLE_INCREMENT DEG_TO_IDX(5)
#define ACID_ARMOR_SCROLL_AMPLITUDE       FX32_CONST(8)
#define ACID_ARMOR_SCROLL_SPEED           80
#define ACID_ARMOR_ALPHA_BASE_START       31
#define ACID_ARMOR_ALPHA_BASE_END         0
#define ACID_ARMOR_ALPHA_EFFECT_START     0
#define ACID_ARMOR_ALPHA_EFFECT_END       31
#define ACID_ARMOR_ALPHA_FADE_FRAMES      16
#define ACID_ARMOR_ALPHA_FADE_DELAY       8 // Delay before starting the second fade

// -------------------------------------------------------------------
// Night Shade (Attacker)
// -------------------------------------------------------------------
typedef struct NightShaderAttackerContext {
    BattleAnimSystem *battleAnimSys;
    SpriteManager *pokemonSpriteManager;
    int state;
    int delay;
    ManagedSprite *xluSprite;
    XYTransformContext scale;
    ValueLerpContext alpha;
    BOOL isContest;
} NightShaderAttackerContext;

enum NightShadeAttackerState {
    NIGHT_SHADE_ATTACKER_STATE_FADE_IN = 0,
    NIGHT_SHADE_ATTACKER_STATE_DELAY,
    NIGHT_SHADE_ATTACKER_STATE_GROW,
    NIGHT_SHADE_ATTACKER_STATE_CLEANUP,
};

#define NIGHT_SHADE_ATTACKER_START_SCALE         14
#define NIGHT_SHADE_ATTACKER_END_SCALE           10
#define NIGHT_SHADE_ATTACKER_REF_SCALE           10
#define NIGHT_SHADE_ATTACKER_START_ALPHA         0
#define NIGHT_SHADE_ATTACKER_END_ALPHA           16
#define NIGHT_SHADE_ATTACKER_SCALE_FRAMES        8
#define NIGHT_SHADE_ATTACKER_ALPHA_FRAMES        8
#define NIGHT_SHADE_ATTACKER_SPRITE_PRIORITY     100
#define NIGHT_SHADE_ATTACKER_SPRITE_EXP_PRIORITY 1
#define NIGHT_SHADE_ATTACKER_SPRITE_MAX_ALPHA    31
#define NIGHT_SHADE_ATTACKER_SCALE_DELAY         32
#define NIGHT_SHADE_ATTACKER_START_SCALE_F       ((f32)NIGHT_SHADE_ATTACKER_START_SCALE / NIGHT_SHADE_ATTACKER_REF_SCALE)

// -------------------------------------------------------------------
// Night Shade (Defender)
// -------------------------------------------------------------------
typedef struct NightShadeDefenderContext {
    BattleAnimSystem *battleAnimSys;
    int state;
    PokemonSprite *defenderSprite;
    ManagedSprite *managedSprite;
    BOOL animateManagedSprite;
    XYTransformContext shake;
    s16 defenderX;
    s16 defenderY;
    int defenderShadowHeight;
} NightShadeDefenderContext;

enum NightShadeDefenderState {
    NIGHT_SHADE_DEFENDER_STATE_FADE_OUT = 0,
    NIGHT_SHADE_DEFENDER_STATE_FADE_IN,
    NIGHT_SHADE_DEFENDER_STATE_CLEANUP,
};

#define NIGHT_SHADE_DEFENDER_SHAKE_EXTENT_X   4
#define NIGHT_SHADE_DEFENDER_SHAKE_EXTENT_Y   0
#define NIGHT_SHADE_DEFENDER_SHAKE_INTERVAL   1
#define NIGHT_SHADE_DEFENDER_SHAKE_CYCLES     4
#define NIGHT_SHADE_DEFENDER_FADE_START_ALPHA 0
#define NIGHT_SHADE_DEFENDER_FADE_END_ALPHA   16
#define NIGHT_SHADE_DEFENDER_FADE_COLOR       COLOR_BLACK
#define NIGHT_SHADE_DEFENDER_FADE_DELAY       0
#define NIGHT_SHADE_DEFENDER_FADE_PLTTBUF     PLTTBUF_MAIN_OBJ_F

// -------------------------------------------------------------------
// Spite
// -------------------------------------------------------------------
typedef struct SpiteContext {
    BattleAnimSystem *battleAnimSys;
    int state;
    int subState;
    int unused;
    PokemonSprite *defenderSprite;
    BgScrollContext *bgScroll;
    PaletteData *paletteData;
    AlphaFadeContext alpha;
    int delay;
    ManagedSprite *monSprite;
} SpiteContext;

enum SpiteState {
    SPITE_STATE_INIT = 0,
    SPITE_STATE_SCROLL_AND_FADE,
    SPITE_STATE_CLEANUP,

    SPITE_SUB_STATE_FADE_IN = 0,
    SPITE_SUB_STATE_SCROLL,
    SPITE_SUB_STATE_FADE_OUT,
    SPITE_SUB_STATE_FINISH,
};

#define SPITE_XLU_SPRITE_START_ALPHA 0
#define SPITE_XLU_SPRITE_END_ALPHA   8
#define SPITE_BACKGROUND_START_ALPHA 16
#define SPITE_BACKGROUND_END_ALPHA   8
#define SPITE_ALPHA_FADE_FRAMES      24
#define SPITE_SCROLL_DURATION        32
#define SPITE_SCROLL_ANGLE_INCREMENT DEG_TO_IDX(5)
#define SPITE_SCROLL_AMPLITUDE       FX32_CONST(5)
#define SPITE_SCROLL_SPEED           100
#define SPITE_BLEND_PLTTBUF          PLTTBUF_MAIN_BG
#define SPITE_BLEND_PALETTE          8
#define SPITE_BLEND_FRACTION         8
#define SPITE_BLEND_COLOR            COLOR_BLACK

// -------------------------------------------------------------------
// Metronome Sprite
// -------------------------------------------------------------------
typedef struct MetronomeSpriteContext {
    BattleAnimSystem *battleAnimSys;
    SpriteSystem *spriteSys;
    SpriteManager *spriteMan;
    int state;
    ManagedSprite *sprite;
    XYTransformContext scale;
    ValueLerpContext angle;
    int counter;
    int nextEndAngle;
    int scaleDir;
} MetronomeSpriteContext;

enum MetronomeSpriteState {
    METRONOME_SPRITE_STATE_GROW = 0,
    METRONOME_SPRITE_STATE_WIGGLE,
    METRONOME_SPRITE_STATE_SHRINK,
    METRONOME_SPRITE_STATE_CLEANUP,
};

#define METRONOME_SPRITE_OFFSET_X        40
#define METRONOME_SPRITE_OFFSET_Y        0
#define METRONOME_SPRITE_AFFINE_OFFSET_X (-12)
#define METRONOME_SPRITE_AFFINE_OFFSET_Y 12
#define METRONOME_SPRITE_START_SCALE     1
#define METRONOME_SPRITE_END_SCALE       10
#define METRONOME_SPRITE_REF_SCALE       10
#define METRONOME_SPRITE_SCALE_FRAMES    8
#define METRONOME_SPRITE_START_ANGLE     DEG_TO_IDX(359)
#define METRONOME_SPRITE_END_ANGLE       DEG_TO_IDX(320)
#define METRONOME_SPRITE_RSTART_ANGLE    DEG_TO_IDX(0)
#define METRONOME_SPRITE_REND_ANGLE      DEG_TO_IDX(40)
#define METRONOME_SPRITE_ROTATE_FRAMES   4
#define METRONOME_SPRITE_WAGGLE_COUNT    5

// -------------------------------------------------------------------
// Constrict Sprite
// -------------------------------------------------------------------
#define CONSTRICT_VINE_COUNT 4

typedef struct ConstrictVine {
    ManagedSprite *sprite;
    XYTransformContext scale;
    BOOL flip;
    int scaleCounter;
    int nextStartScale;
    int nextEndScale;
} ConstrictVine;

typedef struct ConstrictSpriteContext {
    BattleAnimSystem *battleAnimSys;
    SpriteSystem *spriteSys;
    SpriteManager *spriteMan;
    int state;
    int counter;
    int vineIdx;
    PokemonSprite *defenderSprite;
    s16 defenderX;
    s16 defenderY;
    XYTransformContext shake;
    ConstrictVine vines[CONSTRICT_VINE_COUNT];
    int unused;
} ConstrictSpriteContext;

enum ConstrictSpriteState {
    CONSTRICT_SPRITE_STATE_ANIMATE = 0,
    CONSTRICT_SPRITE_STATE_SHAKE,
    CONSTRICT_SPRITE_STATE_SCALE,
    CONSTRICT_SPRITE_STATE_CLEANUP,
};

#define CONSTRICT_SPRITE_VINE_BASE_OFFSET_Y  16
#define CONSTRICT_SPRITE_VINE_STEP_OFFSET_Y  10
#define CONSTRICT_SPRITE_SHAKE_EXTENT_X      4
#define CONSTRICT_SPRITE_SHAKE_EXTENT_Y      0
#define CONSTRICT_SPRITE_SHAKE_INTERVAL      1
#define CONSTRICT_SPRITE_SHAKE_AMOUNT        1
#define CONSTRICT_SPRITE_VINE_START_SCALE    10
#define CONSTRICT_SPRITE_VINE_REF_SCALE      10
#define CONSTRICT_SPRITE_VINE_END_SCALE      8
#define CONSTRICT_SPRITE_VINE_SCALE_FRAMES   8
#define CONSTRICT_SPRITE_VINE_STAGGER_FRAMES 4
#define CONSTRICT_SPRITE_VINE_SCALE_COUNT    3

// -------------------------------------------------------------------
// Bonemerang Sprite
// -------------------------------------------------------------------
typedef struct BonemerangSpriteContext {
    BattleAnimSystem *battleAnimSys;
    SpriteSystem *spriteSys;
    SpriteManager *spriteMan;
    int state;
    PokemonSprite *attackerSprite;
    s16 attackerX;
    s16 attackerY;
    XYTransformContext attackerPos;
    s32 dirX;
    PokemonSprite *defenderSprite;
    s16 defenderX;
    s16 defenderY;
    ManagedSprite *sprite;
    XYTransformContext linear;
    XYTransformContext revs;
} BonemerangSpriteContext;

enum BonemerangSpriteState {
    BONEMERANG_SPRITE_STATE_THROW_1 = 0,
    BONEMERANG_SPRITE_STATE_THROW_2,
    BONEMERANG_SPRITE_STATE_BONE_ARC_1,
    BONEMERANG_SPRITE_STATE_BONE_ARC_2,
    BONEMERANG_SPRITE_STATE_CATCH_1,
    BONEMERANG_SPRITE_STATE_CATCH_2,
    BONEMERANG_SPRITE_STATE_CLEANUP,
};

#define BONEMERANG_SPRITE_THROW_MOVE_X        (-16)
#define BONEMERANG_SPRITE_CATCH_MOVE_X        (-32)
#define BONEMERANG_SPRITE_THROW_MOVE_FRAMES_A 4
#define BONEMERANG_SPRITE_THROW_MOVE_FRAMES_B 2
#define BONEMERANG_SPRITE_CATCH_MOVE_FRAMES_A 4
#define BONEMERANG_SPRITE_CATCH_MOVE_FRAMES_B 4
#define BONEMERANG_SPRITE_BONE_ARC_RADIUS     FX32_CONST(32)
#define BONEMERANG_SPRITE_BONE_ARC_FRAMES     10

// -------------------------------------------------------------------

// -------------------------------------------------------------------
typedef struct FaintAttackContext {
    BattleAnimSystem *battleAnimSys;
    SpriteManager *pokemonSpriteManager;
    int state;
    int delay;
    PokemonSprite *attackerSprite;
    ManagedSprite *sprite;
    s16 attackerX;
    s16 attackerY;
    XYTransformContext revs;
    AlphaFadeContext alpha;
    s16 attackerShadowHeight;
} FaintAttackContext;

enum FaintAttackState {
    FAINT_ATTACK_STATE_REVOLVE = 0,
    FAINT_ATTACK_STATE_WAIT,
    FAINT_ATTACK_STATE_FADE_IN,
    FAINT_ATTACK_STATE_CLEANUP,
};

#define FAINT_ATTACK_REVOLUTION_COUNT   2
#define FAINT_ATTACK_REVOLUTION_FRAMES  16
#define FAINT_ATTACK_SPRITE_START_ALPHA 16
#define FAINT_ATTACK_SPRITE_END_ALPHA   0
#define FAINT_ATTACK_ALPHA_FADE_FRAMES  32
#define FAINT_ATTACK_FADE_IN_DELAY      16

// -------------------------------------------------------------------
// Scary Face Sprite
// -------------------------------------------------------------------
typedef struct ScaryFaceSpriteContext {
    BattleAnimSystem *battleAnimSys;
    SpriteSystem *spriteSys;
    SpriteManager *spriteMan;
    int state;
    PokemonSprite *attackerSprite;
    XYTransformContext attackerScale;
    int attackerScaleState;
    ManagedSprite *sprite;
    int faceState;
    XYTransformContext faceScale;
    XYTransformContext facePos;
    AlphaFadeContext faceAlpha;
    s16 baseX;
    s16 baseY;
} ScaryFaceSpriteContext;

enum ScaryFaceSpriteState {
    SCARY_FACE_SPRITE_STATE_ANIMATE = 0,
    SCARY_FACE_SPRITE_STATE_CLEANUP,

    // Sub-state for attacker vertical stretch
    SCARY_FACE_SPRITE_ATTACKER_STATE_GROW = 0,
    SCARY_FACE_SPRITE_ATTACKER_STATE_SHRINK,
    SCARY_FACE_SPRITE_ATTACKER_STATE_DONE,

    // Sub-state for overlay sprite
    SCARY_FACE_SPRITE_FACE_STATE_GROW_AND_MOVE = 0,
    SCARY_FACE_SPRITE_FACE_STATE_FADE_OUT,
    SCARY_FACE_SPRITE_FACE_STATE_DONE,
};

#define SCARY_FACE_SPRITE_ATTACKER_START_SCALE  10
#define SCARY_FACE_SPRITE_ATTACKER_REF_SCALE    10
#define SCARY_FACE_SPRITE_ATTACKER_END_SCALE    15
#define SCARY_FACE_SPRITE_ATTACKER_SCALE_FRAMES 12
#define SCARY_FACE_SPRITE_ATTACKER_NORMAL_SCALE 0x100 // 1.0 in MON_SPRITE_SCALE fixed-point

#define SCARY_FACE_SPRITE_FACE_START_SCALE   5
#define SCARY_FACE_SPRITE_FACE_REF_SCALE     10
#define SCARY_FACE_SPRITE_FACE_END_SCALE     12
#define SCARY_FACE_SPRITE_FACE_SCALE_FRAMES  32
#define SCARY_FACE_SPRITE_FACE_OFFSET_X      32
#define SCARY_FACE_SPRITE_FACE_MOVE_FRAMES   32
#define SCARY_FACE_SPRITE_FACE_MOVE_Y_ENEMY  (-8) // attacker on the enemy side (dirY < 0)
#define SCARY_FACE_SPRITE_FACE_MOVE_Y_PLAYER (-24) // attacker on the player side
#define SCARY_FACE_SPRITE_FADE_EV1_START     16
#define SCARY_FACE_SPRITE_FADE_EV1_END       0
#define SCARY_FACE_SPRITE_FADE_EV2_START     14
#define SCARY_FACE_SPRITE_FADE_EV2_END       16
#define SCARY_FACE_SPRITE_FADE_FRAMES        8
#define SCARY_FACE_SPRITE_BLEND_A            31
#define SCARY_FACE_SPRITE_BLEND_B            26

// -------------------------------------------------------------------
// Foresight
// -------------------------------------------------------------------
typedef struct ForesightSpriteContext {
    BattleAnimSystem *battleAnimSys;
    SpriteSystem *spriteSys;
    SpriteManager *spriteMan;
    int state;
    PokemonSprite *defenderSprite;
    ManagedSprite *sprite;
    XYTransformContext pos;
    AlphaFadeContext alpha;
    s16 baseX;
    s16 baseY;
    int segment;
    int delay;
} ForesightSpriteContext;

enum ForesightSpriteState {
    FORESIGHT_SPRITE_STATE_DELAY = 0,
    FORESIGHT_SPRITE_STATE_MOVE,
    FORESIGHT_SPRITE_STATE_FADE_OUT,
    FORESIGHT_SPRITE_STATE_WAIT_FLASH,
    FORESIGHT_SPRITE_STATE_CLEANUP,
};

#define FORESIGHT_SPRITE_MOVE_EXTENT       80
#define FORESIGHT_SPRITE_MOVE_FRAMES       8
#define FORESIGHT_SPRITE_SEGMENT_COUNT     6
#define FORESIGHT_SPRITE_START_DELAY       4
#define FORESIGHT_SPRITE_FADE_EV1_START    16
#define FORESIGHT_SPRITE_FADE_EV1_END      0
#define FORESIGHT_SPRITE_FADE_EV2_START    0
#define FORESIGHT_SPRITE_FADE_EV2_END      16
#define FORESIGHT_SPRITE_FADE_FRAMES       16
#define FORESIGHT_SPRITE_FLASH_START_ALPHA 0
#define FORESIGHT_SPRITE_FLASH_END_ALPHA   10
#define FORESIGHT_SPRITE_FLASH_DELAY       0
#define FORESIGHT_SPRITE_FLASH_COLOR       GX_RGB(31, 31, 31)

// -------------------------------------------------------------------
// Lock On
// -------------------------------------------------------------------
typedef struct LockOnSpriteContext {
    BattleAnimSystem *battleAnimSys;
    SpriteSystem *spriteSys;
    SpriteManager *spriteMan;
    int state;
    PokemonSprite *defenderSprite;
    PokemonSprite *battlerSprites[MAX_BATTLERS];
    ManagedSprite *sprite;
    XYTransformContext pos;
    s16 baseX;
    s16 baseY;
    int segment;
    int delay;
    int blinkVisible;
} LockOnSpriteContext;

enum LockOnSpriteState {
    LOCK_ON_SPRITE_STATE_DELAY = 0,
    LOCK_ON_SPRITE_STATE_MOVE,
    LOCK_ON_SPRITE_STATE_FLASH,
    LOCK_ON_SPRITE_STATE_FADE_BACK,
    LOCK_ON_SPRITE_STATE_INIT_BLINK,
    LOCK_ON_SPRITE_STATE_BLINK,
    LOCK_ON_SPRITE_STATE_CLEANUP,
};

#define LOCK_ON_SPRITE_MOVE_EXTENT         80
#define LOCK_ON_SPRITE_MOVE_FRAMES         4
#define LOCK_ON_SPRITE_SEGMENT_COUNT       4
#define LOCK_ON_SPRITE_START_DELAY         (-16)
#define LOCK_ON_SPRITE_MOVE_DELAY          1 // state advances once delay exceeds this
#define LOCK_ON_SPRITE_LOCKED_ANIM         1 // reticle "locked" animation index
#define LOCK_ON_SPRITE_FLASH_DELAY         8
#define LOCK_ON_SPRITE_FADE_WAIT           (-8)
#define LOCK_ON_SPRITE_BG_FADE_START       0
#define LOCK_ON_SPRITE_BG_FADE_END         16
#define LOCK_ON_SPRITE_MON_FADE_START      14
#define LOCK_ON_SPRITE_MON_FADE_END        16
#define LOCK_ON_SPRITE_MON_FADE_BACK_START 2
#define LOCK_ON_SPRITE_MON_FADE_BACK_END   0
#define LOCK_ON_SPRITE_FLASH_COLOR         GX_RGBA(31, 31, 31, 1)
#define LOCK_ON_SPRITE_BLINK_COUNT         4
#define LOCK_ON_SPRITE_BLINK_INTERVAL      4
#define LOCK_ON_SPRITE_BLEND_A             31
#define LOCK_ON_SPRITE_BLEND_B             26

// -------------------------------------------------------------------
// Playful Hops (Charm, Attract, Tickle, Captivate)
// -------------------------------------------------------------------
typedef struct PlayfulHopsContext {
    int state;
    BattleAnimSystem *battleAnimSys;
    PokemonSprite *battlerSprite;
    s16 battlerX;
    s16 battlerY;
    ValueLerpContext angle;
    XYTransformContext pos;
    int hopCount;
    int hopState;
    int hopDelay;
    int flipTilt;
} PlayfulHopsContext;

enum PlayfulHopsHopState {
    PLAYFUL_HOPS_HOP_STATE_TILT = 0,
    PLAYFUL_HOPS_HOP_STATE_MOVE_DOWN,
    PLAYFUL_HOPS_HOP_STATE_MOVE_UP,
    PLAYFUL_HOPS_HOP_STATE_DONE,
};

enum PlayfulHopsState {
    PLAYFUL_HOPS_STATE_DO_HOPS = 0,
    PLAYFUL_HOPS_STATE_CLEANUP,
};

#define PLAYFUL_HOPS_SPRITE_X_PIVOT     16
#define PLAYFUL_HOPS_SPRITE_Y_PIVOT     50
#define PLAYFUL_HOPS_TILT_ANGLE         DEG_TO_IDX(15)
#define PLAYFUL_HOPS_TILT_FRAMES        3
#define PLAYFUL_HOPS_HOP_Y_OFFSET       2
#define PLAYFUL_HOPS_HOP_FRAMES         2
#define PLAYFUL_HOPS_HOP_DELAY          0
#define PLAYFUL_HOPS_HOP_COUNT          4
#define PLAYFUL_HOPS_VAR_TARGET_BATTLER 0

// -------------------------------------------------------------------
// Swagger
// -------------------------------------------------------------------
typedef struct SwaggerContext {
    BattleAnimSystem *battleAnimSys;
    int state;
    int delay;
    PokemonSprite *sprite;
    XYTransformContext scale;
    int scaleDelay;
    int subState;
    int baseY;
    int spriteHeight;
} SwaggerContext;

enum SwaggerState {
    SWAGGER_STATE_SCALE = 0,
    SWAGGER_STATE_WAIT,
    SWAGGER_STATE_CLEANUP,

    SWAGGER_SUB_STATE_GROW = 0,
    SWAGGER_SUB_STATE_WAIT,
    SWAGGER_SUB_STATE_SHRINK,
    SWAGGER_SUB_STATE_FINISH,
};

#define SWAGGER_START_SCALE  10
#define SWAGGER_END_SCALE    15
#define SWAGGER_REF_SCALE    10
#define SWAGGER_SCALE_FRAMES 8
#define SWAGGER_SCALE_DELAY  4
#define SWAGGER_END_DELAY    16

// -------------------------------------------------------------------
// Mean Look Sprite
// -------------------------------------------------------------------
typedef struct MeanLookSpriteContext {
    BattleAnimSystem *battleAnimSys;
    SpriteSystem *spriteSys;
    SpriteManager *spriteMan;
    int state;
    int timer;
    ManagedSprite *sprite;
    XYTransformContext scale;
    AlphaFadeContext alpha;
    int pulseState;
    int pulseCount;
    int repeatCount;
    int scaleFrames;
    int startScale;
    int endScale;
    int seqState;
} MeanLookSpriteContext;

enum MeanLookSpriteState {
    MEAN_LOOK_SPRITE_STATE_PULSE = 0,
    MEAN_LOOK_SPRITE_STATE_FLASH,
    MEAN_LOOK_SPRITE_STATE_FADE,
    MEAN_LOOK_SPRITE_STATE_WAIT_FADE,
    MEAN_LOOK_SPRITE_STATE_CLEANUP,

    MEAN_LOOK_SPRITE_PULSE_STATE_SHRINK = 0,
    MEAN_LOOK_SPRITE_PULSE_STATE_GROW,
    MEAN_LOOK_SPRITE_PULSE_STATE_WAIT_FADE,
    MEAN_LOOK_SPRITE_PULSE_STATE_DONE,

    MEAN_LOOK_SPRITE_PULSESEQ_STATE_INIT = 0,
    MEAN_LOOK_SPRITE_PULSESEQ_STATE_RUN,
    MEAN_LOOK_SPRITE_PULSESEQ_STATE_DONE,
};

#define MEAN_LOOK_SPRITE_REPEAT_COUNT      3
#define MEAN_LOOK_SPRITE_PULSE_COUNT       2
#define MEAN_LOOK_SPRITE_DECAY_DIVISOR     3
#define MEAN_LOOK_SPRITE_SCALE_PRECISION   100
#define MEAN_LOOK_SPRITE_START_SCALE       15
#define MEAN_LOOK_SPRITE_REF_SCALE         10
#define MEAN_LOOK_SPRITE_END_SCALE         10
#define MEAN_LOOK_SPRITE_SCALE_FRAMES      4
#define MEAN_LOOK_SPRITE_INIT_ANIM_FRAME   4
#define MEAN_LOOK_SPRITE_BLEND_MIN         0
#define MEAN_LOOK_SPRITE_BLEND_MAX         16
#define MEAN_LOOK_SPRITE_PULSE_ALPHA_START 16
#define MEAN_LOOK_SPRITE_PULSE_ALPHA_END   10
#define MEAN_LOOK_SPRITE_PULSE_FADE_SCALE  2 // alpha fade spans twice the scale frames
#define MEAN_LOOK_SPRITE_FLASH_DELAY       30
#define MEAN_LOOK_SPRITE_FLASH_FADE_FRAMES 4
#define MEAN_LOOK_SPRITE_FADE_OUT_FRAMES   8
#define MEAN_LOOK_SPRITE_BRIGHTNESS_FRAMES 8
#define MEAN_LOOK_SPRITE_BRIGHTNESS_MIN    0
#define MEAN_LOOK_SPRITE_BRIGHTNESS_MAX    16
#define MEAN_LOOK_SPRITE_BRIGHTNESS_PLANES (GX_BLEND_PLANEMASK_BG0 | GX_BLEND_PLANEMASK_BG2 | GX_BLEND_PLANEMASK_BG3)

// -------------------------------------------------------------------
// Return
// -------------------------------------------------------------------
typedef struct ReturnContext {
    int state;
    BattleAnimSystem *battleAnimSys;
    PokemonSprite *attackerSprite;
    s16 attackerX;
    s16 attackerY;
    XYTransformContext pos;
    int moveCount;
} ReturnContext;

enum ReturnState {
    RETURN_STATE_INIT = 0,
    RETURN_STATE_MOVE,
    RETURN_STATE_CLEANUP,
};

#define RETURN_MOVE_START_X 0
#define RETURN_MOVE_START_Y 0
#define RETURN_MOVE_END_X   0
#define RETURN_MOVE_END_Y   32
#define RETURN_MOVE_FRAMES  6
#define RETURN_MOVE_COUNT   4

// -------------------------------------------------------------------

// -------------------------------------------------------------------
typedef struct VitalThrowContext {
    int state;
    BattleAnimSystem *battleAnimSys;
    int dir;
    PokemonSprite *attackerSprite;
    s16 attackerX;
    s16 attackerY;
    XYTransformContext attackerPos;
    PokemonSprite *defenderSprite;
    s16 defenderX;
    s16 defenderY;
    XYTransformContext defenderPos;
} VitalThrowContext;

enum VitalThrowState {
    VITAL_THROW_STATE_INIT = 0,
    VITAL_THROW_STATE_REVOLVE,
    VITAL_THROW_STATE_MOVE_ATTACKER,
    VITAL_THROW_STATE_MOVE_DEFENDER,
    VITAL_THROW_STATE_MOVE_BACK_ATTACKER,
    VITAL_THROW_STATE_MOVE_BACK_DEFENDER,
    VITAL_THROW_STATE_CLEANUP,
};

#define VITAL_THROW_REVOLUTION_COUNT  1
#define VITAL_THROW_REVOLUTION_FRAMES 64
#define VITAL_THROW_MOVE_OFFSET_X     32
#define VITAL_THROW_MOVE_FRAMES       2
#define VITAL_THROW_MOVE_BACK_FRAMES  8

// -------------------------------------------------------------------
// Torment Sprite
// -------------------------------------------------------------------
#define TORMENT_SPEECH_BUBBLE_COUNT 6

typedef struct TormentSpriteContext {
    BattleAnimSystem *battleAnimSys;
    SpriteSystem *spriteSys;
    SpriteManager *spriteMan;
    int state;
    int curSpeechBubble;
    int unused;
    PokemonSprite *attackerSprite;
    XYTransformContext scale;
    int attackerScaleState;
    s16 attackerY;
    s16 attackerOffset;
    ManagedSprite *speechBubbleSprites[TORMENT_SPEECH_BUBBLE_COUNT];
    int speechBubbleStates[TORMENT_SPEECH_BUBBLE_COUNT];
    int speechBubbleEndDelays[TORMENT_SPEECH_BUBBLE_COUNT];
} TormentSpriteContext;

#define TORMENT_SPRITE_SCALE_STEPS     2
#define TORMENT_SPRITE_BASE_SCALE      10
#define TORMENT_SPRITE_SCALE_SMALL_X   9
#define TORMENT_SPRITE_SCALE_SMALL_Y   8
#define TORMENT_SPRITE_SCALE_LARGE_X   11
#define TORMENT_SPRITE_SCALE_LARGE_Y   15
#define TORMENT_SPRITE_ANIM_SPEED      FX32_CONST(2)
#define TORMENT_SPRITE_INBETWEEN_DELAY 8

enum TormentSpriteState {
    TORMENT_SPRITE_STATE_INIT = 0,
    TORMENT_SPRITE_STATE_ANIMATE,
    TORMENT_SPRITE_STATE_DELAY,
    TORMENT_SPRITE_STATE_REINIT,
    TORMENT_SPRITE_STATE_ANIMATE2,
    TORMENT_SPRITE_STATE_CLEANUP,

    TORMENT_SPRITE_ATTACKER_SCALE_STATE_SHRINK = 0,
    TORMENT_SPRITE_ATTACKER_SCALE_STATE_GROW,
    TORMENT_SPRITE_ATTACKER_SCALE_STATE_RESET,
    TORMENT_SPRITE_ATTACKER_SCALE_STATE_DONE,

    TORMENT_SPRITE_SPEECH_BUBBLE_STATE_ANIMATING = 0,
    TORMENT_SPRITE_SPEECH_BUBBLE_STATE_DONE,
};

// -------------------------------------------------------------------
// Baton Pass Sprite
// -------------------------------------------------------------------
typedef struct BatonPassSpriteContext {
    BattleAnimSystem *battleAnimSys;
    SpriteSystem *spriteSys;
    SpriteManager *spriteMan;
    int state;
    PokemonSprite *attackerSprite;
    XYTransformContext attackerScale;
    XYTransformContext attackerPos;
    ManagedSprite *ballSprite;
    XYTransformContext ballPos;
    int unused;
    s16 attackerX;
    s16 attackerY;
} BatonPassSpriteContext;

enum BatonPassSpriteState {
    BATON_PASS_SPRITE_STATE_INIT = 0,
    BATON_PASS_SPRITE_STATE_ANIMATE_BALL,
    BATON_PASS_SPRITE_STATE_ANIMATE_ATTACKER,
    BATON_PASS_SPRITE_STATE_WAIT_BALL_ANIM,
    BATON_PASS_SPRITE_STATE_MOVE_BALL_OFF_SCREEN,
    BATON_PASS_SPRITE_STATE_CLEANUP,
};

#define BATON_PASS_SPRITE_ANIM_FRAMES         8
#define BATON_PASS_SPRITE_ATTACKER_BASE_SCALE 10
#define BATON_PASS_SPRITE_ATTACKER_END_SCALE  0

// -------------------------------------------------------------------
// Memento
// -------------------------------------------------------------------
typedef struct MementoContext {
    BattleAnimSystem *battleAnimSys;
    SpriteManager *pokemonSpriteManager;
    int state;
    int delay;
    int attackerHeight;
    int attackerY;
    ManagedSprite *attackerSprite;
    ManagedSprite *defenderSprite;
    ManagedSprite *attackerPartnerSprite;
    ManagedSprite *defenderPartnerSprite;
    XYTransformContext scale; // Used for Y stretch and defender scale
    XYTransformContext scaleX; // Used for X squish
    XYTransformContext defenderPos;
    int spriteState;
    int spriteDelay;
    AlphaFadeContext alpha;
    PaletteData *paletteData;
    BOOL attackerFlipped;
    BOOL defenderFlipped;
} MementoContext;

enum MementoState {
    MEMENTO_STATE_INIT = 0,
    MEMENTO_STATE_FADE_AND_INIT_ATTACKER,
    MEMENTO_STATE_UPDATE_ATTACKER,
    MEMENTO_STATE_INIT_DEFENDER,
    MEMENTO_STATE_UPDATE_DEFENDER,
    MEMENTO_STATE_FADE,
    MEMENTO_STATE_CLEANUP,

    MEMENTO_ATTACKER_STATE_STRETCH = 0,
    MEMENTO_ATTACKER_STATE_SQUISH,
    MEMENTO_ATTACKER_STATE_FINISH,

    MEMENTO_DEFENDER_STATE_MOVE = 0,
    MEMENTO_DEFENDER_STATE_SCALE,
    MEMENTO_DEFENDER_STATE_FINISH,
};

#define MEMENTO_SPRITE_PRIORITY        100
#define MEMENTO_SPRITE_EXP_PRIORITY    1
#define MEMENTO_SPRITE_START_ALPHA     0
#define MEMENTO_SPRITE_END_ALPHA       8
#define MEMENTO_BG_START_ALPHA         16
#define MEMENTO_ALPHA_FADE_FRAMES      8
#define MEMENTO_REF_SCALE              10
#define MEMENTO_START_SCALE_Y          10
#define MEMENTO_END_SCALE_Y            20
#define MEMENTO_START_SCALE_X          10
#define MEMENTO_END_SCALE_X            1
#define MEMENTO_STRETCH_FRAMES         8
#define MEMENTO_SQUISH_FRAMES          4
#define MEMENTO_SQUISH_DELAY           6
#define MEMENTO_SPRITE_BLEND_COLOR     COLOR_BLACK
#define MEMENTO_SPRITE_BLEND_FRACTION  8
#define MEMENTO_DEFENDER_Y_OFFSET      64
#define MEMENTO_DEFENDER_ANIM_FRAMES   8
#define MEMENTO_DEFENDER_START_SCALE_X 2
#define MEMENTO_DEFENDER_SCALE_DELAY   6
#define MEMENTO_DEFENDER_DELAY         2

// -------------------------------------------------------------------
// Unused
// -------------------------------------------------------------------
#define UNUSED_SPRITE_COUNT 3

typedef struct UnusedSpriteContext {
    BattleAnimSystem *battleAnimSys;
    SpriteSystem *spriteSys;
    SpriteManager *spriteMan;
    int state;
    PokemonSprite *defenderSprite;
    XYTransformContext shake;
    s16 defenderX;
    s16 defenderY;
    ManagedSprite *sprites[UNUSED_SPRITE_COUNT];
    AfterimageContext afterImage;
    XYTransformContext scale;
} UnusedSpriteContext;

// -------------------------------------------------------------------
// Grudge Sprite
// -------------------------------------------------------------------
#define GRUDGE_SPRITE_COUNT 6

typedef struct GrudgeSpriteContext {
    BattleAnimSystem *battleAnimSys;
    SpriteSystem *spriteSys;
    SpriteManager *spriteMan;
    int state;
    int delay;
    int dir;
    ManagedSprite *flameSprites[GRUDGE_SPRITE_COUNT];
    XYTransformContext revs[GRUDGE_SPRITE_COUNT];
    AlphaFadeContext alpha;
    s16 attackerX;
    s16 attackerY;
} GrudgeSpriteContext;

enum GrudgeSpriteState {
    GRUDGE_SPRITE_STATE_INIT = 0,
    GRUDGE_SPRITE_STATE_REVOLVE_AND_FADE_IN,
    GRUDGE_SPRITE_STATE_REVOLVE,
    GRUDGE_SPRITE_STATE_FADE_OUT,
    GIUDGE_SPRITE_STATE_CLEANUP,
};

#define GRUDGE_SPRITE_START_ANGLE          DEG_TO_IDX(0)
#define GRUDGE_SPRITE_END_ANGLE            DEG_TO_IDX(180)
#define GRUDGE_SPRITE_REV_RADIUS           FX32_CONST(50)
#define GRUDGE_SPRITE_REV_FRAMES           48
#define GURDGE_SPRITE_START_ALPHA          1
#define GRUDGE_SPRITE_END_ALPHA            16
#define GRUDGE_SPRITE_MAX_ALPHA            16
#define GRUDGE_SPRITE_ALPHA_FADE_FRAMES    10
#define GRUDGE_SPRITE_REV_X_SCALE          5
#define GRUDGE_SPRITE_REV_Y_SCALE          FX32_CONST(10)
#define GRUDGE_SPRITE_REV_BEHIND_MIN_ANGLE DEG_TO_IDX(90) // Angle range at which the flame is considered to be "behind" the pokemon
#define GRUDGE_SPRITE_REV_BEHIND_MAX_ANGLE DEG_TO_IDX(269)

// -------------------------------------------------------------------
// Grass Whistle Sprite
// -------------------------------------------------------------------
#define GRASS_WHISTLE_SPRITE_NOTE_COUNT 15

typedef struct GrassWhistleSpriteContext {
    BattleAnimSystem *battleAnimSys;
    SpriteSystem *spriteSys;
    SpriteManager *spriteMan;
    int unused;
    int dirX;
    int dirY;
    ManagedSprite *sprites[GRASS_WHISTLE_SPRITE_NOTE_COUNT];
    XYTransformContext notePos[GRASS_WHISTLE_SPRITE_NOTE_COUNT];
    int noteDelay;
    int noteIndex;
} GrassWhistleSpriteContext;

#define GRASS_WHISTLE_SPRITE_NOTE_DELAY           6 // Delay in frames between notes
#define GRASS_WHISTLE_SPRITE_NOTE_MOVE_X          256
#define GRASS_WHISTLE_SPRITE_NOTE_MOVE_Y          (-128)
#define GRASS_WHISTLE_SPRITE_NOTE_MOVE_FRAMES     59
#define GRASS_WHISTLE_SPRITE_NOTE_CURVE_AMPLITUDE FX32_CONST(14)
#define GRASS_WHISTLE_SPRITE_NOTE_SCALE_AMPLITUDE FX32_CONST(0.17f)

// -------------------------------------------------------------------
// Extrasensory
// -------------------------------------------------------------------
typedef struct ExtrasensoryContext {
    BattleAnimSystem *battleAnimSys;
    CustomBgScrollContext *bgScroll;
    int state;
    PokemonSprite *defenderSprite;
    int y;
    int centerY;
    int baseAngle;
    fx32 baseAmplitude;
    int dir;
    int amplitudeStep;
    int delay;
    int count;
    u32 initValue;
} ExtrasensoryContext;

enum ExtrasensoryState {
    EXTRASENSORY_STATE_SET_PARAMS = 0,
    EXTRASENSORY_STATE_SCROLL,
    EXTRASENSORY_STATE_CLEANUP,
};

#define EXTRASENSORY_SCROLL_ANGLE_INCREMENT (DEG_TO_IDX(180) / MON_SPRITE_FRAME_HEIGHT)
#define EXTRASENSORY_SCROLL_Y_RANGE_OFFSET  (-8)
#define EXTRASENSORY_SCROLL_JITTER_FACTOR   FX32_CONST(1)
#define EXTRASENSORY_SCROLL_DAMPENING_VALUE 10
#define EXTRASENSORY_DISTORTION_1_ANGLE     DEG_TO_IDX(180)
#define EXTRASENSORY_DISTORTION_1_STEP      5
#define EXTRASENSORY_DISTORTION_1_AMPLITUDE FX32_CONST(16)
#define EXTRASENSORY_DISTORTION_1_FRAMES    16
#define EXTRASENSORY_DISTORTION_2_ANGLE     DEG_TO_IDX(180)
#define EXTRASENSORY_DISTORTION_2_STEP      (-5)
#define EXTRASENSORY_DISTORTION_2_AMPLITUDE FX32_CONST(-16)
#define EXTRASENSORY_DISTORTION_2_FRAMES    16
#define EXTRASENSORY_DISTORTION_3_ANGLE     DEG_TO_IDX(180)
#define EXTRASENSORY_DISTORTION_3_STEP      10
#define EXTRASENSORY_DISTORTION_3_AMPLITUDE FX32_CONST(20)
#define EXTRASENSORY_DISTORTION_3_FRAMES    16
#define EXTRASENSORY_DISTORTION_COUNT       3

// -------------------------------------------------------------------
// Fake Out Curtain
// -------------------------------------------------------------------
typedef struct FakeOutCurtainContext {
    BattleAnimSystem *battleAnimSys;
    int state;
    int delay;
    XYTransformContext curtainPos;
} FakeOutCurtainContext;

enum FakeOutCurtainState {
    FAKE_OUT_CURTAIN_STATE_INIT = 0,
    FAKE_OUT_CURTAIN_STATE_WAIT,
    FAKE_OUT_CURTAIN_STATE_MOVE_CURTAIN,
    FAKE_OUT_CURTAIN_STATE_HIDE_CURTAIN,
    FAKE_OUT_CURTAIN_STATE_WAIT_FOR_FADE,
    FAKE_OUT_CURTAIN_STATE_CLEANUP,
};

#define FAKE_OUT_CURTAIN_START_X     127
#define FAKE_OUT_CURTAIN_END_X       0
#define FAKE_OUT_CURTAIN_MOVE_FRAMES 8
#define FAKE_OUT_CURTAIN_DELAY       7
#define FAKE_OUT_CURTAIN_COLOR       GX_RGBA(31, 31, 31, 1)
#define FAKE_OUT_CURTAIN_COLOR_ALPHA 16

// -------------------------------------------------------------------
// Fake Out Sprite
// -------------------------------------------------------------------
typedef struct FakeOutSpriteContext {
    BattleAnimSystem *battleAnimSys;
    SpriteSystem *spriteSys;
    SpriteManager *spriteMan;
    int state;
    ManagedSprite *sprite;
    AlphaFadeContext alpha;
} FakeOutSpriteContext;

enum FakeOutSpriteState {
    FAKE_OUT_SPRITE_STATE_INIT = 0,
    FAKE_OUT_SPRITE_STATE_FADE_IN,
    FAKE_OUT_SPRITE_STATE_WAIT_ANIM,
    FAKE_OUT_SPRITE_STATE_FADE_OUT,
    FAKE_OUT_SPRITE_STATE_CLEANUP,
};

#define FAKE_OUT_SPRITE_START_ALPHA       0
#define FAKE_OUT_SPRITE_END_ALPHA         16
#define FAKE_OUT_SPRITE_MAX_ALPHA         16
#define FAKE_OUT_SPRITE_ALPHA_FADE_FRAMES 8

// -------------------------------------------------------------------

// -------------------------------------------------------------------
typedef struct FakeOutContext {
    BattleAnimSystem *battleAnimSys;
    int state;
    s16 defenderY;
    s16 defenderX;
    s16 defenderHeight;
    PokemonSprite *defenderSprite;
    XYTransformContext scale;
    XYTransformContext shake;
    int sx;
    int ex;
    int sy;
    int ey;
    int refScale;
    int cycles;
    int frames;
} FakeOutContext;

enum FakeOutState {
    FAKE_OUT_STATE_INIT_SCALE = 0,
    FAKE_OUT_STATE_SCALE,
    FAKE_OUT_STATE_INIT_RESTORE,
    FAKE_OUT_STATE_RESTORE,
    FAKE_OUT_STATE_CLEANUP,
};

#define FAKE_OUT_SCALE_START_X  10
#define FAKE_OUT_SCALE_START_Y  10
#define FAKE_OUT_SCALE_END_X    7
#define FAKE_OUT_SCALE_END_Y    30
#define FAKE_OUT_SCALE_REF      10
#define FAKE_OUT_SCALE_CYCLES   1
#define FAKE_OUT_SHAKE_FRAMES   SCALE_POKEMON_SPRITE_FRAMES(4, 3)
#define FAKE_OUT_SHAKE_EXTENT_X 2
#define FAKE_OUT_SHAKE_EXTENT_Y 0
#define FAKE_OUT_SHAKE_INTERVAL 1
#define FAKE_OUT_SHAKE_AMOUNT   2

// -------------------------------------------------------------------
// Megahorn (Unused)
// -------------------------------------------------------------------
typedef struct MegahornContext {
    BattleAnimSystem *battleAnimSys;
    SpriteManager *spriteManager;
    XYTransformContext pos;
    ManagedSprite *hornSprite;
} MegahornContext;

#define MEGAHORN_OFFSET_X    64
#define MEGAHORN_OFFSET_Y    (-16)
#define MEGAHORN_MOVE_X      48
#define MEGAHORN_MOVE_Y      (-16)
#define MEGAHORN_MOVE_FRAMES 6

// -------------------------------------------------------------------
// Megahorn (Attacker)
// -------------------------------------------------------------------
typedef struct MegahornAttackerContext {
    BattleAnimSystem *battleAnimSys;
    int state;
    int delay;
    int dirX;
    int dirY;
    PokemonSprite *sprite;
    s16 x;
    s16 y;
    XYTransformContext pos;
    XYTransformContext shake;
} MegahornAttackerContext;

enum MegahornAttackerState {
    MEGAHORN_ATTACKER_STATE_INIT = 0,
    MEGAHORN_ATTACKER_STATE_SHAKE,
    MEGAHORN_ATTACKER_STATE_MOVE,
    MEGAHORN_ATTACKER_STATE_WAIT,
    MEGAHORN_ATTACKER_STATE_MOVE_BACK,
    MEGAHORN_ATTACKER_STATE_CLEANUP,
};

#define MEGAHORN_ATTACKER_SHAKE_EXTENT_X 4
#define MEGAHORN_ATTACKER_SHAKE_EXTENT_Y 0
#define MEGAHORN_ATTACKER_SHAKE_INTERVAL 1
#define MEGAHORN_ATTACKER_SHAKE_AMOUNT   4
#define MEGAHORN_ATTACKER_MOVE_X         40
#define MEGAHORN_ATTACKER_MOVE_Y         (-7)
#define MEGAHORN_ATTACKER_MOVE_FRAMES    4
#define MEGAHORN_ATTACKER_DELAY_FRAMES   8

// -------------------------------------------------------------------
// Megahorn (Defender)
// -------------------------------------------------------------------
typedef struct MegahornDefenderContext {
    BattleAnimSystem *battleAnimSys;
    int state;
    int dirX;
    int dirY;
    PokemonSprite *sprite;
    s16 x;
    s16 y;
    XYTransformContext pos;
    XYTransformContext shake;
} MegahornDefenderContext;

enum MegahornDefenderState {
    MEGAHORN_DEFENDER_STATE_INIT = 0,
    MEGAHORN_DEFENDER_STATE_MOVE,
    MEGAHORN_DEFENDER_STATE_SHAKE,
    MEGAHORN_DEFENDER_STATE_MOVE_BACK,
    MEGAHORN_DEFENDER_STATE_CLEANUP,
};

#define MEGAHORN_DEFENDER_MOVE_X         (-40)
#define MEGAHORN_DEFENDER_MOVE_Y         16
#define MEGAHORN_DEFENDER_MOVE_FRAMES    4
#define MEGAHORN_DEFENDER_SHAKE_EXTENT_X 4
#define MEGAHORN_DEFENDER_SHAKE_EXTENT_Y 0
#define MEGAHORN_DEFENDER_SHAKE_INTERVAL 1
#define MEGAHORN_DEFENDER_SHAKE_AMOUNT   4

void BattleAnimTask_QuickAttack(SysTask *task, void *param)
{
    QuickAttackContext *ctx = param;

    BOOL transformsActive[3];
    transformsActive[0] = RevolutionContext_UpdateAndApplyToMon(&ctx->rev, ctx->attackerX, ctx->attackerY, ctx->attackerSprite);
    transformsActive[1] = Afterimage_Update(&ctx->afterImageCtx);
    transformsActive[2] = FALSE;

    SpriteSystem_DrawSprites(ctx->pokemonSpriteManager);

    for (int i = 0; i < SNELEMS(transformsActive); i++) {
        if (transformsActive[i] == TRUE) {
            return;
        }
    }

    PokemonSprite_SetAttribute(ctx->attackerSprite, MON_SPRITE_X_CENTER, ctx->attackerX);
    PokemonSprite_SetAttribute(ctx->attackerSprite, MON_SPRITE_Y_CENTER, ctx->attackerY + (REVOLUTION_CONTEXT_OVAL_RADIUS_Y >> FX32_SHIFT));
    BattleAnimSystem_EndAnimTask(ctx->battleAnimSys, task);
    Heap_Free(ctx);
}

void BattleAnimScriptFunc_QuickAttack(BattleAnimSystem *system)
{
    QuickAttackContext *ctx = Heap_Alloc(BattleAnimSystem_GetHeapID(system), sizeof(QuickAttackContext));

    ctx->battleAnimSys = system;
    ctx->pokemonSpriteManager = BattleAnimSystem_GetPokemonSpriteManager(ctx->battleAnimSys);
    ctx->attackerSprite = BattleAnimSystem_GetBattlerSprite(ctx->battleAnimSys, BattleAnimSystem_GetAttacker(ctx->battleAnimSys));
    ctx->attackerX = PokemonSprite_GetAttribute(ctx->attackerSprite, MON_SPRITE_X_CENTER);
    ctx->attackerY = PokemonSprite_GetAttribute(ctx->attackerSprite, MON_SPRITE_Y_CENTER);
    ctx->attackerShadowHeight = PokemonSprite_GetAttribute(ctx->attackerSprite, MON_SPRITE_SHADOW_HEIGHT);
    ctx->attackerY -= REVOLUTION_CONTEXT_OVAL_RADIUS_Y >> FX32_SHIFT;

    RevolutionContext_InitOvalRevolutions(&ctx->rev, 1, QUICK_ATTACK_REVOLUTION_FRAMES);

    XYTransformContext afterImageRev;
    RevolutionContext_InitOvalRevolutions(&afterImageRev, 1, QUICK_ATTACK_AFTERIMAGE_REVOLUTION_FRAMES);

    // Adjust rotation direction based on if the attacker is on the player's side or not
    int dir = BattleAnimUtil_GetTransformDirectionX(ctx->battleAnimSys, BattleAnimSystem_GetAttacker(ctx->battleAnimSys));
    ctx->rev.data[XY_PARAM_REV_RADIUS_X] *= dir;
    afterImageRev.data[XY_PARAM_REV_RADIUS_X] *= dir;

    for (int i = 0; i < QUICK_ATTACK_AFTERIMAGE_COUNT; i++) {
        ctx->afterimageSprites[i] = BattleAnimSystem_GetPokemonSprite(ctx->battleAnimSys, i);
        ManagedSprite_SetPriority(ctx->afterimageSprites[i], QUICK_ATTACK_SPRITE_PRIORITY);
        ManagedSprite_SetExplicitPriority(ctx->afterimageSprites[i], QUICK_ATTACK_SPRITE_EXP_PRIORITY);
        ManagedSprite_SetExplicitOamMode(ctx->afterimageSprites[i], GX_OAM_MODE_XLU);
    }

    Afterimage_Init(
        &ctx->afterImageCtx,
        &afterImageRev,
        RevolutionContext_Update,
        ctx->attackerX,
        ctx->attackerY - ctx->attackerShadowHeight,
        QUICK_ATTACK_AFTERIMAGE_DELAY,
        QUICK_ATTACK_AFTERIMAGE_COUNT,
        AFTERIMAGE_TRANSFORM_POSITION,
        ctx->afterimageSprites[0],
        ctx->afterimageSprites[1],
        NULL,
        NULL);

    BattleAnimUtil_SetSpriteBgBlending(ctx->battleAnimSys, -1, -1);
    BattleAnimSystem_StartAnimTask(ctx->battleAnimSys, BattleAnimTask_QuickAttack, ctx);
}

void BattleAnimTask_DrillPeck(SysTask *task, void *param)
{
    DrillPeckContext *ctx = param;

    switch (ctx->state) {
    case DRILL_PECK_STATE_MOVE_BWD:
        if (PosLerpContext_Update(&ctx->pos)) {
            PosLerpContext_Apply(&ctx->pos, ctx->attackerSprite, ctx->attackerX, ctx->attackerY);
        } else {
            PosLerpContext_Init(&ctx->pos, ctx->pos.x, 0, DRILL_PECK_MOVE_BWD_Y, 0, DRILL_PECK_MOVE_FWD_FRAMES);
            ctx->state++;
        }
        break;
    case DRILL_PECK_STATE_ROTATE_FWD:
        if (ValueLerpContext_Update(&ctx->angle)) {
            PokemonSprite_SetAttribute(ctx->attackerSprite, MON_SPRITE_ROTATION_Z, ctx->angle.value);
        } else {
            ValueLerpContext_Init(&ctx->angle, ctx->angle.value, DEG_TO_IDX(0), DRILL_PECK_ROTATION_BWD_FRAMES);
            ctx->state++;
            ctx->delay = DRILL_PECK_POST_ROTATION_FWD_DELAY;
        }
        break;
    case DRILL_PECK_STATE_DELAY_1:
        ctx->delay--;
        if (ctx->delay < 0) {
            ctx->state++;
        }
        break;
    case DRILL_PECK_STATE_MOVE_FWD:
        if (PosLerpContext_Update(&ctx->pos)) {
            PosLerpContext_Apply(&ctx->pos, ctx->attackerSprite, ctx->attackerX, ctx->attackerY);
        } else {
            ctx->state++;
            ctx->delay = DRILL_PECK_POST_MOVE_FWD_DELAY;
        }
        break;
    case DRILL_PECK_STATE_DELAY_2:
        ctx->delay--;
        if (ctx->delay < 0) {
            ctx->state++;
        }
        break;
    case DRILL_PECK_STATE_ROTATE_BWD:
        if (ValueLerpContext_Update(&ctx->angle)) {
            PokemonSprite_SetAttribute(ctx->attackerSprite, MON_SPRITE_ROTATION_Z, ctx->angle.value);
        } else {
            ctx->state++;
        }
        break;
    case DRILL_PECK_STATE_CLEANUP:
        PokemonSprite_SetAttribute(ctx->attackerSprite, MON_SPRITE_X_CENTER, ctx->attackerX);
        PokemonSprite_SetAttribute(ctx->attackerSprite, MON_SPRITE_Y_CENTER, ctx->attackerY);
        PokemonSprite_SetAttribute(ctx->attackerSprite, MON_SPRITE_ROTATION_Z, 0);
        BattleAnimSystem_EndAnimTask(ctx->battleAnimSys, task);
        Heap_Free(ctx);
        break;
    }
}

void BattleAnimScriptFunc_DrillPeck(BattleAnimSystem *system)
{
    // BUG: Should be sizeof(DrillPeckContext), not sizeof(QuickAttackContext)
    DrillPeckContext *ctx = Heap_Alloc(BattleAnimSystem_GetHeapID(system), sizeof(QuickAttackContext));

    ctx->battleAnimSys = system;
    ctx->state = DRILL_PECK_STATE_MOVE_BWD;
    ctx->attackerSprite = BattleAnimSystem_GetBattlerSprite(ctx->battleAnimSys, BattleAnimSystem_GetAttacker(ctx->battleAnimSys));
    ctx->attackerX = PokemonSprite_GetAttribute(ctx->attackerSprite, MON_SPRITE_X_CENTER);
    ctx->attackerY = PokemonSprite_GetAttribute(ctx->attackerSprite, MON_SPRITE_Y_CENTER);

    PosLerpContext_Init(&ctx->pos, 0, DRILL_PECK_MOVE_BWD_X, 0, DRILL_PECK_MOVE_BWD_Y, DRILL_PECK_MOVE_BWD_FRAMES);
    ValueLerpContext_Init(&ctx->angle, 0, DRILL_PECK_ROTATION_FWD_ANGLE, DRILL_PECK_ROTATION_FWD_FRAMES);

    int dir = BattleAnimUtil_GetTransformDirectionX(ctx->battleAnimSys, BattleAnimSystem_GetAttacker(ctx->battleAnimSys));
    ctx->pos.data[XY_PARAM_STEP_SIZE] *= dir;
    ctx->angle.data[VALUE_PARAM_STEP_SIZE] *= dir;

    int defenderDir = BattleAnimUtil_GetTransformDirectionX(ctx->battleAnimSys, BattleAnimSystem_GetDefender(ctx->battleAnimSys));

    enum Battler attackerSide = BattleAnimUtil_GetBattlerSide(system, BattleAnimSystem_GetAttacker(ctx->battleAnimSys));
    enum Battler defenderSide = BattleAnimUtil_GetBattlerSide(system, BattleAnimSystem_GetDefender(ctx->battleAnimSys));

    if (attackerSide == BTLSCR_PLAYER && defenderSide == BTLSCR_PLAYER) {
        PokemonSprite_SetAttribute(ctx->attackerSprite, MON_SPRITE_X_PIVOT, (MON_SPRITE_FRAME_WIDTH / 2) * -1);
        PokemonSprite_SetAttribute(ctx->attackerSprite, MON_SPRITE_Y_PIVOT, MON_SPRITE_FRAME_HEIGHT / 2);
    } else if (attackerSide == BTLSCR_ENEMY && defenderSide == BTLSCR_ENEMY) {
        PokemonSprite_SetAttribute(ctx->attackerSprite, MON_SPRITE_X_PIVOT, (MON_SPRITE_FRAME_WIDTH / 2) * +1);
        PokemonSprite_SetAttribute(ctx->attackerSprite, MON_SPRITE_Y_PIVOT, MON_SPRITE_FRAME_HEIGHT / 2);
    } else {
        PokemonSprite_SetAttribute(ctx->attackerSprite, MON_SPRITE_X_PIVOT, (MON_SPRITE_FRAME_WIDTH / 2) * defenderDir);
        PokemonSprite_SetAttribute(ctx->attackerSprite, MON_SPRITE_Y_PIVOT, MON_SPRITE_FRAME_HEIGHT / 2);
    }

    BattleAnimSystem_StartAnimTask(ctx->battleAnimSys, BattleAnimTask_DrillPeck, ctx);
}

void KinesisSpoon_CopyFrom(KinesisSpoon *spoon, SpriteSystem *spriteSys, SpriteManager *spriteMan, const SpriteTemplate *template, const KinesisSpoon *source)
{
    spoon->sprite = SpriteSystem_NewSprite(spriteSys, spriteMan, template);
    spoon->revs = source->revs;
    spoon->cosWave = source->cosWave;
    spoon->revStepSizeX = source->revStepSizeX;
    spoon->posX = source->posX;
    spoon->posY = source->posY;
    spoon->state = source->state;
    spoon->active = 0;

    ManagedSprite_SetDrawFlag(spoon->sprite, FALSE);
    ManagedSprite_SetPriority(spoon->sprite, 100);
    ManagedSprite_SetExplicitPriority(spoon->sprite, 1);
}

void KinesisSpoon_FreeSprite(KinesisSpoon *spoon)
{
    Sprite_DeleteAndFreeResources(spoon->sprite);
}

void KinesisSpoon_SetDrawFlag(KinesisSpoon *spoon, BOOL draw)
{
    ManagedSprite_SetDrawFlag(spoon->sprite, draw);
}

BOOL KinesisSpoon_Update(KinesisSpoon *spoon)
{
    if (spoon->active == FALSE) {
        return TRUE;
    }

    switch (spoon->state) {
    case KINESIS_SPOON_STATE_INIT_REVS:
    case KINESIS_SPOON_STATE_REV:
        if (RevolutionContext_Update(&spoon->revs)) {
            ValueLerpContext_UpdateSinusoidal(&spoon->cosWave);
            spoon->revs.data[XY_PARAM_REV_STEP_SIZE_X] = spoon->revStepSizeX + spoon->cosWave.value;
            ManagedSprite_SetPositionXY(spoon->sprite, spoon->posX + spoon->revs.x, spoon->posY + spoon->revs.y);
        } else {
            if (spoon->state < KINESIS_SPOON_STATE_REV) {
                if (spoon->state == KINESIS_SPOON_STATE_INIT_REVS) {
                    RevolutionContext_InitWithStepSize(
                        &spoon->revs,
                        spoon->revs.data[XY_PARAM_REV_CUR_X],
                        DEG_TO_IDX(180),
                        spoon->revs.data[XY_PARAM_REV_CUR_X],
                        DEG_TO_IDX(180),
                        spoon->revs.data[XY_PARAM_REV_RADIUS_X],
                        spoon->revs.data[XY_PARAM_REV_RADIUS_Y],
                        KINESIS_SPRITE_REV_STEP);
                }

                ValueLerpContext_InitSinusoidal(
                    &spoon->cosWave,
                    DEG_TO_IDX(0),
                    DEG_TO_IDX(360),
                    -FX32_ONE,
                    spoon->revs.data[XY_PARAM_REV_STEPS]);
            }

            spoon->state++;
        }
        break;
    case KINESIS_SPOON_STATE_DONE:
        return FALSE;
    }

    return TRUE;
}

void BattleAnimTask_KinesisSprite(SysTask *task, void *param)
{
    KinesisSpriteContext *ctx = param;
    int i;

    switch (ctx->state) {
    case KINESIS_SPRITE_STATE_INIT:
        KinesisSpoon_Update(&ctx->spoon);
        ctx->state++;
        break;
    case KINESIS_SPRITE_STATE_FADE_IN_SPOONS:
        ctx->spoonAlpha += 1 * KINESIS_SPRITE_ALPHA_SCALE;
        G2_ChangeBlendAlpha(
            ctx->spoonAlpha / KINESIS_SPRITE_ALPHA_SCALE,
            KINESIS_SPRITE_BG_START_ALPHA - (ctx->spoonAlpha / KINESIS_SPRITE_ALPHA_SCALE));

        if (ctx->spoonAlpha >= KINESIS_SPRITE_SPOON_END_ALPHA * KINESIS_SPRITE_ALPHA_SCALE) {
            ManagedSprite_SetExplicitOamMode(ctx->spoon.sprite, GX_OAM_MODE_NORMAL);

            ctx->state++;
        }
        break;
    case KINESIS_SPRITE_STATE_FIX_ALPHA:
        G2_ChangeBlendAlpha(BATTLE_ANIM_DEFAULT_ALPHA, BATTLE_ANIM_DEFAULT_ALPHA);
        ctx->state++;
        break;
    case KINESIS_SPRITE_STATE_MOVE_SPOONS: {
        if (ctx->delay <= 0) {
            ctx->extraSpoons[ctx->activeSpoon].active = TRUE;
            ManagedSprite_SetDrawFlag(ctx->extraSpoons[ctx->activeSpoon].sprite, TRUE);
            ctx->activeSpoon++;
            ctx->delay = KINESIS_SPRITE_SPOON_STAGGER_FRAMES;
        }

        if (ctx->activeSpoon < KINESIS_EXTRA_SPOON_COUNT) {
            ctx->delay--;
        }

        BOOL anyActive = KinesisSpoon_Update(&ctx->spoon);

        for (i = 0; i < KINESIS_EXTRA_SPOON_COUNT; i++) {
            BOOL active = KinesisSpoon_Update(&ctx->extraSpoons[i]);
            if (active == FALSE) {
                KinesisSpoon_SetDrawFlag(&ctx->extraSpoons[i], FALSE);
            }

            anyActive |= active;
        }

        if (anyActive == FALSE) {
            ctx->state++;
        }
        break;
    }
    case KINESIS_SPRITE_STATE_ANIMATE_SPOON:
        ManagedSprite_TickFrame(ctx->spoon.sprite);

        if (Sprite_IsAnimated(ctx->spoon.sprite->sprite) == FALSE) {
            ManagedSprite_SetExplicitOamMode(ctx->spoon.sprite, GX_OAM_MODE_XLU);
            ctx->state++;
        }
        break;
    case KINESIS_SPRITE_STATE_FADE_OUT_SPOONS:
        ctx->spoonAlpha -= 1 * KINESIS_SPRITE_ALPHA_SCALE;
        G2_ChangeBlendAlpha(
            ctx->spoonAlpha / KINESIS_SPRITE_ALPHA_SCALE,
            KINESIS_SPRITE_BG_START_ALPHA - (ctx->spoonAlpha / KINESIS_SPRITE_ALPHA_SCALE));

        if (ctx->spoonAlpha <= 0) {
            ctx->state++;
        }
        break;
    case KINESIS_SPRITE_STATE_CLEANUP:
        for (i = 0; i < KINESIS_EXTRA_SPOON_COUNT; i++) {
            KinesisSpoon_FreeSprite(&ctx->extraSpoons[i]);
        }

        Sprite_DeleteAndFreeResources(ctx->spoon.sprite);
        BattleAnimSystem_EndAnimTask(ctx->battleAnimSys, task);
        Heap_Free(ctx);

        return;
    }

    SpriteSystem_DrawSprites(ctx->spriteMan);
}

void BattleAnimSpriteFunc_Kinesis(BattleAnimSystem *system, SpriteSystem *spriteSys, SpriteManager *spriteMan, ManagedSprite *sprite)
{
    SpriteTemplate template;
    int i;

    KinesisSpriteContext *ctx = Heap_Alloc(BattleAnimSystem_GetHeapID(system), sizeof(KinesisSpriteContext));

    ctx->battleAnimSys = system;
    ctx->spriteSys = spriteSys;
    ctx->spriteMan = spriteMan;
    ctx->delay = KINESIS_SPRITE_SPOON_STAGGER_FRAMES;
    ctx->activeSpoon = 0;
    ctx->state = 0;

    int attacker = BattleAnimSystem_GetAttacker(system);
    int revRadiusX = BattleAnimUtil_GetTransformDirectionX(system, attacker);
    revRadiusX *= KINESIS_SPRITE_REV_RADIUS_X;

    ctx->spoon.sprite = sprite;
    ctx->spoon.state = 0;

    RevolutionContext_InitWithStepSize(
        &ctx->spoon.revs,
        KINESIS_SPRITE_START_REV_X,
        KINESIS_SPRITE_END_REV_X,
        KINESIS_SPRITE_START_REV_Y,
        KINESIS_SPRITE_END_REV_Y,
        revRadiusX,
        KINESIS_SPRITE_REV_RADIUS_Y,
        KINESIS_SPRITE_REV_STEP);
    ValueLerpContext_InitSinusoidal(
        &ctx->spoon.cosWave,
        DEG_TO_IDX(0),
        DEG_TO_IDX(360),
        -1 * FX32_ONE,
        ctx->spoon.revs.data[0]);

    ctx->spoon.revStepSizeX = ctx->spoon.revs.data[XY_PARAM_REV_STEP_SIZE_X];
    ctx->spoon.active = 1;
    ctx->spoon.posX = BattleAnimUtil_GetBattlerPos(system, attacker, BATTLE_ANIM_POSITION_MON_X);
    ctx->spoon.posY = BattleAnimUtil_GetBattlerPos(system, attacker, BATTLE_ANIM_POSITION_MON_Y);

    ManagedSprite_SetPositionXY(ctx->spoon.sprite, ctx->spoon.posX, ctx->spoon.posY);
    ManagedSprite_SetPriority(ctx->spoon.sprite, 100);
    ManagedSprite_SetExplicitPriority(ctx->spoon.sprite, 1);

    template = BattleAnimSystem_GetLastSpriteTemplate(ctx->battleAnimSys);
    template.x = ctx->spoon.posX;
    template.y = ctx->spoon.posY;

    for (i = 0; i < KINESIS_EXTRA_SPOON_COUNT; i++) {
        KinesisSpoon_CopyFrom(&ctx->extraSpoons[i], ctx->spriteSys, ctx->spriteMan, &template, &ctx->spoon);
    }

    ctx->spoonAlpha = 0;

    BattleAnimUtil_SetSpriteBgBlending(ctx->battleAnimSys, KINESIS_SPRITE_SPOON_START_ALPHA, KINESIS_SPRITE_BG_START_ALPHA);
    ManagedSprite_SetExplicitOamMode(ctx->spoon.sprite, GX_OAM_MODE_XLU);

    for (i = 0; i < KINESIS_EXTRA_SPOON_COUNT; i++) {
        ManagedSprite_SetExplicitOamMode(ctx->extraSpoons[i].sprite, GX_OAM_MODE_XLU);
    }

    BattleAnimSystem_StartAnimTask(ctx->battleAnimSys, BattleAnimTask_KinesisSprite, ctx);
}

void ConfusionContext_Apply(ConfusionContext *ctx)
{
    PokemonSprite_SetAttribute(ctx->defenderSprite, MON_SPRITE_X_CENTER, ctx->defenderX + ctx->shake.x);
    PokemonSprite_SetAttribute(ctx->defenderSprite, MON_SPRITE_Y_CENTER, ctx->defenderY + ctx->shake.y);
    ManagedSprite_SetPositionXY(ctx->monSprite, ctx->defenderX + ctx->shake.x, ctx->defenderY + ctx->shake.y - ctx->defenderShadowHeight);

    f32 x, y;
    ScaleLerpContext_GetAffineScale(&ctx->scale, &x, &y);
    x += ctx->jitterDir * CONFUSION_SCALE_X_JITTER;
    ManagedSprite_SetAffineScale(ctx->monSprite, x, y);

    ctx->jitterDir *= -1;
}

void BattleAnimTask_Confusion(SysTask *task, void *param)
{
    ConfusionContext *ctx = param;
    BOOL active;

    switch (ctx->state) {
    case CONFUSION_STATE_GROW:
        ShakeContext_Update(&ctx->shake);
        active = ScaleLerpContext_UpdateXY(&ctx->scale);

        ConfusionContext_Apply(ctx);

        if (active == FALSE) {
            ScaleLerpContext_InitXY(
                &ctx->scale,
                CONFUSION_SCALE_X,
                CONFUSION_BASE_SCALE_X,
                CONFUSION_SCALE_Y,
                CONFUSION_BASE_SCALE_Y,
                CONFUSION_REFERENCE_SCALE,
                CONFUSION_SCALE_BACK_FRAMES);
            ctx->state++;
        }
        break;
    case CONFUSION_STATE_SHRINK:
        ShakeContext_Update(&ctx->shake);
        active = ScaleLerpContext_UpdateXY(&ctx->scale);

        ConfusionContext_Apply(ctx);

        if (active == FALSE) {
            PokemonSprite_SetAttribute(ctx->defenderSprite, MON_SPRITE_X_CENTER, ctx->defenderX);
            PokemonSprite_SetAttribute(ctx->defenderSprite, MON_SPRITE_Y_CENTER, ctx->defenderY);
            ctx->state++;
        }
        break;
    case CONFUSION_STATE_CLEANUP:
        BattleAnimSystem_EndAnimTask(ctx->battleAnimSys, task);
        Heap_Free(ctx);
        return;
    }

    SpriteSystem_DrawSprites(ctx->pokemonSpriteManager);
}

void BattleAnimScriptFunc_Confusion(BattleAnimSystem *system)
{
    ConfusionContext *ctx = Heap_Alloc(BattleAnimSystem_GetHeapID(system), sizeof(ConfusionContext));

    ctx->battleAnimSys = system;
    ctx->pokemonSpriteManager = BattleAnimSystem_GetPokemonSpriteManager(ctx->battleAnimSys);
    ctx->state = 0;
    ctx->unused = 0;
    ctx->defenderSprite = BattleAnimSystem_GetBattlerSprite(ctx->battleAnimSys, BattleAnimSystem_GetDefender(ctx->battleAnimSys));
    ctx->defenderX = PokemonSprite_GetAttribute(ctx->defenderSprite, MON_SPRITE_X_CENTER);
    ctx->defenderY = PokemonSprite_GetAttribute(ctx->defenderSprite, MON_SPRITE_Y_CENTER);
    ctx->defenderShadowHeight = PokemonSprite_GetAttribute(ctx->defenderSprite, MON_SPRITE_SHADOW_HEIGHT);

    ShakeContext_Init(
        &ctx->shake,
        CONFUSION_SHAKE_EXTENT_X,
        CONFUSION_SHAKE_EXTENT_Y,
        CONFUSION_SHAKE_INTERVAL,
        CONFUSION_SHAKE_CYCLES);
    ctx->monSprite = BattleAnimSystem_GetPokemonSprite(ctx->battleAnimSys, BATTLE_ANIM_MON_SPRITE_0);

    ManagedSprite_SetExplicitOamMode(ctx->monSprite, GX_OAM_MODE_XLU);
    ManagedSprite_SetAffineOverwriteMode(ctx->monSprite, AFFINE_OVERWRITE_MODE_DOUBLE);
    ManagedSprite_SetPriority(ctx->monSprite, CONFUSION_SPRITE_PRIORITY);
    ManagedSprite_SetExplicitPriority(ctx->monSprite, CONFUSION_SPRITE_EXP_PRIORITY);

    ScaleLerpContext_InitXY(
        &ctx->scale,
        CONFUSION_BASE_SCALE_X,
        CONFUSION_SCALE_X,
        CONFUSION_BASE_SCALE_Y,
        CONFUSION_SCALE_Y,
        CONFUSION_REFERENCE_SCALE,
        CONFUSION_SCALE_FRAMES);

    ctx->jitterDir = 1;

    BattleAnimUtil_SetSpriteBgBlending(ctx->battleAnimSys, CONFUSION_BLEND_A, CONFUSION_BLEND_B);
    BattleAnimSystem_StartAnimTask(ctx->battleAnimSys, BattleAnimTask_Confusion, ctx);
}

void AcidArmorContext_ClearBuffer(AcidArmorContext *ctx, void *buffer)
{
    u32 value = ((-ctx->attackerY & BG_OFFSET_Y_MASK) << BG_OFFSET_Y_SHIFT) | (-ctx->attackerX & BG_OFFSET_X_MASK);
    MI_CpuFill32(buffer, value, sizeof(u32) * HW_LCD_HEIGHT);
}

BOOL AcidArmorContext_UpdateBgScroll(AcidArmorContext *ctx)
{
    u32 *writeBuffer = BgScrollContext_GetWriteBuffer(ctx->bgScroll);
    AcidArmorContext_ClearBuffer(ctx, writeBuffer);

    BOOL active = PosLerpContext_Update(&ctx->pos);

    for (int y = ctx->scrollStartY; y <= ctx->scrollEndY; y++) {
        s16 xOff = writeBuffer[y] & BG_OFFSET_X_MASK;
        s16 yOff = writeBuffer[y] >> BG_OFFSET_Y_SHIFT;

        yOff -= ((ctx->scrollEndY - y) * ctx->pos.y) / 100;
        xOff -= ((ctx->scrollStartY + MON_SPRITE_FRAME_HEIGHT / 2 - y) * ctx->pos.x) / 100;

        int prevY = y - 1;
        if (prevY < 0) {
            prevY += HW_LCD_HEIGHT;
        }

        writeBuffer[prevY] = BattleAnimUtil_MakeBgOffsetValue(xOff, yOff);
    }

    return active;
}

void BattleAnimTask_AcidArmor(SysTask *task, void *param)
{
    AcidArmorContext *ctx = param;

    switch (ctx->state) {
    case ACID_ARMOR_STATE_SCROLL:
        if (AcidArmorContext_UpdateBgScroll(ctx) == FALSE) {
            ctx->state++;
            BattleAnimUtil_SetEffectBaseBgBlending(ctx->battleAnimSys, ACID_ARMOR_ALPHA_BASE_START, ACID_ARMOR_ALPHA_EFFECT_START);
            AlphaFadeContext_Init(
                &ctx->alphaFade,
                ACID_ARMOR_ALPHA_BASE_START,
                ACID_ARMOR_ALPHA_BASE_END,
                ACID_ARMOR_ALPHA_EFFECT_START,
                ACID_ARMOR_ALPHA_EFFECT_END,
                ACID_ARMOR_ALPHA_FADE_FRAMES);
        }
        break;
    case ACID_ARMOR_STATE_FADE:
        AcidArmorContext_UpdateBgScroll(ctx);

        if (AlphaFadeContext_IsDone(&ctx->alphaFade)) {
            ctx->state++;

            BgScrollContext_Stop(ctx->bgScroll);
            ctx->delay = 0;
        }
        break;
    case ACID_ARMOR_STATE_WAIT:
        Bg_SetOffset(BattleAnimSystem_GetBgConfig(ctx->battleAnimSys), BATTLE_BG_BASE, BG_OFFSET_UPDATE_SET_X, -ctx->attackerX);
        Bg_SetOffset(BattleAnimSystem_GetBgConfig(ctx->battleAnimSys), BATTLE_BG_BASE, BG_OFFSET_UPDATE_SET_Y, -ctx->attackerY);

        ctx->delay++;

        if (ctx->delay > ACID_ARMOR_ALPHA_FADE_DELAY) {
            AlphaFadeContext_Init(
                &ctx->alphaFade,
                ACID_ARMOR_ALPHA_BASE_END,
                ACID_ARMOR_ALPHA_BASE_START,
                ACID_ARMOR_ALPHA_EFFECT_END,
                ACID_ARMOR_ALPHA_EFFECT_START,
                ACID_ARMOR_ALPHA_FADE_FRAMES);
            ctx->state++;
        }
        break;
    case ACID_ARMOR_STATE_FADE_BACK:
        if (AlphaFadeContext_IsDone(&ctx->alphaFade)) {
            PokemonSprite_SetAttribute(ctx->attackerSprite, MON_SPRITE_HIDE, FALSE);
            ctx->state++;
        }
        break;
    case ACID_ARMOR_STATE_CLEANUP:
        BgScrollContext_Free(ctx->bgScroll);

        Bg_SetPriority(
            BattleAnimSystem_GetBgLayer(ctx->battleAnimSys, BATTLE_ANIM_BG_BASE),
            BattleAnimSystem_GetBgPriority(ctx->battleAnimSys, BATTLE_ANIM_BG_BASE));
        Bg_SetPriority(BG_LAYER_MAIN_0, BattleAnimSystem_GetPokemonSpritePriority(ctx->battleAnimSys));

        Bg_ClearTilesRange(
            BattleAnimSystem_GetBgLayer(ctx->battleAnimSys, BATTLE_ANIM_BG_BASE),
            0x4000,
            0,
            BattleAnimSystem_GetHeapID(ctx->battleAnimSys));

        Bg_ClearTilemap(
            BattleAnimSystem_GetBgConfig(ctx->battleAnimSys),
            BattleAnimSystem_GetBgLayer(ctx->battleAnimSys, BATTLE_ANIM_BG_BASE));

        BattleAnimSystem_EndAnimTask(ctx->battleAnimSys, task);
        Heap_Free(ctx);
        break;
    default:
        break;
    }
}

void BattleAnimScriptFunc_AcidArmor(BattleAnimSystem *system)
{
    AcidArmorContext *ctx = Heap_Alloc(BattleAnimSystem_GetHeapID(system), sizeof(AcidArmorContext));
    memset(ctx, 0, sizeof(AcidArmorContext));

    ctx->battleAnimSys = system;

    SysTask *task = BattleAnimSystem_StartAnimTask(ctx->battleAnimSys, BattleAnimTask_AcidArmor, ctx);

    ctx->attackerSprite = BattleAnimSystem_GetBattlerSprite(ctx->battleAnimSys, BattleAnimSystem_GetAttacker(ctx->battleAnimSys));
    ctx->attackerX = PokemonSprite_GetAttribute(ctx->attackerSprite, MON_SPRITE_X_CENTER);
    ctx->attackerY = PokemonSprite_GetAttribute(ctx->attackerSprite, MON_SPRITE_Y_CENTER);
    ctx->attackerY -= PokemonSprite_GetAttribute(ctx->attackerSprite, MON_SPRITE_SHADOW_HEIGHT);

    // Adjust coordinates to the top-left corner of the sprite
    ctx->attackerX -= MON_SPRITE_FRAME_WIDTH / 2;
    ctx->attackerY -= MON_SPRITE_FRAME_HEIGHT / 2;

    PokemonSprite_SetAttribute(ctx->attackerSprite, MON_SPRITE_HIDE, TRUE);

    int dir = BattleAnimUtil_GetTransformDirectionX(ctx->battleAnimSys, BattleAnimSystem_GetAttacker(ctx->battleAnimSys));

    ctx->scrollStartY = ctx->attackerY - ACID_ARMOR_SCROLL_CORRECTION;
    ctx->scrollEndY = ctx->attackerY + MON_SPRITE_FRAME_HEIGHT + ACID_ARMOR_SCROLL_CORRECTION;

    if (ctx->scrollStartY < 0) {
        ctx->scrollStartY = 0;
    }

    if (ctx->scrollEndY > HW_LCD_HEIGHT) {
        ctx->scrollEndY = HW_LCD_HEIGHT;
    }

    ctx->bgScroll = BgScrollContext_New(
        ctx->scrollStartY,
        ctx->scrollEndY,
        ACID_ARMOR_SCROLL_ANGLE_INCREMENT,
        ACID_ARMOR_SCROLL_AMPLITUDE * dir,
        ACID_ARMOR_SCROLL_SPEED,
        BattleAnimSystem_GetBgID(system, BATTLE_ANIM_BG_BASE),
        SysTask_GetPriority(task) + 1,
        BattleAnimUtil_MakeBgOffsetValue(ctx->attackerX, ctx->attackerY),
        BattleAnimSystem_GetHeapID(system));

    PosLerpContext_Init(&ctx->pos, 0, ACID_ARMOR_MOVE_X, 0, ACID_ARMOR_MOVE_Y, ACID_ARMOR_MOVE_FRAMES);
    ctx->pos.data[XY_PARAM_STEP_SIZE_X] *= dir;

    int battlerType = BattleAnimUtil_GetBattlerType(ctx->battleAnimSys, BattleAnimSystem_GetAttacker(system));
    if (battlerType == BATTLER_TYPE_ENEMY_SIDE_SLOT_1 || battlerType == BATTLER_TYPE_PLAYER_SIDE_SLOT_2) {
        Bg_SetPriority(
            BattleAnimSystem_GetBgLayer(ctx->battleAnimSys, BATTLE_ANIM_BG_BASE),
            BattleAnimSystem_GetPokemonSpritePriority(ctx->battleAnimSys));
        Bg_SetPriority(BATTLE_BG_3D, BattleAnimSystem_GetPokemonSpritePriority(ctx->battleAnimSys) + 1);
    }

    BattleAnimTask_AcidArmor(task, ctx);
}

void BattleAnimTask_NightShadeAttacker(SysTask *task, void *param)
{
    NightShaderAttackerContext *ctx = param;
    BOOL active;
    f32 scaleX, scaleY;

    switch (ctx->state) {
    case NIGHT_SHADE_ATTACKER_STATE_FADE_IN:
        active = ValueLerpContext_UpdateFX32(&ctx->alpha);
        G2_ChangeBlendAlpha(ctx->alpha.value, NIGHT_SHADE_ATTACKER_SPRITE_MAX_ALPHA - ctx->alpha.value);

        if (active == FALSE) {
            ctx->state++;
            ctx->delay = 0;
        }
        break;
    case NIGHT_SHADE_ATTACKER_STATE_DELAY:
        ctx->delay++;
        if (ctx->delay > NIGHT_SHADE_ATTACKER_SCALE_DELAY) {
            ctx->state++;
        }
        break;
    case NIGHT_SHADE_ATTACKER_STATE_GROW:
        active = ScaleLerpContext_Update(&ctx->scale);
        ScaleLerpContext_GetAffineScale(&ctx->scale, &scaleX, &scaleY);

        if (ctx->isContest == TRUE) {
            scaleX = -scaleX;
        }

        ManagedSprite_SetAffineScale(ctx->xluSprite, scaleX, scaleY);

        if (active == FALSE) {
            ManagedSprite_SetDrawFlag(ctx->xluSprite, FALSE);
            ctx->state++;
        }
        break;
    case NIGHT_SHADE_ATTACKER_STATE_CLEANUP:
        BattleAnimSystem_EndAnimTask(ctx->battleAnimSys, task);
        Heap_Free(ctx);
        return;
    }

    SpriteSystem_DrawSprites(ctx->pokemonSpriteManager);
}

void BattleAnimTask_NightShadeDefender(SysTask *task, void *param);

void BattleAnimScriptFunc_NightShadeAttacker(BattleAnimSystem *system);

void BattleAnimScriptFunc_NightShadeDefender(BattleAnimSystem *system);

BOOL SpiteContext_UpdateFade(SpiteContext *ctx);

void BattleAnimTask_Spite(SysTask *task, void *param);

void BattleAnimScriptFunc_Spite(BattleAnimSystem *system);

void BattleAnimTask_MetronomeSprite(SysTask *task, void *param);

void BattleAnimSpriteFunc_Metronome(BattleAnimSystem *system, SpriteSystem *spriteSys, SpriteManager *spriteMan, ManagedSprite *sprite);

void ConstrictVine_Init(ConstrictVine *vine, ManagedSprite *sprite, s16 x, s16 y, BOOL flip);

void ConstrictVine_Free(ConstrictVine *vine);

void ConstrictVine_Enable(ConstrictVine *vine);

BOOL ConstrictVine_Update(ConstrictVine *vine);

void BattleAnimTask_ConstrictSprite(SysTask *task, void *param);

void BattleAnimSpriteFunc_Constrict(BattleAnimSystem *system, SpriteSystem *spriteSys, SpriteManager *spriteMan, ManagedSprite *sprite);

void BattleAnimTask_BonemerangSprite(SysTask *task, void *param);

void BattleAnimSpriteFunc_Bonemerang(BattleAnimSystem *system, SpriteSystem *spriteSys, SpriteManager *spriteMan, ManagedSprite *sprite);

void BattleAnimTask_FaintAttack(SysTask *task, void *param);

void BattleAnimScriptFunc_FaintAttack(BattleAnimSystem *system);

BOOL ScaryFaceSprite_UpdateAttackerScale(ScaryFaceSpriteContext *ctx);

// Grows the overlay sprite while sliding it into place, then fades it out.
BOOL ScaryFaceSprite_UpdateFace(ScaryFaceSpriteContext *ctx);

void BattleAnimTask_ScaryFaceSprite(SysTask *task, void *param);

void BattleAnimSpriteFunc_ScaryFace(BattleAnimSystem *system, SpriteSystem *spriteSys, SpriteManager *spriteMan, ManagedSprite *sprite);

// Sets up the offset lerp for the current path segment, doing a zig-zag over the defender.
void ForesightSprite_InitMoveSegment(ForesightSpriteContext *ctx);

void BattleAnimTask_ForesightSprite(SysTask *task, void *param);

void BattleAnimSpriteFunc_Foresight(BattleAnimSystem *system, SpriteSystem *spriteSys, SpriteManager *spriteMan, ManagedSprite *sprite);

// Sets up the offset lerp for the current path segment, tracing the reticle in toward the target.
void LockOnSprite_InitMoveSegment(LockOnSpriteContext *ctx);

void BattleAnimTask_LockOnSprite(SysTask *task, void *param);

void BattleAnimSpriteFunc_LockOn(BattleAnimSystem *system, SpriteSystem *spriteSys, SpriteManager *spriteMan, ManagedSprite *sprite);

void PlayfulHopsContext_InitTilt(PlayfulHopsContext *ctx, BOOL flip);

BOOL PlayfulHopsContext_UpdateHop(PlayfulHopsContext *ctx);

void BattleAnimTask_PlayfulHops(SysTask *task, void *param);

void BattleAnimScriptFunc_PlayfulHops(BattleAnimSystem *system);

BOOL SwaggerContext_UpdateScale(SwaggerContext *ctx);

void BattleAnimTask_Swagger(SysTask *task, void *param);

void BattleAnimScriptFunc_Swagger(BattleAnimSystem *system);

void MeanLookSprite_InitPulse(MeanLookSpriteContext *ctx);

BOOL MeanLookSprite_UpdatePulse(MeanLookSpriteContext *ctx);

BOOL MeanLookSprite_UpdatePulses(MeanLookSpriteContext *ctx);

void BattleAnimTask_MeanLookSprite(SysTask *task, void *param);

void BattleAnimSpriteFunc_MeanLook(BattleAnimSystem *system, SpriteSystem *spriteSys, SpriteManager *spriteMan, ManagedSprite *sprite);

void ReturnContext_InitMovement(ReturnContext *ctx);

void BattleAnimTask_Return(SysTask *task, void *param);

void BattleAnimScriptFunc_Return(BattleAnimSystem *system);

void BattleAnimTask_VitalThrow(SysTask *task, void *param);

void BattleAnimScriptFunc_VitalThrow(BattleAnimSystem *system);

void TormentSprite_InitAttackerScale(TormentSpriteContext *ctx);

BOOL TormentSprite_UpdateAttackerScale(TormentSpriteContext *ctx);

void TormentSprite_InitSpeechBubble(ManagedSprite *sprite, int *outState, fx32 animSpeed);

BOOL TormentSprite_UpdateSpeechBubble(ManagedSprite *speechBubble, int *state);

void BattleAnimTask_TormentSprite(SysTask *task, void *param);

void BattleAnimSpriteFunc_Torment(BattleAnimSystem *system, SpriteSystem *spriteSys, SpriteManager *spriteMan, ManagedSprite *sprite);

void BattleAnimTask_BatonPassSprite(SysTask *task, void *param);

void BattleAnimSpriteFunc_BatonPass(BattleAnimSystem *system, SpriteSystem *spriteSys, SpriteManager *spriteMan, ManagedSprite *sprite);

extern const u16 sMementoPartnerVisibilities[];

void MementoContext_BlendSprite(MementoContext *ctx, ManagedSprite *sprite);

void MementoContext_InitAttacker(MementoContext *ctx);

BOOL MementoContext_UpdateAttacker(MementoContext *ctx);

void MementoContext_InitDefender(MementoContext *ctx);

BOOL MementoContext_UpdateDefender(MementoContext *ctx);

void BattleAnimTask_Memento(SysTask *task, void *param);

void BattleAnimScriptFunc_Memento(BattleAnimSystem *system);

void UnusedSprite_InitScaleAndAfterImage(UnusedSpriteContext *ctx);

void UnusedSprite_InitScaleAndAfterImage2(UnusedSpriteContext *ctx);

void BattleAnimTask_UnusedSprite(SysTask *param0, void *param);

void BattleAnimSpriteFunc_Unused(BattleAnimSystem *system, SpriteSystem *spriteSys, SpriteManager *spriteMan, ManagedSprite *sprite);

void GrudgeSprite_InitRevolutions(GrudgeSpriteContext *ctx, int dir);

void GrudgeSprite_UpdateRevolutions(GrudgeSpriteContext *ctx);

void BattleAnimTask_GrudgeSprite(SysTask *task, void *param);

void BattleAnimSpriteFunc_Grudge(BattleAnimSystem *system, SpriteSystem *spriteSys, SpriteManager *spriteMan, ManagedSprite *sprite);

void GrassWhistleSprite_InitNote(ManagedSprite *sprite, XYTransformContext *pos, int dirX, int dirY);

BOOL GrassWhistleSprite_UpdateNote(ManagedSprite *sprite, XYTransformContext *pos);

BOOL GrassWhistleSprite_Update(GrassWhistleSpriteContext *ctx);

void BattleAnimTask_GrassWhistleSprite(SysTask *task, void *param);

void BattleAnimSpriteFunc_GrassWhistle(BattleAnimSystem *system, SpriteSystem *spriteSys, SpriteManager *spriteMan, ManagedSprite *sprite);

void ExtrasensoryContext_SetParameters(ExtrasensoryContext *ctx);

void ExtrasensoryContext_UpdateScroll(ExtrasensoryContext *ctx);

void BattleAnimTask_Extrasensory(SysTask *task, void *param);

void BattleAnimScriptFunc_Extrasensory(BattleAnimSystem *system);

void BattleAnimTask_FakeOutCurtain(SysTask *task, void *param);

void BattleAnimScriptFunc_FakeOutCurtain(BattleAnimSystem *system);

void BattleAnimTask_FakeOutSprite(SysTask *task, void *param);

void BattleAnimSpriteFunc_FakeOut(BattleAnimSystem *system, SpriteSystem *spriteSys, SpriteManager *spriteMan, ManagedSprite *sprite);

void BattleAnimTask_FakeOut(SysTask *task, void *param);

void BattleAnimScriptFunc_FakeOut(BattleAnimSystem *system);

void BattleAnimTask_Megahorn(SysTask *task, void *param);

void BattleAnimScriptFunc_Megahorn(BattleAnimSystem *system);

void BattleAnimTask_MegahornAttacker(SysTask *task, void *param);

void BattleAnimScriptFunc_MegahornAttacker(BattleAnimSystem *system);

void BattleAnimTask_MegahornDefender(SysTask *task, void *param);

void BattleAnimScriptFunc_MegahornDefender(BattleAnimSystem *system);
