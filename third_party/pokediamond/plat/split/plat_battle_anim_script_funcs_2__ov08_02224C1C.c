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

void BattleAnimTask_QuickAttack(SysTask *task, void *param);

void BattleAnimScriptFunc_QuickAttack(BattleAnimSystem *system);

void BattleAnimTask_DrillPeck(SysTask *task, void *param);

void BattleAnimScriptFunc_DrillPeck(BattleAnimSystem *system);

void KinesisSpoon_CopyFrom(KinesisSpoon *spoon, SpriteSystem *spriteSys, SpriteManager *spriteMan, const SpriteTemplate *template, const KinesisSpoon *source);

void KinesisSpoon_FreeSprite(KinesisSpoon *spoon);

void KinesisSpoon_SetDrawFlag(KinesisSpoon *spoon, BOOL draw);

BOOL KinesisSpoon_Update(KinesisSpoon *spoon);

void BattleAnimTask_KinesisSprite(SysTask *task, void *param);

void BattleAnimSpriteFunc_Kinesis(BattleAnimSystem *system, SpriteSystem *spriteSys, SpriteManager *spriteMan, ManagedSprite *sprite);

void ConfusionContext_Apply(ConfusionContext *ctx);

void BattleAnimTask_Confusion(SysTask *task, void *param);

void BattleAnimScriptFunc_Confusion(BattleAnimSystem *system);

void AcidArmorContext_ClearBuffer(AcidArmorContext *ctx, void *buffer);

BOOL AcidArmorContext_UpdateBgScroll(AcidArmorContext *ctx);

void BattleAnimTask_AcidArmor(SysTask *task, void *param);

void BattleAnimScriptFunc_AcidArmor(BattleAnimSystem *system);

void BattleAnimTask_NightShadeAttacker(SysTask *task, void *param);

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

void BattleAnimSpriteFunc_Torment(BattleAnimSystem *system, SpriteSystem *spriteSys, SpriteManager *spriteMan, ManagedSprite *sprite)
{
    SpriteTemplate template;

    TormentSpriteContext *ctx = BattleAnimUtil_Alloc(system, sizeof(TormentSpriteContext));

    ctx->battleAnimSys = system;
    ctx->spriteSys = spriteSys;
    ctx->spriteMan = spriteMan;
    ctx->attackerSprite = BattleAnimSystem_GetBattlerSprite(ctx->battleAnimSys, BattleAnimSystem_GetAttacker(ctx->battleAnimSys));

    s16 attackerX = PokemonSprite_GetAttribute(ctx->attackerSprite, MON_SPRITE_X_CENTER);
    s16 attackerY = PokemonSprite_GetAttribute(ctx->attackerSprite, MON_SPRITE_Y_CENTER);

    ctx->attackerY = attackerY;
    ctx->attackerOffset = BattleAnimSystem_GetBattlerSpriteOffset(ctx->battleAnimSys, BattleAnimSystem_GetAttacker(ctx->battleAnimSys));

    template = BattleAnimSystem_GetLastSpriteTemplate(ctx->battleAnimSys);

    for (int i = 0; i < TORMENT_SPEECH_BUBBLE_COUNT; i++) {
        if (i == 0) {
            ctx->speechBubbleSprites[i] = sprite;
        } else {
            ctx->speechBubbleSprites[i] = SpriteSystem_NewSprite(spriteSys, spriteMan, &template);
        }

        ManagedSprite_SetDrawFlag(ctx->speechBubbleSprites[i], FALSE);

        s16 offsetX = FX_Mul(FX_CosIdx((DEG_TO_IDX(90) / (TORMENT_SPEECH_BUBBLE_COUNT / 2)) * (i / 2)), FX32_CONST(48)) >> FX32_SHIFT;
        s16 offsetY = FX_Mul(FX_SinIdx((DEG_TO_IDX(90) / (TORMENT_SPEECH_BUBBLE_COUNT / 2)) * (i / 2)), FX32_CONST(48)) >> FX32_SHIFT;

        if ((i % 2) == 0) {
            offsetX = attackerX + offsetX;
            ManagedSprite_SetFlipMode(ctx->speechBubbleSprites[i], TRUE);
        } else {
            offsetX = attackerX - offsetX;
        }

        offsetY = attackerY - offsetY;
        ManagedSprite_SetPositionXY(ctx->speechBubbleSprites[i], offsetX, offsetY);

        if (i < 2) {
            ctx->speechBubbleEndDelays[i] = TORMENT_SPRITE_INBETWEEN_DELAY;
        } else {
            ctx->speechBubbleEndDelays[i] = 0;
        }
    }

    BattleAnimSystem_StartAnimTask(ctx->battleAnimSys, BattleAnimTask_TormentSprite, ctx);
}

void BattleAnimTask_BatonPassSprite(SysTask *task, void *param)
{
    BatonPassSpriteContext *ctx = param;

    switch (ctx->state) {
    case BATON_PASS_SPRITE_STATE_INIT:
        ManagedSprite_SetAnimateFlag(ctx->ballSprite, TRUE);
        ctx->state++;
        break;
    case BATON_PASS_SPRITE_STATE_ANIMATE_BALL:
        if (ManagedSprite_IsAnimated(ctx->ballSprite) == FALSE) {
            ManagedSprite_SetAnimateFlag(ctx->ballSprite, FALSE);
            ctx->state++;
            ScaleLerpContext_Init(
                &ctx->attackerScale,
                BATON_PASS_SPRITE_ATTACKER_BASE_SCALE,
                BATON_PASS_SPRITE_ATTACKER_BASE_SCALE,
                BATON_PASS_SPRITE_ATTACKER_END_SCALE,
                BATON_PASS_SPRITE_ANIM_FRAMES);
            int cx = PokemonSprite_GetAttribute(ctx->attackerSprite, MON_SPRITE_X_CENTER);
            int cy = PokemonSprite_GetAttribute(ctx->attackerSprite, MON_SPRITE_Y_CENTER);
            PosLerpContext_Init(
                &ctx->attackerPos,
                cx,
                ctx->attackerX,
                cy,
                ctx->attackerY,
                BATON_PASS_SPRITE_ANIM_FRAMES);
        }
        break;
    case BATON_PASS_SPRITE_STATE_ANIMATE_ATTACKER:
        PosLerpContext_UpdateAndApplyToMon(&ctx->attackerPos, ctx->attackerSprite);

        if (ScaleLerpContext_UpdateAndApplyToMon(&ctx->attackerScale, ctx->attackerSprite) == FALSE) {
            PokemonSprite_SetAttribute(ctx->attackerSprite, MON_SPRITE_HIDE, TRUE);
            PokemonSprite_SetAttribute(ctx->attackerSprite, MON_SPRITE_SCALE_X, MON_AFFINE_SCALE(1));
            PokemonSprite_SetAttribute(ctx->attackerSprite, MON_SPRITE_SCALE_Y, MON_AFFINE_SCALE(1));
            ManagedSprite_SetAnim(ctx->ballSprite, 1);
            ManagedSprite_SetAnimationSpeed(ctx->ballSprite, FX32_ONE);
            ManagedSprite_SetAnimateFlag(ctx->ballSprite, TRUE);
            ctx->state++;
        }
        break;
    case BATON_PASS_SPRITE_STATE_WAIT_BALL_ANIM:
        if (ManagedSprite_IsAnimated(ctx->ballSprite) == FALSE) {
            ManagedSprite_SetAnimateFlag(ctx->ballSprite, FALSE);
            ctx->state++;

            // Move Pokeball off-screen
            PosLerpContext_Init(
                &ctx->ballPos,
                0,
                0,
                ctx->attackerY,
                0,
                BATON_PASS_SPRITE_ANIM_FRAMES);
        }
        break;
    case BATON_PASS_SPRITE_STATE_MOVE_BALL_OFF_SCREEN:
        if (PosLerpContext_Update(&ctx->ballPos)) {
            ManagedSprite_SetPositionXY(ctx->ballSprite, ctx->attackerX, ctx->ballPos.y);
        } else {
            ctx->state++;
        }
        break;
    case BATON_PASS_SPRITE_STATE_CLEANUP:
        Sprite_DeleteAndFreeResources(ctx->ballSprite);
        BattleAnimSystem_EndAnimTask(ctx->battleAnimSys, task);
        Heap_Free(ctx);
        return;
    }

    SpriteSystem_DrawSprites(ctx->spriteMan);
}

void BattleAnimSpriteFunc_BatonPass(BattleAnimSystem *system, SpriteSystem *spriteSys, SpriteManager *spriteMan, ManagedSprite *sprite)
{
    BatonPassSpriteContext *ctx = BattleAnimUtil_Alloc(system, sizeof(BatonPassSpriteContext));
    ctx->battleAnimSys = system;
    ctx->spriteSys = spriteSys;
    ctx->spriteMan = spriteMan;
    ctx->attackerSprite = BattleAnimSystem_GetBattlerSprite(ctx->battleAnimSys, BattleAnimSystem_GetAttacker(system));

    PokemonSprite_SetAttribute(ctx->attackerSprite, MON_SPRITE_HIDE, FALSE);

    ctx->attackerX = BattleAnimUtil_GetBattlerPos(system, BattleAnimSystem_GetAttacker(system), BATTLE_ANIM_POSITION_MON_X);
    ctx->attackerY = BattleAnimUtil_GetBattlerPos(system, BattleAnimSystem_GetAttacker(system), BATTLE_ANIM_POSITION_MON_Y);
    ctx->ballSprite = sprite;

    ManagedSprite_SetPriority(ctx->ballSprite, 100);
    ManagedSprite_SetExplicitPriority(ctx->ballSprite, 1);
    ManagedSprite_SetPositionXY(ctx->ballSprite, ctx->attackerX, ctx->attackerY);
    BattleAnimSystem_StartAnimTask(ctx->battleAnimSys, BattleAnimTask_BatonPassSprite, ctx);
}

extern const u16 sMementoPartnerVisibilities[];

void MementoContext_BlendSprite(MementoContext *ctx, ManagedSprite *sprite)
{
    int paletteMask = 1 << BattleAnimUtil_GetSpritePalette(sprite);
    PaletteData_BlendMulti(
        ctx->paletteData,
        PLTTBUF_MAIN_OBJ,
        paletteMask,
        MEMENTO_SPRITE_BLEND_FRACTION,
        MEMENTO_SPRITE_BLEND_COLOR);
}

void MementoContext_InitAttacker(MementoContext *ctx)
{
    ScaleLerpContext_InitXY(
        &ctx->scale,
        MEMENTO_REF_SCALE,
        MEMENTO_REF_SCALE,
        MEMENTO_START_SCALE_Y,
        MEMENTO_END_SCALE_Y,
        MEMENTO_REF_SCALE,
        MEMENTO_STRETCH_FRAMES);
    ScaleLerpContext_Init(
        &ctx->scaleX,
        MEMENTO_START_SCALE_X,
        MEMENTO_REF_SCALE,
        MEMENTO_END_SCALE_X,
        MEMENTO_SQUISH_FRAMES);

    ctx->spriteState = MEMENTO_ATTACKER_STATE_STRETCH;
    ctx->spriteDelay = MEMENTO_SQUISH_DELAY;

    int battlerType = BattleAnimUtil_GetBattlerType(ctx->battleAnimSys, BattleAnimSystem_GetAttacker(ctx->battleAnimSys));
    ManagedSprite_SetDrawFlag(ctx->attackerPartnerSprite, sMementoPartnerVisibilities[battlerType]);
    ManagedSprite_SetDrawFlag(ctx->attackerSprite, TRUE);

    f32 scaleX, scaleY;
    ScaleLerpContext_GetAffineScale(&ctx->scale, &scaleX, &scaleY);

    if (ctx->attackerFlipped == TRUE) {
        scaleX = -scaleX;
    }

    ManagedSprite_SetAffineScale(ctx->attackerSprite, scaleX, scaleY);
    MementoContext_BlendSprite(ctx, ctx->attackerSprite);
}

BOOL MementoContext_UpdateAttacker(MementoContext *ctx)
{
    BOOL done = FALSE;
    f32 scaleX, scaleY;

    switch (ctx->spriteState) {
    case MEMENTO_ATTACKER_STATE_STRETCH:
        ScaleLerpContext_UpdateXY(&ctx->scale);
        ScaleLerpContext_GetAffineScale(&ctx->scale, &scaleX, &scaleY);
        if (ctx->attackerFlipped == TRUE) {
            scaleX = -scaleX;
        }

        ManagedSprite_SetAffineScale(ctx->attackerSprite, scaleX, scaleY);
        BattleAnimUtil_SetSpriteAnchoredPosition(
            ctx->attackerSprite,
            ctx->attackerY,
            ctx->attackerHeight,
            ctx->scale.data[XY_PARAM_CUR_Y],
            BATTLE_ANIM_ANCHOR_BOTTOM);

        ctx->spriteDelay--;
        if (ctx->spriteDelay < 0) {
            ctx->spriteState++;

            // Only used here to make sure the Y scale of the sprite doesn't change anymore
            ScaleLerpContext_InitXY(
                &ctx->scale,
                MEMENTO_START_SCALE_X,
                MEMENTO_END_SCALE_X,
                MEMENTO_END_SCALE_Y,
                MEMENTO_END_SCALE_Y,
                MEMENTO_REF_SCALE,
                MEMENTO_SQUISH_FRAMES);
        }
        break;
    case MEMENTO_ATTACKER_STATE_SQUISH:
        ScaleLerpContext_UpdateXY(&ctx->scale);
        if (ScaleLerpContext_Update(&ctx->scaleX)) {
            ctx->scale.x = ctx->scaleX.x;

            ScaleLerpContext_GetAffineScale(&ctx->scale, &scaleX, &scaleY);
            if (ctx->attackerFlipped == TRUE) {
                scaleX = -scaleX;
            }

            ManagedSprite_SetAffineScale(ctx->attackerSprite, scaleX, scaleY);
            BattleAnimUtil_SetSpriteAnchoredPosition(
                ctx->attackerSprite,
                ctx->attackerY,
                ctx->attackerHeight,
                ctx->scale.data[XY_PARAM_CUR_Y],
                BATTLE_ANIM_ANCHOR_BOTTOM);
        } else {
            ctx->spriteState++;

            ManagedSprite_SetDrawFlag(ctx->attackerPartnerSprite, FALSE);
            ManagedSprite_SetDrawFlag(ctx->attackerSprite, FALSE);

            done = TRUE;
        }
        break;
    case MEMENTO_ATTACKER_STATE_FINISH:
        done = TRUE;
        break;
    }

    return done;
}

void MementoContext_InitDefender(MementoContext *ctx)
{
    s16 posX, posY;
    ManagedSprite_GetPositionXY(ctx->defenderSprite, &posX, &posY);

    PosLerpContext_Init(
        &ctx->defenderPos,
        posX,
        posX,
        posY - MEMENTO_DEFENDER_Y_OFFSET,
        posY,
        MEMENTO_DEFENDER_ANIM_FRAMES);
    ScaleLerpContext_InitXY(
        &ctx->scale,
        MEMENTO_DEFENDER_START_SCALE_X,
        MEMENTO_START_SCALE_X,
        MEMENTO_END_SCALE_Y,
        MEMENTO_START_SCALE_Y,
        MEMENTO_REF_SCALE,
        MEMENTO_DEFENDER_ANIM_FRAMES);

    f32 scaleX, scaleY;
    ScaleLerpContext_GetAffineScale(&ctx->scale, &scaleX, &scaleY);
    if (ctx->defenderFlipped == TRUE) {
        scaleX = -scaleX;
    }

    ManagedSprite_SetAffineScale(ctx->defenderSprite, scaleX, scaleY);
    PosLerpContext_UpdateAndApplyToSprite(&ctx->defenderPos, ctx->defenderSprite);

    ctx->spriteState = MEMENTO_DEFENDER_STATE_MOVE;
    ctx->spriteDelay = MEMENTO_DEFENDER_SCALE_DELAY;

    int battlerType = BattleAnimUtil_GetBattlerType(ctx->battleAnimSys, BattleAnimSystem_GetDefender(ctx->battleAnimSys));
    ManagedSprite_SetDrawFlag(ctx->defenderPartnerSprite, sMementoPartnerVisibilities[battlerType]);
    ManagedSprite_SetDrawFlag(ctx->defenderSprite, TRUE);

    MementoContext_BlendSprite(ctx, ctx->defenderSprite);
}

BOOL MementoContext_UpdateDefender(MementoContext *ctx)
{
    f32 scaleX, scaleY;
    BOOL done = FALSE;
    BOOL scaleActive;

    switch (ctx->spriteState) {
    case MEMENTO_DEFENDER_STATE_MOVE:
        ctx->spriteDelay--;
        PosLerpContext_UpdateAndApplyToSprite(&ctx->defenderPos, ctx->defenderSprite);

        if (ctx->spriteDelay < 0) {
            ctx->spriteState++;
        }
        break;
    case MEMENTO_DEFENDER_STATE_SCALE:
        PosLerpContext_UpdateAndApplyToSprite(&ctx->defenderPos, ctx->defenderSprite);

        scaleActive = ScaleLerpContext_UpdateXY(&ctx->scale);

        ScaleLerpContext_GetAffineScale(&ctx->scale, &scaleX, &scaleY);
        if (ctx->defenderFlipped == TRUE) {
            scaleX = -scaleX;
        }

        ManagedSprite_SetAffineScale(ctx->defenderSprite, scaleX, scaleY);

        if (scaleActive == FALSE) {
            ctx->spriteState++;
            done = TRUE;
        }
        break;
    case MEMENTO_DEFENDER_STATE_FINISH:
        done = TRUE;
        break;
    }

    return done;
}

void BattleAnimTask_Memento(SysTask *task, void *param)
{
    MementoContext *ctx = param;

    switch (ctx->state) {
    case MEMENTO_STATE_INIT:
        BattleAnimUtil_SetSpriteBgBlending(
            ctx->battleAnimSys,
            MEMENTO_SPRITE_START_ALPHA,
            MEMENTO_BG_START_ALPHA - MEMENTO_SPRITE_START_ALPHA);
        AlphaFadeContext_Init(
            &ctx->alpha,
            MEMENTO_SPRITE_START_ALPHA,
            MEMENTO_SPRITE_END_ALPHA,
            MEMENTO_BG_START_ALPHA - MEMENTO_SPRITE_START_ALPHA,
            MEMENTO_BG_START_ALPHA - MEMENTO_SPRITE_END_ALPHA,
            MEMENTO_ALPHA_FADE_FRAMES);
        ctx->state++;
        break;
    case MEMENTO_STATE_FADE_AND_INIT_ATTACKER:
        if (AlphaFadeContext_IsDone(&ctx->alpha)) {
            ctx->state++;
            MementoContext_InitAttacker(ctx);
        }
        break;
    case MEMENTO_STATE_UPDATE_ATTACKER:
        if (MementoContext_UpdateAttacker(ctx)) {
            ctx->state++;
            ctx->delay = MEMENTO_DEFENDER_DELAY;
        }
        break;
    case MEMENTO_STATE_INIT_DEFENDER:
        ctx->delay--;

        if (ctx->delay < 0) {
            MementoContext_InitDefender(ctx);
            ctx->state++;
        }
        break;
    case MEMENTO_STATE_UPDATE_DEFENDER:
        if (MementoContext_UpdateDefender(ctx)) {
            ctx->state++;
            AlphaFadeContext_Init(
                &ctx->alpha,
                MEMENTO_SPRITE_END_ALPHA,
                MEMENTO_SPRITE_START_ALPHA,
                MEMENTO_BG_START_ALPHA - MEMENTO_SPRITE_END_ALPHA,
                MEMENTO_BG_START_ALPHA - MEMENTO_SPRITE_START_ALPHA,
                MEMENTO_ALPHA_FADE_FRAMES);
        }
        break;
    case MEMENTO_STATE_FADE:
        if (AlphaFadeContext_IsDone(&ctx->alpha)) {
            ctx->state++;
        }
        break;
    case MEMENTO_STATE_CLEANUP:
        BattleAnimSystem_EndAnimTask(ctx->battleAnimSys, task);
        Heap_Free(ctx);
        break;
    }

    SpriteSystem_DrawSprites(ctx->pokemonSpriteManager);
}

void BattleAnimScriptFunc_Memento(BattleAnimSystem *system)
{
    MementoContext *ctx = BattleAnimUtil_Alloc(system, sizeof(MementoContext));

    ctx->battleAnimSys = system;
    ctx->pokemonSpriteManager = BattleAnimSystem_GetPokemonSpriteManager(ctx->battleAnimSys);
    ctx->paletteData = BattleAnimSystem_GetPaletteData(ctx->battleAnimSys);

    PokemonSprite *attackerSprite = BattleAnimSystem_GetBattlerSprite(ctx->battleAnimSys, BattleAnimSystem_GetAttacker(system));
    s16 attackerX = PokemonSprite_GetAttribute(attackerSprite, MON_SPRITE_X_CENTER);
    s16 attackerY = PokemonSprite_GetAttribute(attackerSprite, MON_SPRITE_Y_CENTER);
    attackerY -= PokemonSprite_GetAttribute(attackerSprite, MON_SPRITE_SHADOW_HEIGHT);

    PokemonSprite *defenderSprite = BattleAnimSystem_GetBattlerSprite(ctx->battleAnimSys, BattleAnimSystem_GetDefender(system));
    s16 defenderX = PokemonSprite_GetAttribute(defenderSprite, MON_SPRITE_X_CENTER);
    s16 defenderY = PokemonSprite_GetAttribute(defenderSprite, MON_SPRITE_Y_CENTER);
    defenderY -= PokemonSprite_GetAttribute(defenderSprite, MON_SPRITE_SHADOW_HEIGHT);

    ctx->attackerY = attackerY;
    ctx->attackerHeight = BattleAnimSystem_GetBattlerSpriteOffset(ctx->battleAnimSys, BattleAnimSystem_GetAttacker(ctx->battleAnimSys));
    ctx->attackerSprite = BattleAnimSystem_GetPokemonSprite(ctx->battleAnimSys, BATTLE_ANIM_MON_SPRITE_0);

    ManagedSprite_SetPriority(ctx->attackerSprite, MEMENTO_SPRITE_PRIORITY);
    ManagedSprite_SetExplicitPriority(ctx->attackerSprite, MEMENTO_SPRITE_EXP_PRIORITY);
    ManagedSprite_SetPositionXY(ctx->attackerSprite, attackerX, attackerY);
    ManagedSprite_SetDrawFlag(ctx->attackerSprite, FALSE);
    ManagedSprite_SetExplicitOamMode(ctx->attackerSprite, GX_OAM_MODE_XLU);
    ManagedSprite_SetAffineOverwriteMode(ctx->attackerSprite, AFFINE_OVERWRITE_MODE_DOUBLE);

    ctx->defenderSprite = BattleAnimSystem_GetPokemonSprite(ctx->battleAnimSys, BATTLE_ANIM_MON_SPRITE_1);

    ManagedSprite_SetPriority(ctx->defenderSprite, MEMENTO_SPRITE_PRIORITY);
    ManagedSprite_SetExplicitPriority(ctx->defenderSprite, MEMENTO_SPRITE_EXP_PRIORITY);
    ManagedSprite_SetPositionXY(ctx->defenderSprite, defenderX, defenderY);
    ManagedSprite_SetDrawFlag(ctx->defenderSprite, FALSE);
    ManagedSprite_SetExplicitOamMode(ctx->defenderSprite, GX_OAM_MODE_XLU);
    ManagedSprite_SetAffineOverwriteMode(ctx->defenderSprite, AFFINE_OVERWRITE_MODE_DOUBLE);
    ManagedSprite_SetAffineTranslation(ctx->defenderSprite, 0, MON_SPRITE_FRAME_HEIGHT / 2);

    ctx->attackerFlipped = BattleAnimSystem_ShouldBattlerSpriteBeFlipped(ctx->battleAnimSys, BATTLER_ROLE_ATTACKER);
    ctx->defenderFlipped = BattleAnimSystem_ShouldBattlerSpriteBeFlipped(ctx->battleAnimSys, BATTLER_ROLE_DEFENDER);
    ctx->attackerPartnerSprite = BattleAnimSystem_GetPokemonSprite(ctx->battleAnimSys, BATTLE_ANIM_MON_SPRITE_2);
    ctx->defenderPartnerSprite = BattleAnimSystem_GetPokemonSprite(ctx->battleAnimSys, BATTLE_ANIM_MON_SPRITE_3);

    ManagedSprite_SetDrawFlag(ctx->attackerPartnerSprite, FALSE);
    ManagedSprite_SetDrawFlag(ctx->defenderPartnerSprite, FALSE);

    BattleAnimSystem_StartAnimTask(ctx->battleAnimSys, BattleAnimTask_Memento, ctx);
}

void UnusedSprite_InitScaleAndAfterImage(UnusedSpriteContext *ctx)
{
    ScaleLerpContext_Init(&ctx->scale, 25, 10, 10, 10);
    Afterimage_Init(
        &ctx->afterImage,
        &ctx->scale,
        ScaleLerpContext_Update,
        ctx->defenderX,
        ctx->defenderY,
        9,
        3,
        1,
        ctx->sprites[2],
        ctx->sprites[1],
        ctx->sprites[0],
        NULL);
}

void UnusedSprite_InitScaleAndAfterImage2(UnusedSpriteContext *ctx)
{
    ScaleLerpContext_Init(&ctx->scale, 10, 10, 25, 6);
    Afterimage_Init(
        &ctx->afterImage,
        &ctx->scale,
        ScaleLerpContext_Update,
        ctx->defenderX,
        ctx->defenderY,
        5,
        3,
        1,
        ctx->sprites[0],
        ctx->sprites[1],
        ctx->sprites[2],
        NULL);
    ManagedSprite_SetDrawFlag(ctx->sprites[0], TRUE);
}

void BattleAnimTask_UnusedSprite(SysTask *param0, void *param)
{
    UnusedSpriteContext *ctx = param;

    switch (ctx->state) {
    case 0:
        UnusedSprite_InitScaleAndAfterImage(ctx);
        ctx->state++;
        break;
    case 1:
        if (Afterimage_Update(&ctx->afterImage) == FALSE) {
            ManagedSprite_SetDrawFlag(ctx->sprites[0], TRUE);
            ctx->state++;
            ShakeContext_Init(&ctx->shake, 4, 0, 1, 6);
        }
        break;
    case 2:
        if (ShakeContext_UpdateAndApplyToMon(&ctx->shake, ctx->defenderX, ctx->defenderY, ctx->defenderSprite) == FALSE) {
            ctx->state++;
            UnusedSprite_InitScaleAndAfterImage2(ctx);
        }
        break;
    case 3:
        if (Afterimage_Update(&ctx->afterImage) == FALSE) {
            ctx->state++;
        }
        break;
    case 4:
        for (int i = 0; i < UNUSED_SPRITE_COUNT; i++) {
            Sprite_DeleteAndFreeResources(ctx->sprites[i]);
        }

        Heap_Free(ctx);
        BattleAnimSystem_EndAnimTask(ctx->battleAnimSys, param0);
        return;
    }

    SpriteSystem_DrawSprites(ctx->spriteMan);
}

void BattleAnimSpriteFunc_Unused(BattleAnimSystem *system, SpriteSystem *spriteSys, SpriteManager *spriteMan, ManagedSprite *sprite)
{
    SpriteTemplate template;

    UnusedSpriteContext *ctx = BattleAnimUtil_Alloc(system, sizeof(UnusedSpriteContext));

    ctx->battleAnimSys = system;
    ctx->spriteSys = spriteSys;
    ctx->spriteMan = spriteMan;
    ctx->defenderSprite = BattleAnimSystem_GetBattlerSprite(ctx->battleAnimSys, BattleAnimSystem_GetDefender(system));
    ctx->defenderX = PokemonSprite_GetAttribute(ctx->defenderSprite, MON_SPRITE_X_CENTER);
    ctx->defenderY = PokemonSprite_GetAttribute(ctx->defenderSprite, MON_SPRITE_Y_CENTER);
    ctx->defenderY -= PokemonSprite_GetAttribute(ctx->defenderSprite, MON_SPRITE_SHADOW_HEIGHT);

    template = BattleAnimSystem_GetLastSpriteTemplate(system);

    for (int i = 0; i < UNUSED_SPRITE_COUNT; i++) {
        if (i == 0) {
            ctx->sprites[i] = sprite;
            ManagedSprite_SetAnim(ctx->sprites[i], 1);
        } else {
            ctx->sprites[i] = SpriteSystem_NewSprite(ctx->spriteSys, ctx->spriteMan, &template);
            ManagedSprite_SetExplicitOamMode(ctx->sprites[i], GX_OAM_MODE_XLU);
        }

        ManagedSprite_SetPriority(ctx->sprites[i], 100);
        ManagedSprite_SetExplicitPriority(ctx->sprites[i], 1);
        ManagedSprite_SetPositionXY(ctx->sprites[i], ctx->defenderX, ctx->defenderY);
        ManagedSprite_SetDrawFlag(ctx->sprites[i], FALSE);
        ManagedSprite_SetAffineOverwriteMode(ctx->sprites[i], AFFINE_OVERWRITE_MODE_DOUBLE);
    }

    BattleAnimSystem_StartAnimTask(ctx->battleAnimSys, BattleAnimTask_UnusedSprite, ctx);
}

void GrudgeSprite_InitRevolutions(GrudgeSpriteContext *ctx, int dir)
{
    int angleStep = DEG_TO_IDX(360) / GRUDGE_SPRITE_COUNT;

    for (int i = 0; i < GRUDGE_SPRITE_COUNT; i++) {
        RevolutionContext_Init(
            &ctx->revs[i],
            GRUDGE_SPRITE_START_ANGLE,
            GRUDGE_SPRITE_END_ANGLE,
            0,
            0,
            GRUDGE_SPRITE_REV_RADIUS,
            0,
            GRUDGE_SPRITE_REV_FRAMES);
        ctx->revs[i].data[XY_PARAM_REV_CUR_X] += angleStep * i;
        ctx->revs[i].data[XY_PARAM_REV_STEP_SIZE_X] *= dir;
    }
}

void GrudgeSprite_UpdateRevolutions(GrudgeSpriteContext *ctx)
{
    for (int i = 0; i < GRUDGE_SPRITE_COUNT; i++) {
        RevolutionContext_Update(&ctx->revs[i]);

        u16 angle = ctx->revs[i].data[XY_PARAM_REV_CUR_X] * GRUDGE_SPRITE_REV_X_SCALE;
        s16 offsetY = FX_Mul(FX_SinIdx(angle), GRUDGE_SPRITE_REV_Y_SCALE * ctx->dir) >> FX32_SHIFT;

        ManagedSprite_SetPositionXY(ctx->flameSprites[i], ctx->attackerX + ctx->revs[i].x, ctx->attackerY + offsetY);

        if (ctx->revs[i].data[XY_PARAM_REV_CUR_X] >= GRUDGE_SPRITE_REV_BEHIND_MIN_ANGLE
            && ctx->revs[i].data[XY_PARAM_REV_CUR_X] <= GRUDGE_SPRITE_REV_BEHIND_MAX_ANGLE) {
            ManagedSprite_SetExplicitPriority(ctx->flameSprites[i], 1);
        } else {
            ManagedSprite_SetExplicitPriority(ctx->flameSprites[i], BattleAnimSystem_GetPokemonSpritePriority(ctx->battleAnimSys) + 1);
        }
    }
}

void BattleAnimTask_GrudgeSprite(SysTask *task, void *param)
{
    GrudgeSpriteContext *ctx = param;

    switch (ctx->state) {
    case GRUDGE_SPRITE_STATE_INIT:
        BattleAnimUtil_SetSpriteBgBlending(
            ctx->battleAnimSys,
            GURDGE_SPRITE_START_ALPHA,
            GRUDGE_SPRITE_MAX_ALPHA - GURDGE_SPRITE_START_ALPHA);
        AlphaFadeContext_Init(
            &ctx->alpha,
            GURDGE_SPRITE_START_ALPHA,
            GRUDGE_SPRITE_END_ALPHA,
            GRUDGE_SPRITE_MAX_ALPHA - GURDGE_SPRITE_START_ALPHA,
            GRUDGE_SPRITE_MAX_ALPHA - GRUDGE_SPRITE_END_ALPHA,
            GRUDGE_SPRITE_ALPHA_FADE_FRAMES);
        GrudgeSprite_InitRevolutions(ctx, ctx->dir);
        GrudgeSprite_UpdateRevolutions(ctx);
        ctx->state++;
        break;
    case GRUDGE_SPRITE_STATE_REVOLVE_AND_FADE_IN:
        GrudgeSprite_UpdateRevolutions(ctx);

        if (AlphaFadeContext_IsDone(&ctx->alpha)) {
            ctx->state++;
            ctx->delay = GRUDGE_SPRITE_REV_FRAMES - (2 * GRUDGE_SPRITE_ALPHA_FADE_FRAMES);
        }
        break;
    case GRUDGE_SPRITE_STATE_REVOLVE:
        GrudgeSprite_UpdateRevolutions(ctx);
        ctx->delay--;

        if (ctx->delay < 0) {
            ctx->state++;
            AlphaFadeContext_Init(
                &ctx->alpha,
                GRUDGE_SPRITE_END_ALPHA,
                GURDGE_SPRITE_START_ALPHA,
                GRUDGE_SPRITE_MAX_ALPHA - GRUDGE_SPRITE_END_ALPHA,
                GRUDGE_SPRITE_MAX_ALPHA - GURDGE_SPRITE_START_ALPHA,
                GRUDGE_SPRITE_ALPHA_FADE_FRAMES);
        }
        break;
    case GRUDGE_SPRITE_STATE_FADE_OUT:
        GrudgeSprite_UpdateRevolutions(ctx);

        if (AlphaFadeContext_IsDone(&ctx->alpha)) {
            ctx->state++;
        }
        break;
    case GIUDGE_SPRITE_STATE_CLEANUP:
        for (int i = 0; i < GRUDGE_SPRITE_COUNT; i++) {
            Sprite_DeleteAndFreeResources(ctx->flameSprites[i]);
        }

        Heap_Free(ctx);
        BattleAnimSystem_EndAnimTask(ctx->battleAnimSys, task);
        return;
    }

    SpriteSystem_DrawSprites(ctx->spriteMan);
}

void BattleAnimSpriteFunc_Grudge(BattleAnimSystem *system, SpriteSystem *spriteSys, SpriteManager *spriteMan, ManagedSprite *sprite)
{
    SpriteTemplate template;

    GrudgeSpriteContext *ctx = BattleAnimUtil_Alloc(system, sizeof(GrudgeSpriteContext));

    ctx->battleAnimSys = system;
    ctx->spriteSys = spriteSys;
    ctx->spriteMan = spriteMan;

    PokemonSprite *attackerSprite = BattleAnimSystem_GetBattlerSprite(ctx->battleAnimSys, BattleAnimSystem_GetAttacker(system));

    ctx->attackerX = PokemonSprite_GetAttribute(attackerSprite, MON_SPRITE_X_CENTER);
    ctx->attackerY = PokemonSprite_GetAttribute(attackerSprite, MON_SPRITE_Y_CENTER);

    template = BattleAnimSystem_GetLastSpriteTemplate(system);

    for (int i = 0; i < GRUDGE_SPRITE_COUNT; i++) {
        if (i == 0) {
            ctx->flameSprites[i] = sprite;
        } else {
            ctx->flameSprites[i] = SpriteSystem_NewSprite(ctx->spriteSys, ctx->spriteMan, &template);
        }

        ManagedSprite_SetPriority(ctx->flameSprites[i], 100);
        ManagedSprite_SetExplicitOamMode(ctx->flameSprites[i], GX_OAM_MODE_XLU);
        ManagedSprite_SetAnimateFlag(ctx->flameSprites[i], TRUE);
    }

    ctx->dir = BattleAnimUtil_GetTransformDirectionX(ctx->battleAnimSys, BattleAnimSystem_GetAttacker(ctx->battleAnimSys));
    BattleAnimSystem_StartAnimTask(ctx->battleAnimSys, BattleAnimTask_GrudgeSprite, ctx);
}

void GrassWhistleSprite_InitNote(ManagedSprite *sprite, XYTransformContext *pos, int dirX, int dirY)
{
    s16 startX, startY;
    ManagedSprite_GetPositionXY(sprite, &startX, &startY);

    PosLerpContext_Init(
        pos,
        startX + 0 * dirX, // Required to match
        startX + GRASS_WHISTLE_SPRITE_NOTE_MOVE_X * dirX,
        startY + 0 * dirY,
        startY + GRASS_WHISTLE_SPRITE_NOTE_MOVE_Y * dirY,
        GRASS_WHISTLE_SPRITE_NOTE_MOVE_FRAMES);

    ManagedSprite_SetDrawFlag(sprite, TRUE);
}

BOOL GrassWhistleSprite_UpdateNote(ManagedSprite *sprite, XYTransformContext *pos)
{
    if (PosLerpContext_UpdateAndApplyToSprite(pos, sprite)) {
        s16 x, y;
        ManagedSprite_GetPositionXY(sprite, &x, &y);

        u16 degX = x * DEG_TO_IDX(2);
        s16 offsetY = FX_Mul(FX_SinIdx(degX), GRASS_WHISTLE_SPRITE_NOTE_CURVE_AMPLITUDE) >> FX32_SHIFT;

        ManagedSprite_SetPositionXY(sprite, x, y + offsetY);

        fx32 deltaScale = FX_Mul(FX_SinIdx(degX), GRASS_WHISTLE_SPRITE_NOTE_SCALE_AMPLITUDE);
        deltaScale *= -1;

        f32 affineScale = 1.0f + FX_FX32_TO_F32(deltaScale);
        ManagedSprite_SetAffineScale(sprite, affineScale, affineScale);
        return FALSE;
    }

    return TRUE;
}

BOOL GrassWhistleSprite_Update(GrassWhistleSpriteContext *ctx)
{

    if (ctx->noteIndex < GRASS_WHISTLE_SPRITE_NOTE_COUNT) {
        ctx->noteDelay++;

        if (ctx->noteDelay > GRASS_WHISTLE_SPRITE_NOTE_DELAY) {
            ctx->noteDelay = 0;

            GrassWhistleSprite_InitNote(ctx->sprites[ctx->noteIndex], &ctx->notePos[ctx->noteIndex], ctx->dirX, ctx->dirY);
            ctx->noteIndex++;
        }
    }

    BOOL done;
    for (int i = 0; i < ctx->noteIndex; i++) {
        done = GrassWhistleSprite_UpdateNote(ctx->sprites[i], &ctx->notePos[i]);
    }

    if (ctx->noteIndex >= GRASS_WHISTLE_SPRITE_NOTE_COUNT) {
        if (done == TRUE) {
            return TRUE;
        }
    }

    return FALSE;
}

void BattleAnimTask_GrassWhistleSprite(SysTask *task, void *param)
{
    GrassWhistleSpriteContext *ctx = param;

    if (GrassWhistleSprite_Update(ctx)) {
        for (int i = 0; i < GRASS_WHISTLE_SPRITE_NOTE_COUNT; i++) {
            Sprite_DeleteAndFreeResources(ctx->sprites[i]);
        }

        Heap_Free(ctx);
        BattleAnimSystem_EndAnimTask(ctx->battleAnimSys, task);
    } else {
        SpriteSystem_DrawSprites(ctx->spriteMan);
    }
}

void BattleAnimSpriteFunc_GrassWhistle(BattleAnimSystem *system, SpriteSystem *spriteSys, SpriteManager *spriteMan, ManagedSprite *sprite)
{
    GrassWhistleSpriteContext *ctx = BattleAnimUtil_Alloc(system, sizeof(GrassWhistleSpriteContext));

    ctx->battleAnimSys = system;
    ctx->spriteSys = spriteSys;
    ctx->spriteMan = spriteMan;

    PokemonSprite *attacker = BattleAnimSystem_GetBattlerSprite(ctx->battleAnimSys, BattleAnimSystem_GetAttacker(system));
    s16 attackerX = PokemonSprite_GetAttribute(attacker, MON_SPRITE_X_CENTER);
    s16 attackerY = PokemonSprite_GetAttribute(attacker, MON_SPRITE_Y_CENTER);

    SpriteTemplate template;
    template = BattleAnimSystem_GetLastSpriteTemplate(system);

    for (int i = 0; i < GRASS_WHISTLE_SPRITE_NOTE_COUNT; i++) {
        if (i == 0) {
            ctx->sprites[i] = sprite;
        } else {
            ctx->sprites[i] = SpriteSystem_NewSprite(ctx->spriteSys, ctx->spriteMan, &template);
        }

        ManagedSprite_SetPriority(ctx->sprites[i], 100);
        ManagedSprite_SetExplicitPriority(ctx->sprites[i], 1);
        ManagedSprite_SetAffineOverwriteMode(ctx->sprites[i], AFFINE_OVERWRITE_MODE_DOUBLE);
        ManagedSprite_SetDrawFlag(ctx->sprites[i], FALSE);
        ManagedSprite_SetPositionXY(ctx->sprites[i], attackerX, attackerY);
        ManagedSprite_SetAnim(ctx->sprites[i], i % 3);
    }

    ctx->dirX = BattleAnimUtil_GetTransformDirectionX(ctx->battleAnimSys, BattleAnimSystem_GetAttacker(ctx->battleAnimSys));
    ctx->dirY = BattleAnimUtil_GetTransformDirectionY(ctx->battleAnimSys, BattleAnimSystem_GetAttacker(ctx->battleAnimSys));

    BattleAnimSystem_StartAnimTask(ctx->battleAnimSys, BattleAnimTask_GrassWhistleSprite, ctx);
}

void ExtrasensoryContext_SetParameters(ExtrasensoryContext *ctx)
{
    switch (ctx->count) {
    case 0:
        ctx->baseAngle = EXTRASENSORY_DISTORTION_1_ANGLE;
        ctx->amplitudeStep = EXTRASENSORY_DISTORTION_1_STEP;
        ctx->baseAmplitude = EXTRASENSORY_DISTORTION_1_AMPLITUDE;
        ctx->delay = EXTRASENSORY_DISTORTION_1_FRAMES;
        break;
    case 1:
        ctx->baseAngle = EXTRASENSORY_DISTORTION_2_ANGLE;
        ctx->amplitudeStep = EXTRASENSORY_DISTORTION_2_STEP;
        ctx->baseAmplitude = EXTRASENSORY_DISTORTION_2_AMPLITUDE;
        ctx->delay = EXTRASENSORY_DISTORTION_2_FRAMES;
        break;
    case 2:
        ctx->baseAngle = EXTRASENSORY_DISTORTION_3_ANGLE;
        ctx->amplitudeStep = EXTRASENSORY_DISTORTION_3_STEP;
        ctx->baseAmplitude = EXTRASENSORY_DISTORTION_3_AMPLITUDE;
        ctx->delay = EXTRASENSORY_DISTORTION_3_FRAMES;
        break;
    }
}

void ExtrasensoryContext_UpdateScroll(ExtrasensoryContext *ctx)
{
    u32 *buffer = CustomBgScrollContext_GetWriteBuffer(ctx->bgScroll);

    int startY = ctx->y + EXTRASENSORY_SCROLL_Y_RANGE_OFFSET;
    int endY = ctx->y + MON_SPRITE_FRAME_HEIGHT - EXTRASENSORY_SCROLL_Y_RANGE_OFFSET;

    if (startY < 0) {
        startY = 0;
    }

    if (endY > HW_LCD_HEIGHT) {
        endY = HW_LCD_HEIGHT;
    }

    // Switch direction every frame to create a jittery effect
    ctx->dir *= -1;

    for (int y = startY; y < endY; y++) {
        // Alternate every 4th row
        int amplitude;
        if (y & 2) {
            amplitude = ctx->baseAmplitude + (EXTRASENSORY_SCROLL_JITTER_FACTOR * ctx->dir);
        } else {
            amplitude = ctx->baseAmplitude - (EXTRASENSORY_SCROLL_JITTER_FACTOR * ctx->dir);
        }

        u16 angle = ctx->baseAngle + EXTRASENSORY_SCROLL_ANGLE_INCREMENT * (y - startY);
        s16 xOffset = FX_Mul(FX_SinIdx(angle), amplitude) >> FX32_SHIFT;
        xOffset += ((y - ctx->centerY) * ctx->amplitudeStep) / EXTRASENSORY_SCROLL_DAMPENING_VALUE;
        s16 initX = ctx->initValue & BG_OFFSET_X_MASK;
        s16 initY = ctx->initValue >> BG_OFFSET_Y_SHIFT;

        int index = y - 1;
        if (index < 0) {
            index += HW_LCD_HEIGHT;
        }

        buffer[index] = BattleAnimUtil_MakeBgOffsetValue(initX + xOffset, initY);
    }
}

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
