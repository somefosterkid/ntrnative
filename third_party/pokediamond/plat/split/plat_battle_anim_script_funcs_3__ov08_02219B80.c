#include "battle_anim/script_funcs_3.h"

#include "nitro/hw/common/lcd.h"
#include <nitro.h>

#include "constants/battle.h"
#include "constants/battle/battle_anim.h"
#include "constants/graphics.h"

#include "battle_anim/battle_anim_helpers.h"
#include "battle_anim/battle_anim_system.h"
#include "battle_anim/battle_anim_util.h"
#include "global/utility.h"

#include "battle_script_battlers.h"
#include "bg_window.h"
#include "graphics.h"
#include "heap.h"
#include "math_util.h"
#include "palette.h"
#include "particle_system.h"
#include "pltt_transfer.h"
#include "pokemon_sprite.h"
#include "sprite.h"
#include "sprite_system.h"
#include "sys_task_manager.h"
#include "dpcall/GfGfxLoader_LoadScrnData.h"

// -------------------------------------------------------------------
// Shake
// -------------------------------------------------------------------
typedef struct ShakeContext {
    int spriteCount;
    BattleAnimScriptFuncCommon common;
    SpriteShakeInfo shakeInfo;
    BattleAnimSpriteInfo sprites[MAX_BATTLERS];
    XYTransformContext shake;
} ShakeContext;

enum ShakeState {
    SHAKE_STATE_INIT = 0,
    SHAKE_STATE_SHAKE,
};

#define SHAKE_VAR_EXTENT_X 0
#define SHAKE_VAR_EXTENT_Y 1
#define SHAKE_VAR_INTERVAL 2
#define SHAKE_VAR_AMOUNT   3
#define SHAKE_VAR_TARGETS  4

// -------------------------------------------------------------------
// Scroll Custom BG
// -------------------------------------------------------------------
typedef struct ScrollCustomBgContext {
    BOOL reverse;
    BOOL scrollFinished;
    u16 targetBgAlpha;
    s16 x;
    s16 y;
    s16 stepX;
    s16 stepY;
    u16 slowDownTime;
    u16 timer;
    u16 bgAlpha;
    u16 otherAlpha;
    BattleAnimScriptFuncCommon common;
    SpriteShakeInfo unused0;
    BattleAnimSpriteInfo unused1[MAX_BATTLERS];
    XYTransformContext unused2;
} ScrollCustomBgContext;

enum ScrollCustomBgState {
    SCROLL_CUSTOM_BG_STATE_INIT = 0,
    SCROLL_CUSTOM_BG_STATE_FADE_IN,
    SCROLL_CUSTOM_BG_STATE_WAIT,
    SCROLL_CUSTOM_BG_STATE_FADE_OUT,
};

#define SCROLL_CUSTOM_BG_ALPHA_STEP          2
#define SCROLL_CUSTOM_BG_OTHER_START_ALPHA   31
#define SCROLL_CUSTOM_BG_OTHER_TARGET_ALPHA  7
#define SCROLL_CUSTOM_BG_MAX_Y               512
#define SCROLL_CUSTOM_BG_MIN_Y               (-412)
#define SCROLL_CUSTOM_BG_START_Y_OFFSET      ((128 / 3) * 2)
#define SCROLL_CUSTOM_BG_VAR_BG_ID           0
#define SCROLL_CUSTOM_BG_VAR_START_X         1
#define SCROLL_CUSTOM_BG_VAR_START_Y         2
#define SCROLL_CUSTOM_BG_VAR_STEP_X          3
#define SCROLL_CUSTOM_BG_VAR_STEP_Y          4
#define SCROLL_CUSTOM_BG_VAR_REVERSE         5
#define SCROLL_CUSTOM_BG_VAR_TARGET_BG_ALPHA 6
#define SCROLL_CUSTOM_BG_VAR_SLOW_DOWN_TIME  7

typedef struct RotateMonContext {
    u8 state;
    BattleAnimSystem *system;
    PokemonSprite *sprite;
    ValueLerpContext lerpCtx;
    s32 start;
    int steps;
    s16 centerX;
    s16 centerY;
} RotateMonContext;

// -------------------------------------------------------------------
// Submission
// -------------------------------------------------------------------
typedef struct SubmissionContext {
    BattleAnimSystem *battleAnimSys;
    XYTransformContext rev;
    PokemonSprite *sprite;
    s16 baseX;
    s16 baseY;
} SubmissionContext;

#define SUBMISSION_VAR_NUM_REVS       0
#define SUBMISSION_VAR_FRAMES_PER_REV 1
#define SUBMISSION_VAR_TARGET_BATTLER 2

// -------------------------------------------------------------------
// Swagger Sprite
// -------------------------------------------------------------------
typedef struct SwaggerSpriteContext {
    BattleAnimSystem *battleAnimSys;
    SpriteSystem *spriteSys;
    SpriteManager *spriteMan;
    int state;
    int unused;
    ManagedSprite *sprite;
    XYTransformContext scale;
    int dir;
    int scaleStep;
    int delay;
    int popState;
    s16 defenderX;
    s16 defenderY;
} SwaggerSpriteContext;

enum SwaggerSpriteState {
    SWAGGER_SPRITE_STATE_ANIMATE = 0,
    SWAGGER_SPRITE_STATE_CLEANUP,

    // Sub-state machine for the vein things
    SWAGGER_SPRITE_POP_STATE_INIT_1 = 0,
    SWAGGER_SPRITE_POP_STATE_SCALE_1,
    SWAGGER_SPRITE_POP_STATE_DELAY,
    SWAGGER_SPRITE_POP_STATE_SCALE_2,
    SWAGGER_SPRITE_POP_STATE_DONE,
};

#define SWAGGER_SPRITE_ATTACKER_START_SCALE  10
#define SWAGGER_SPRITE_ATTACKER_REF_SCALE    10
#define SWAGGER_SPRITE_ATTACKER_END_SCALE    14
#define SWAGGER_SPRITE_ATTACKER_SCALE_FRAMES 4
#define SWAGGER_SPRITE_SETTLE_SCALE          12
#define SWAGGER_SPRITE_SETTLE_FRAMES         2
#define SWAGGER_SPRITE_POP_OFFSET_X          24
#define SWAGGER_SPRITE_POP1_OFFSET_Y         (-16)
#define SWAGGER_SPRITE_POP2_OFFSET_Y         (-24)
#define SWAGGER_SPRITE_POP_DELAY             4

// -------------------------------------------------------------------
// Fade BG
// -------------------------------------------------------------------
typedef struct FadeBgContext {
    BattleAnimSystem *battleAnimSys;
    PaletteData *paletteData;
} FadeBgContext;

#define FADE_BG_VAR_BG_TYPE     0
#define FADE_BG_VAR_DELAY       1
#define FADE_BG_VAR_START_VALUE 2
#define FADE_BG_VAR_END_VALUE   3
#define FADE_BG_VAR_COLOR       4

// -------------------------------------------------------------------
// Fade Battler Sprite
// -------------------------------------------------------------------
typedef struct FadeBattlerSpriteContext {
    BattleAnimSystem *battleAnimSys;
    PokemonSprite *sprite;
    int state;
    int endDelay;
    int fadeDelay;
    int color;
    int alpha;
    int holdDelay;
} FadeBattlerSpriteContext;

enum FadeBattlerSpriteState {
    FADE_BATTLER_SPRITE_STATE_INIT = 0,
    FADE_BATTLER_SPRITE_STATE_FADE_IN,
    FADE_BATTLER_SPRITE_STATE_HOLD,
    FADE_BATTLER_SPRITE_STATE_INIT_FADE_OUT,
    FADE_BATTLER_SPRITE_STATE_FADE_OUT,
    FADE_BATTLER_SPRITE_STATE_CLEANUP,
};

#define FADE_BATTLER_SPRITE_VAR_TARGET           0
#define FADE_BATTLER_SPRITE_VAR_FADE_STEP_FRAMES 1
#define FADE_BATTLER_SPRITE_VAR_END_DELAY        2
#define FADE_BATTLER_SPRITE_VAR_COLOR            3
#define FADE_BATTLER_SPRITE_VAR_ALPHA            4
#define FADE_BATTLER_SPRITE_VAR_HOLD_FRAMES      5

// -------------------------------------------------------------------
// Scale Pokemon Sprite
// -------------------------------------------------------------------
typedef struct ScalePokemonSpriteContext {
    BattleAnimSystem *battleAnimSys;
    SpriteManager *pokemonSpriteManager;
    int state;
    s16 baseY;
    s16 battlerHeight;
    ManagedSprite *sprite;
    XYTransformContext scale;
    int spriteAlpha;
    int startScale;
    int endScale;
    int refScale;
    int cycles;
    int scaleFrames;
    BOOL flip;
} ScalePokemonSpriteContext;

enum ScalePokemonSpriteState {
    SCALE_POKEMON_SPRITE_STATE_INIT_SCALE = 0,
    SCALE_POKEMON_SPRITE_STATE_SCALE,
    SCALE_POKEMON_SPRITE_STATE_INIT_RESTORE,
    SCALE_POKEMON_SPRITE_STATE_RESTORE,
    SCALE_POKEMON_SPRITE_STATE_CLEANUP
};

#define SCALE_POKEMON_SPRITE_BG_ALPHA         16
#define SCALE_POKEMON_SPRITE_VAR_TARGET       0
#define SCALE_POKEMON_SPRITE_VAR_SPRITE_ALPHA 1
#define SCALE_POKEMON_SPRITE_VAR_START_SCALE  2
#define SCALE_POKEMON_SPRITE_VAR_END_SCALE    3
#define SCALE_POKEMON_SPRITE_VAR_REF_SCALE    4
#define SCALE_POKEMON_SPRITE_VAR_CYCLES       5
#define SCALE_POKEMON_SPRITE_VAR_FRAMES       6
#define SCALE_POKEMON_SPRITE_VAR_SPRITE       7

// -------------------------------------------------------------------
// Scale Battler Sprite
// -------------------------------------------------------------------
typedef struct ScaleBattlerSpriteContext {
    BattleAnimSystem *battleAnimSys;
    int state;
    s16 battlerY;
    s16 battlerSpriteHeight;
    PokemonSprite *monSprite;
    XYTransformContext scale;
    int startX;
    int endX;
    int startY;
    int endY;
    int reference;
    int cycles;
    int scaleFrames;
    int hold;
} ScaleBattlerSpriteContext;

enum ScaleBattlerSpriteState {
    SCALE_BATTLER_SPRITE_STATE_INIT_SCALE = 0,
    SCALE_BATTLER_SPRITE_STATE_SCALE,
    SCALE_BATTLER_SPRITE_STATE_HOLD,
    SCALE_BATTLER_SPRITE_STATE_INIT_RESTORE,
    SCALE_BATTLER_SPRITE_STATE_RESTORE,
    SCALE_BATTLER_SPRITE_STATE_CLEANUP,
};

#define SCALE_BATTLER_SPRITE_VAR_TARGET      0
#define SCALE_BATTLER_SPRITE_VAR_START_X     1
#define SCALE_BATTLER_SPRITE_VAR_END_X       2
#define SCALE_BATTLER_SPRITE_VAR_START_Y     3
#define SCALE_BATTLER_SPRITE_VAR_END_Y       4
#define SCALE_BATTLER_SPRITE_VAR_REFERENCE   5
#define SCALE_BATTLER_SPRITE_VAR_HOLD_CYCLES 6
#define SCALE_BATTLER_SPRITE_VAR_FRAMES      7

// -------------------------------------------------------------------
// Alpha Fade Pokemon Sprite
// -------------------------------------------------------------------
typedef struct AlphaFadePokemonSpriteContext {
    BattleAnimSystem *battleAnimSys;
    SpriteManager *pokemonSpriteManager;
    AlphaFadeContext alpha;
} AlphaFadePokemonSpriteContext;

#define ALPHA_FADE_POKEMON_SPRITE_VAR_TARGETS            0
#define ALPHA_FADE_POKEMON_SPRITE_VAR_SPRITE_START_ALPHA 1
#define ALPHA_FADE_POKEMON_SPRITE_VAR_SPRITE_END_ALPHA   2
#define ALPHA_FADE_POKEMON_SPRITE_VAR_BG_START_ALPHA     3
#define ALPHA_FADE_POKEMON_SPRITE_VAR_BG_END_ALPHA       4
#define ALPHA_FADE_POKEMON_SPRITE_VAR_FRAMES             5

// -------------------------------------------------------------------
// Hide Battler
// -------------------------------------------------------------------
#define HIDE_BATTLER_VAR_TARGET 0
#define HIDE_BATTLER_VAR_HIDE   1

// -------------------------------------------------------------------
// Blink Attacker
// -------------------------------------------------------------------
typedef struct BlinkAttackerContext {
    int count;
    int timer;
    int interval;
    BattleAnimSpriteInfo spriteInfo;
    BattleAnimScriptFuncCommon common;
    BattleAnimSystem *battleAnimSys;
} BlinkAttackerContext;

#define BLINK_ATTACKER_VAR_COUNT    0
#define BLINK_ATTACKER_VAR_INTERVAL 1

// -------------------------------------------------------------------

// -------------------------------------------------------------------
typedef struct MuddyWaterContext {
    BOOL reverse;
    BOOL scrollFinished;
    u16 unused;
    s16 x;
    s16 y;
    s16 stepX;
    s16 stepY;
    u16 slowDownTime;
    u16 timer;
    u16 bgAlpha;
    u16 otherAlpha;
    BattleAnimScriptFuncCommon common;
    SpriteShakeInfo shakeInfo;
    BattleAnimSpriteInfo spriteInfo[4];
    XYTransformContext transform;
} MuddyWaterContext;

enum MuddyWaterState {
    MUDDY_WATER_STATE_INIT,
    MUDDY_WATER_STATE_FADE_IN,
    MUDDY_WATER_STATE_WAIT,
    MUDDY_WATER_STATE_FADE_OUT,
    MUDDY_WATER_STATE_END
};

#define MUDDY_WATER_VAR_BG_ID          0
#define MUDDY_WATER_VAR_START_X        1
#define MUDDY_WATER_VAR_START_Y        2
#define MUDDY_WATER_VAR_STEP_X         3
#define MUDDY_WATER_VAR_STEP_Y         4
#define MUDDY_WATER_VAR_REVERSE        5
#define MUDDY_WATER_VAR_UNUSED         6
#define MUDDY_WATER_VAR_SLOW_DOWN_TIME 7
#define MUDDY_WATER_MAX_Y              512
#define MUDDY_WATER_MIN_Y              (-412)
#define MUDDY_WATER_START_Y_OFFSET     ((128 / 3) * 2)
#define MUDDY_WATER_BG_START_ALPHA     4
#define MUDDY_WATER_OTHER_START_ALPHA  16
#define MUDDY_WATER_BG_END_ALPHA       16
#define MUDDY_WATER_OTHER_END_ALPHA    4
#define MUDDY_WATER_ALPHA_STEP         2

// -------------------------------------------------------------------
// Move Battler X
// -------------------------------------------------------------------
typedef struct MoveBattlerXContext {
    int unused0;
    int unused1;
    int frames;
    s16 offset;
    BattleAnimSpriteInfo spriteInfo;
    BattleAnimScriptFuncCommon common;
    XYTransformContext pos;
    BattleAnimSystem *battleAnimSys;
} MoveBattlerXContext;

typedef struct MoveBattlerX2Context {
    int unused0;
    int unused1;
    int frames;
    BattleAnimSpriteInfo spriteInfo;
    BattleAnimScriptFuncCommon common;
    XYTransformContext pos;
    BattleAnimSystem *battleAnimSys;
    s16 offset;
} MoveBattlerX2Context;

enum MoveBattlerXState {
    MOVE_BATTLER_X_STATE_INIT = 0,
    MOVE_BATTLER_X_STATE_MOVE,
};

#define MOVE_BATTLER_X_VAR_FRAMES 0
#define MOVE_BATTLER_X_VAR_OFFSET 1
#define MOVE_BATTLER_X_VAR_TARGET 2

// -------------------------------------------------------------------
// Shake and Scale Attacker
// -------------------------------------------------------------------
typedef struct ShakeAndScaleAttackerContext {
    u8 state;
    u8 unused0;
    s16 spriteY;
    int spriteHeight;
    u8 unused1;
    u8 timer;
    u8 holdFrames;
    BattleAnimSystem *battleAnimSys;
    PokemonSprite *sprite;
    XYTransformContext scale;
    XYTransformContext shake;
} ShakeAndScaleAttackerContext;

enum ShakeAndScaleAttackerState {
    SHAKE_AND_SCALE_ATTACKER_STATE_SCALE_1 = 0,
    SHAKE_AND_SCALE_ATTACKER_STATE_HOLD,
    SHAKE_AND_SCALE_ATTACKER_STATE_SCALE_2,
    SHAKE_AND_SCALE_ATTACKER_STATE_WAIT,
};

#define SHAKE_AND_SCALE_ATTACKER_EXTENT_X        2
#define SHAKE_AND_SCALE_ATTACKER_EXTENT_Y        0
#define SHAKE_AND_SCALE_ATTACKER_INTERVAL        0
#define SHAKE_AND_SCALE_ATTACKER_AMOUNT          10
#define SHAKE_AND_SCALE_ATTACKER_VAR_SCALE_1     0
#define SHAKE_AND_SCALE_ATTACKER_VAR_SCALE_2     1
#define SHAKE_AND_SCALE_ATTACKER_VAR_FRAMES_1    2
#define SHAKE_AND_SCALE_ATTACKER_VAR_FRAMES_2    3
#define SHAKE_AND_SCALE_ATTACKER_VAR_HOLD_FRAMES 4

typedef struct ShakeAndScaleAttacker2Context {
    u8 state;
    u8 unused0;
    s16 posY;
    int spriteOffset;
    u8 unused1;
    u8 timer;
    u8 holdFrames;
    int scale2X;
    int scale2Y;
    int scale2Frames;
    BattleAnimSystem *battleAnimSys;
    PokemonSprite *sprite;
    XYTransformContext scale;
    XYTransformContext shake;
} ShakeAndScaleAttacker2Context;

enum ShakeAndScaleAttacker2State {
    SHAKE_AND_SCALE_ATTACKER_2_STATE_SCALE_1 = 0,
    SHAKE_AND_SCALE_ATTACKER_2_STATE_HOLD,
    SHAKE_AND_SCALE_ATTACKER_2_STATE_SCALE_2,
    SHAKE_AND_SCALE_ATTACKER_2_STATE_WAIT,
};

#define SHAKE_AND_SCALE_ATTACKER_2_EXTENT_X           2
#define SHAKE_AND_SCALE_ATTACKER_2_EXTENT_Y           0
#define SHAKE_AND_SCALE_ATTACKER_2_INTERVAL           0
#define SHAKE_AND_SCALE_ATTACKER_2_AMOUNT             10
#define SHAKE_AND_SCALE_ATTACKER_2_VAR_SCALE_1_X      0
#define SHAKE_AND_SCALE_ATTACKER_2_VAR_SCALE_1_Y      1
#define SHAKE_AND_SCALE_ATTACKER_2_VAR_SCALE_1_FRAMES 2
#define SHAKE_AND_SCALE_ATTACKER_2_VAR_SCALE_2_X      3
#define SHAKE_AND_SCALE_ATTACKER_2_VAR_SCALE_2_Y      4
#define SHAKE_AND_SCALE_ATTACKER_2_VAR_SCALE_2_FRAMES 5
#define SHAKE_AND_SCALE_ATTACKER_2_VAR_HOLD_FRAMES    6

// -------------------------------------------------------------------
// Superpower
// -------------------------------------------------------------------
typedef struct SuperpowerContext {
    int unused0;
    BattleAnimScriptFuncCommon common;
    ManagedSprite *unused1;
    ManagedSprite *sprite;
} SuperpowerContext;

// -------------------------------------------------------------------
// Move Battler
// -------------------------------------------------------------------
typedef struct MoveBattlerContext {
    int unk_00;
    int unk_04;
    int frames;
    BattleAnimSpriteInfo spriteInfo;
    BattleAnimScriptFuncCommon common;
    XYTransformContext pos;
    BattleAnimSystem *battleAnimSys;
    s16 offsetX;
    s16 offsetY;
} MoveBattlerContext;

enum MoveBattlerState {
    MOVE_BATTLER_STATE_INIT = 0,
    MOVE_BATTLER_STATE_MOVE,
};

#define MOVE_BATTLER_VAR_FRAMES   0
#define MOVE_BATTLER_VAR_OFFSET_X 1
#define MOVE_BATTLER_VAR_OFFSET_Y 2
#define MOVE_BATTLER_VAR_TARGET   3

// -------------------------------------------------------------------
// Revolve Battler
// -------------------------------------------------------------------
typedef struct RevolveBattlerContext {
    BattleAnimScriptFuncCommon common;
    BattleAnimSpriteInfo spriteInfo;
    XYTransformContext revs;
} RevolveBattlerContext;

#define REVOLVE_BATTLER_VAR_TARGET         0
#define REVOLVE_BATTLER_VAR_REVS           1
#define REVOLVE_BATTLER_VAR_FRAMES_PER_REV 2

// -------------------------------------------------------------------
// Move Battler On/Off-Screen
// -------------------------------------------------------------------
typedef struct MoveBattlerOffScreenContext {
    BattleAnimScriptFuncCommon common;
    BattleAnimSpriteInfo spriteInfo;
    XYTransformContext pos;
    Point2D unused;
    Point2D destPos;
} MoveBattlerOffScreenContext;

#define MOVE_BATTLER_OFF_SCREEN_VAR_TARGET       0
#define MOVE_BATTLER_OFF_SCREEN_VAR_FRAMES       1
#define MOVE_BATTLER_ON_OR_OFF_SCREEN_VAR_MODE   0
#define MOVE_BATTLER_ON_OR_OFF_SCREEN_VAR_TARGET 1
#define MOVE_BATTLER_ON_OR_OFF_SCREEN_VAR_FRAMES 2

// -------------------------------------------------------------------
// Fade Pokemon Sprite
// -------------------------------------------------------------------
typedef struct FadePokemonSpriteContext {
    BattleAnimScriptFuncCommon common;
    BattleAnimSpriteInfo spriteInfo;
    PaletteFadeContext *paletteFade;
} FadePokemonSpriteContext;

#define FADE_POKEMON_SPRITE_TASK_PRIORITY   1100
#define FADE_POKEMON_SPRITE_VAR_TARGET      0
#define FADE_POKEMON_SPRITE_VAR_STEP_FRAMES 1
#define FADE_POKEMON_SPRITE_VAR_STEP_SIZE   2
#define FADE_POKEMON_SPRITE_VAR_START_FRAC  3
#define FADE_POKEMON_SPRITE_VAR_END_FRAC    4
#define FADE_POKEMON_SPRITE_VAR_COLOR       5

// -------------------------------------------------------------------
// Battler Partial Draw Test
// -------------------------------------------------------------------
typedef struct BattlerPartialDrawTestContext {
    BattleAnimScriptFuncCommon common;
    BattleAnimSpriteInfo spriteInfo;
    int xOffset;
    int yOffset;
    int width;
    int height;
    s16 unused;
    s16 step;
    int stepFrames;
    int mode;
    int timer;
    int y;
    int drawHeight;
} BattlerPartialDrawTestContext;

#define BATTLER_PARTIAL_DRAW_TEST_VAR_TARGET      0
#define BATTLER_PARTIAL_DRAW_TEST_VAR_MODE        1
#define BATTLER_PARTIAL_DRAW_TEST_VAR_UNUSED      2
#define BATTLER_PARTIAL_DRAW_TEST_VAR_STEP        3
#define BATTLER_PARTIAL_DRAW_TEST_VAR_STEP_FRAMES 4

// -------------------------------------------------------------------
// Battler Partial Draw
// -------------------------------------------------------------------
typedef struct BattlerPartialDrawContext {
    BattleAnimScriptFuncCommon common;
    s16 step;
    int stepInterval;
    int timer;
    BattleAnimSpriteInfo spriteInfo;
    int yOffset;
    int height;
    int y;
    int baseY;
    int unk_4C;
} BattlerPartialDrawContext;

enum BattlerPartialDrawState {
    BATTLE_PARTIAL_DRAW_STATE_DRAW = 0,
    BATTLE_PARTIAL_DRAW_STATE_CLEANUP,
};

#define BATTLER_PARTIAL_DRAW_VAR_TARGET        0
#define BATTLER_PARTIAL_DRAW_VAR_STEP_SIZE     3
#define BATTLER_PARTIAL_DRAW_VAR_STEP_INTERVAL 4
#define BATTLER_PARTIAL_DRAW_VAR_IS_SKETCH     5

// -------------------------------------------------------------------
// Shake Background
// -------------------------------------------------------------------
typedef struct ShakeBgContext {
    u8 state;
    u8 iteration;
    u8 unused0[2];
    int extentX;
    int extentY;
    int interval;
    int amount;
    int unused1;
    int cycles;
    int bgLayer;
    BOOL resetX;
    BOOL resetY;
    BgConfig *bgConfig;
    BattleAnimSystem *battleAnimSys;
    SpriteManager *pokemonSpriteManager;
    BattleAnimSpriteInfo unused2[8];
    XYTransformContext shake;
} ShakeBgContext;

enum ShakeBgState {
    SHAKE_BG_STATE_INIT = 0,
    SHAKE_BG_STATE_SHAKE,
};

#define SHAKE_BG_VAR_EXTENT_X 0
#define SHAKE_BG_VAR_EXTENT_Y 1
#define SHAKE_BG_VAR_INTERVAL 2
#define SHAKE_BG_VAR_AMOUNT   3
#define SHAKE_BG_VAR_CYCLES   4
#define SHAKE_BG_VAR_TARGET   5

// -------------------------------------------------------------------
// Pixelate Pokemon Sprite
// -------------------------------------------------------------------
typedef struct PixelatePokemonSpriteContext {
    BattleAnimScriptFuncCommon common;
    ManagedSprite *sprite;
    s16 scaleStep;
    int scaleX;
    int scaleY;
    int targetScale;
} PixelatePokemonSpriteContext;

#define PIXELATE_POKEMON_SPRITE_MIN_SCALE   0
#define PIXELATE_POKEMON_SPRITE_MAX_SCALE   15
#define PIXELATE_POKEMON_SPRITE_VAR_TARGET  0
#define PIXELATE_POKEMON_SPRITE_VAR_STEP    1
#define PIXELATE_POKEMON_SPRITE_VAR_START_X 2
#define PIXELATE_POKEMON_SPRITE_VAR_START_Y 3

// -------------------------------------------------------------------
// Emitter Animation
// -------------------------------------------------------------------
typedef struct EmitterAnimationContext {
    int emitterID;
    s16 startDelay;
    s16 frames;
    int radius;
    Point2D offset;
    int mode;
    int startBattler;
    int endBattler;
    int frame; // Never actually used properly so doesn't do anything
    int skipFrames; // Number of steps/frames to skip before updating the emitter
    int maxFrames;
    int timer;
    int angle;
    BOOL curve;
    ParticleSystem *particleSys;
    SPLEmitter *emitter;
    BattleAnimScriptFuncCommon common;
    BattleAnimSpriteInfo unk_58[4];
    XYTransformContext transforms[2];
    ValueLerpContext unused;
} EmitterAnimationContext;

#define EMITTER_ANIMATION_VAR_EMITTER_ID  0
#define EMITTER_ANIMATION_VAR_OFFSET_X    1
#define EMITTER_ANIMATION_VAR_OFFSET_Y    2
#define EMITTER_ANIMATION_VAR_START_DELAY 3
#define EMITTER_ANIMATION_VAR_FRAMES      4
#define EMITTER_ANIMATION_VAR_RADIUS      5
#define EMITTER_ANIMATION_VAR_MODE        6
#define EMITTER_ANIMATION_VAR_PARAMS      7
#define EMITTER_ANIMATION_VAR_CURVE       8
// Vars for MoveEmitterViewportTop
#define EMITTER_ANIMATION_VAR_EMITTER_ID_ALT  0
#define EMITTER_ANIMATION_VAR_MODE_ALT        1
#define EMITTER_ANIMATION_VAR_TYPE_ALT        2
#define EMITTER_ANIMATION_VAR_FRAMES_ALT      3
#define EMITTER_ANIMATION_VAR_START_DELAY_ALT 4
#define EMITTER_ANIMATION_VAR_PARAMS_ALT      5

// -------------------------------------------------------------------
// Emitter Revolution
// -------------------------------------------------------------------
typedef struct EmitterRevolutionContext {
    int emitterID;
    int sx;
    int sy;
    int ex;
    int ey;
    int rx;
    int ry;
    int frames;
    int mode;
    int battler;
    int unused0[3];
    ParticleSystem *particleSys;
    SPLEmitter *emitter;
    BattleAnimScriptFuncCommon common;
    XYTransformContext revs;
    VecFx32 unused1;
    VecFx32 battlerPos;
} EmitterRevolutionContext;

#define EMITTER_REVOLUTION_VAR_EMITTER_ID      0
#define EMITTER_REVOLUTION_VAR_START_X         1
#define EMITTER_REVOLUTION_VAR_END_X           2
#define EMITTER_REVOLUTION_VAR_START_Y         3
#define EMITTER_REVOLUTION_VAR_END_Y           4
#define EMITTER_REVOLUTION_VAR_RADIUS_X        5
#define EMITTER_REVOLUTION_VAR_RADIUS_Y        6
#define EMITTER_REVOLUTION_VAR_FRAMES          7
#define EMITTER_REVOLUTION_VAR_MODE            8
#define EMITTER_REVOLUTION_VAR_PARTICLE_SYSTEM 9

// -------------------------------------------------------------------
// Offset and Animate Sprite
// -------------------------------------------------------------------
typedef struct OffsetAndAnimateSpriteContext {
    BattleAnimScriptFuncCommon common;
    ManagedSprite *sprite;
} OffsetAndAnimateSpriteContext;

#define OFFSET_AND_ANIMATE_SPRITE_VAR_OFFSET_X 0
#define OFFSET_AND_ANIMATE_SPRITE_VAR_OFFSET_Y 1

// -------------------------------------------------------------------
// Follow Me Sprite
// -------------------------------------------------------------------
typedef struct FollowMeSpriteContext {
    BattleAnimScriptFuncCommon common;
    ManagedSprite *sprite;
    ValueLerpContext tilt;
    int state;
} FollowMeSpriteContext;

enum FollowMeSpriteState {
    FOLLOW_ME_SPRITE_STATE_OSCILLATE = 0,
    FOLLOW_ME_SPRITE_STATE_TILT,
};

#define FOLLOW_ME_SPRITE_OFFSET_SWITCH_PRIO 0
#define FOLLOW_ME_SPRITE_OFFSET_END         255
#define FOLLOW_ME_SPRITE_TILT_ANGLE         DEG_TO_IDX(20)
#define FOLLOW_ME_SPRITE_TILT_FRAMES        4

// -------------------------------------------------------------------
// Fissure Sprite
// -------------------------------------------------------------------
typedef struct FissureSpriteContext {
    BattleAnimScriptFuncCommon common;
    ManagedSprite *sprite;
    ValueLerpContext unused;
} FissureSpriteContext;

#define FISSURE_SPRITE_CONTEST_X       72
#define FISSURE_SPRITE_CONTEST_Y       32
#define FISSURE_SPRITE_BATTLE_PLAYER_Y 126
#define FISSURE_SPRITE_BATTLE_ENEMY_Y  32

// -------------------------------------------------------------------
// Escape Item Sprite
// -------------------------------------------------------------------
typedef struct EscapeItemSpriteContext {
    BattleAnimScriptFuncCommon common;
    ManagedSprite *sprite;
    u8 spriteAlpha;
    u8 bgAlpha;
    XYTransformContext pos[2]; // linear, revs
} EscapeItemSpriteContext;

enum EscapeItemSpriteState {
    ESCAPE_ITEM_SPRITE_STATE_INIT = 0,
    ESCAPE_ITEM_SPRITE_STATE_MOVE,
    ESCAPE_ITEM_SPRITE_STATE_WAIT_FOR_ANIM,
    ESCAPE_ITEM_SPRITE_STATE_FADEOUT,
};

#define ESCAPE_ITEM_SPRITE_OFFSET_X    (-30)
#define ESCAPE_ITEM_SPRITE_OFFSET_Y    160
#define ESCAPE_ITEM_SPRITE_DEST_X      112
#define ESCAPE_ITEM_SPRITE_DEST_Y      112
#define ESCAPE_ITEM_SPRITE_MOVE_FRAMES 21
#define ESCAPE_ITEM_SPRITE_MOVE_RADIUS FX32_CONST(64)
#define ESCAPE_ITEM_SPRITE_MIN_ALPHA   0
#define ESCAPE_ITEM_SPRITE_MAX_ALPHA   16

// -------------------------------------------------------------------
// Set Pokemon Sprite Priority
// -------------------------------------------------------------------
typedef struct SetPokemonSpritePriorityContext {
    BattleAnimScriptFuncCommon common;
    ManagedSprite *sprite;
    int spriteID;
    int maxFrames;
    int bg;
    int spritePriority;
    int mode;
    int windowType;
    int stepCount;
    int sinkFullyStartFrame;
} SetPokemonSpritePriorityContext;

#define DARK_VOID_RANDOM_STEP_Y                         4
#define DARK_VOID_RANDOM_STEP_Y_L                       8
#define DARK_VOID_MAX_Y                                 130
#define DARK_VOID_SINK_FULLY_MIN_FRAME                  35
#define DARK_VOID_SINK_FULLY_RNG_FRAME                  5
#define SET_POKEMON_SPRITE_PRIORITY_VAR_SPRITE_ID       0
#define SET_POKEMON_SPRITE_PRIORITY_VAR_MAX_FRAMES      1
#define SET_POKEMON_SPRITE_PRIORITY_VAR_BG              2
#define SET_POKEMON_SPRITE_PRIORITY_VAR_SPRITE_PRIORITY 3
#define SET_POKEMON_SPRITE_PRIORITY_VAR_BATTLER         4
#define SET_POKEMON_SPRITE_PRIORITY_VAR_MODE            5
#define SET_POKEMON_SPRITE_PRIORITY_VAR_WINDOW_TYPE     6

// -------------------------------------------------------------------
// Render Pokemon Sprites
// -------------------------------------------------------------------
typedef struct RenderPokemonSpritesContext {
    BattleAnimScriptFuncCommon common;
    ManagedSprite *sprites[MAX_BATTLERS];
    int frames;
    int unused;
} RenderPokemonSpritesContext;

#define RENDER_POKEMON_SPRITES_DEFAULT_FRAMES 3
#define RENDER_POKEMON_SPRITES_VAR_FRAMES     0

// -------------------------------------------------------------------
// Scroll Switched Bg
// -------------------------------------------------------------------
typedef struct ScrollSwitchedBgContext {
    int timer;
    int frames;
    BattleAnimScriptFuncCommon common;
    BgScrollContext *bgScroll;
} ScrollSwitchedBgContext;

enum ScrollSwitchedBgState {
    SCROLL_SWITCHED_BG_STATE_INIT,
    SCROLL_SWITCHED_BG_STATE_SCROLL,
};

#define SCROLL_SWITCHED_BG_START_Y    0
#define SCROLL_SWITCHED_BG_END_Y      160
#define SCROLL_SWITCHED_BG_ANGLE_STEP DEG_TO_IDX(1)
#define SCROLL_SWITCHED_BG_AMPLITUDE  FX32_CONST(32)
#define SCROLL_SWITCHED_BG_SPEED      200
#define SCROLL_SWITCHED_BG_INIT_X     0
#define SCROLL_SWITCHED_BG_INIT_Y     0
#define SCROLL_SWITCHED_BG_VAR_FRAMES 0

int GetBattlerFromBattlerFlags(BattleAnimSystem *param0, int param1);

void ResetMonScale(PokemonSprite *sprite);

void BattleAnimTask_Shake(SysTask *task, void *param);

void BattleAnimScriptFunc_Shake(BattleAnimSystem *system);

void BattleAnimTask_ScrollCustomBg(SysTask *task, void *param);

void BattleAnimScriptFunc_ScrollCustomBg(BattleAnimSystem *system);

void BattleAnimTask_MuddyWater(SysTask *task, void *param);

void BattleAnimScriptFunc_MuddyWater(BattleAnimSystem *system);

void BattleAnimTask_RotateMon(SysTask *task, void *param);

void BattleAnimScriptFunc_RotateMon(BattleAnimSystem *system);

void BattleAnimTask_Submission(SysTask *task, void *param);

void BattleAnimScriptFunc_Submission(BattleAnimSystem *system);

void SwaggerSprite_StartPop(SwaggerSpriteContext *ctx, s16 x, s16 y);

BOOL SwaggerSprite_UpdatePop(SwaggerSpriteContext *ctx);

// Controls the two "angry vein" thingies
BOOL SwaggerSprite_UpdatePops(SwaggerSpriteContext *ctx);

void BattleAnimTask_SwaggerSprite(SysTask *task, void *param);

void BattleAnimSpriteFunc_Swagger(BattleAnimSystem *system, SpriteSystem *spriteSys, SpriteManager *spriteMan, ManagedSprite *sprite);

void BattleAnimTask_FadeBg(SysTask *task, void *param);

void BattleAnimScriptFunc_FadeBg(BattleAnimSystem *system);

void BattleAnimTask_FadeBattlerSprite(SysTask *task, void *param)
{
    FadeBattlerSpriteContext *ctx = param;

    switch (ctx->state) {
    case FADE_BATTLER_SPRITE_STATE_INIT:
        PokemonSprite_StartFade(ctx->sprite, 0, ctx->alpha, ctx->fadeDelay, ctx->color);
        ctx->state++;
        break;
    case FADE_BATTLER_SPRITE_STATE_FADE_IN:
        if (PokemonSprite_IsFadeActive(ctx->sprite) == FALSE) {
            ctx->state++;
        }
        break;
    case FADE_BATTLER_SPRITE_STATE_HOLD:
        if (ctx->holdDelay == 0) {
            ctx->state++;
        } else {
            ctx->holdDelay--;
            break;
        }
    case FADE_BATTLER_SPRITE_STATE_INIT_FADE_OUT:
        PokemonSprite_StartFade(ctx->sprite, ctx->alpha, 0, ctx->fadeDelay, ctx->color);
        ctx->state++;
        break;
    case FADE_BATTLER_SPRITE_STATE_FADE_OUT:
        if (PokemonSprite_IsFadeActive(ctx->sprite) == FALSE) {
            ctx->endDelay--;

            if (ctx->endDelay <= 0) {
                ctx->state++;
            } else {
                ctx->state = 0;
            }
        }
        break;
    case FADE_BATTLER_SPRITE_STATE_CLEANUP:
        Heap_Free(ctx);
        BattleAnimSystem_EndAnimTask(ctx->battleAnimSys, task);
        return;
    }
}

void BattleAnimScriptFunc_FadeBattlerSprite(BattleAnimSystem *system)
{
    FadeBattlerSpriteContext *ctx = BattleAnimUtil_Alloc(system, sizeof(FadeBattlerSpriteContext));
    ctx->battleAnimSys = system;
    ctx->sprite = NULL;

    int targetBattler;
    switch (BattleAnimSystem_GetScriptVar(system, FADE_BATTLER_SPRITE_VAR_TARGET)) {
    case BATTLE_ANIM_ATTACKER:
        ctx->sprite = BattleAnimSystem_GetBattlerSprite(ctx->battleAnimSys, BattleAnimSystem_GetAttacker(system));
        break;
    case BATTLE_ANIM_ATTACKER_PARTNER:
        if (BattleAnimSystem_IsDoubleBattle(system) == TRUE) {
            ctx->sprite = BattleAnimSystem_GetBattlerSprite(ctx->battleAnimSys, BattleAnimUtil_GetAlliedBattler(ctx->battleAnimSys, BattleAnimSystem_GetAttacker(ctx->battleAnimSys)));
        }
        break;
    case BATTLE_ANIM_DEFENDER:
        ctx->sprite = BattleAnimSystem_GetBattlerSprite(ctx->battleAnimSys, BattleAnimSystem_GetDefender(system));
        break;
    case BATTLE_ANIM_DEFENDER_PARTNER:
        if (BattleAnimSystem_IsDoubleBattle(system) == TRUE) {
            ctx->sprite = BattleAnimSystem_GetBattlerSprite(ctx->battleAnimSys, BattleAnimUtil_GetAlliedBattler(ctx->battleAnimSys, BattleAnimSystem_GetDefender(ctx->battleAnimSys)));
        }
        break;
    case BATTLE_ANIM_BATTLER_PLAYER_1: {
        targetBattler = BATTLER_NONE;

        for (int battler = BATTLER_PLAYER_1; battler < MAX_BATTLERS; battler++) {
            int type = BattleAnimSystem_GetBattlerType(system, battler);
            if (type == BATTLER_TYPE_SOLO_PLAYER || type == BATTLER_TYPE_PLAYER_SIDE_SLOT_1) {
                targetBattler = battler;
                break;
            }
        }

        if (targetBattler == BATTLER_NONE) {
            targetBattler = BATTLER_PLAYER_1;
        }

        ctx->sprite = BattleAnimSystem_GetBattlerSprite(ctx->battleAnimSys, targetBattler);
        break;
    }
    case BATTLE_ANIM_BATTLER_PLAYER_2: {
        targetBattler = BATTLER_NONE;

        for (int battler = BATTLER_PLAYER_1; battler < MAX_BATTLERS; battler++) {
            int type = BattleAnimSystem_GetBattlerType(system, battler);
            if (type == BATTLER_TYPE_PLAYER_SIDE_SLOT_2) {
                targetBattler = battler;
                break;
            }
        }

        if (targetBattler == BATTLER_NONE) {
            targetBattler = BATTLER_PLAYER_1;
        }

        ctx->sprite = BattleAnimSystem_GetBattlerSprite(ctx->battleAnimSys, targetBattler);
        break;
    }
    case BATTLE_ANIM_BATTLER_ENEMY_1: {
        targetBattler = BATTLER_NONE;

        for (int battler = BATTLER_PLAYER_1; battler < MAX_BATTLERS; battler++) {
            int type = BattleAnimSystem_GetBattlerType(system, battler);
            if (type == BATTLER_TYPE_SOLO_ENEMY || type == BATTLER_TYPE_ENEMY_SIDE_SLOT_1) {
                targetBattler = battler;
                break;
            }
        }

        if (targetBattler == BATTLER_NONE) {
            targetBattler = BATTLER_PLAYER_1;
        }

        ctx->sprite = BattleAnimSystem_GetBattlerSprite(ctx->battleAnimSys, targetBattler);
        break;
    }
    case BATTLE_ANIM_BATTLER_ENEMY_2: {
        targetBattler = BATTLER_NONE;

        for (int battler = BATTLER_PLAYER_1; battler < MAX_BATTLERS; battler++) {
            int type = BattleAnimSystem_GetBattlerType(system, battler);
            if (type == BATTLER_TYPE_ENEMY_SIDE_SLOT_2) {
                targetBattler = battler;
                break;
            }
        }

        if (targetBattler == BATTLER_NONE) {
            targetBattler = BATTLER_PLAYER_1;
        }

        ctx->sprite = BattleAnimSystem_GetBattlerSprite(ctx->battleAnimSys, targetBattler);
        break;
    }
    default:
        GF_ASSERT(FALSE);
        break;
    }

    if (ctx->sprite == NULL) {
        Heap_Free(ctx);
        return;
    }

    ctx->fadeDelay = BattleAnimSystem_GetScriptVar(system, FADE_BATTLER_SPRITE_VAR_FADE_STEP_FRAMES);
    ctx->endDelay = BattleAnimSystem_GetScriptVar(system, FADE_BATTLER_SPRITE_VAR_END_DELAY);
    ctx->color = BattleAnimSystem_GetScriptVar(system, FADE_BATTLER_SPRITE_VAR_COLOR);
    ctx->alpha = BattleAnimSystem_GetScriptVar(system, FADE_BATTLER_SPRITE_VAR_ALPHA);
    ctx->holdDelay = BattleAnimSystem_GetScriptVar(system, FADE_BATTLER_SPRITE_VAR_HOLD_FRAMES);

    BattleAnimSystem_StartAnimTask(ctx->battleAnimSys, BattleAnimTask_FadeBattlerSprite, ctx);
}

void BattleAnimTask_ScalePokemonSprite(SysTask *task, void *param)
{
    ScalePokemonSpriteContext *ctx = param;
    f32 scaleX, scaleY;
    BOOL active;

    switch (ctx->state) {
    case SCALE_POKEMON_SPRITE_STATE_INIT_SCALE:
        ScaleLerpContext_Init(
            &ctx->scale,
            ctx->startScale,
            ctx->refScale,
            ctx->endScale,
            SCALE_POKEMON_SPRITE_SCALE_FRAMES(ctx->scaleFrames));
        ScaleLerpContext_GetAffineScale(&ctx->scale, &scaleX, &scaleY);

        if (ctx->flip == TRUE) {
            scaleX = -scaleX;
        }

        ManagedSprite_SetAffineScale(ctx->sprite, scaleX, scaleY);
        ctx->state++;
        break;
    case SCALE_POKEMON_SPRITE_STATE_SCALE:
        active = ScaleLerpContext_Update(&ctx->scale);
        ScaleLerpContext_GetAffineScale(&ctx->scale, &scaleX, &scaleY);

        if (ctx->flip == TRUE) {
            scaleX = -scaleX;
        }

        ManagedSprite_SetAffineScale(ctx->sprite, scaleX, scaleY);

        if (active) {
            BattleAnimUtil_SetSpriteAnchoredPosition(
                ctx->sprite,
                ctx->baseY,
                ctx->battlerHeight,
                ctx->scale.data[XY_PARAM_CUR_Y],
                BATTLE_ANIM_ANCHOR_BOTTOM);
        } else {
            ctx->state++;
        }
        break;
    case SCALE_POKEMON_SPRITE_STATE_INIT_RESTORE:
        ScaleLerpContext_Init(
            &ctx->scale,
            ctx->endScale,
            ctx->refScale,
            ctx->startScale,
            SCALE_POKEMON_SPRITE_RESTORE_FRAMES(ctx->scaleFrames));
        ctx->state++;
        break;
    case SCALE_POKEMON_SPRITE_STATE_RESTORE:
        active = ScaleLerpContext_Update(&ctx->scale);
        ScaleLerpContext_GetAffineScale(&ctx->scale, &scaleX, &scaleY);

        if (ctx->flip == TRUE) {
            scaleX = -scaleX;
        }

        ManagedSprite_SetAffineScale(ctx->sprite, scaleX, scaleY);

        if (active) {
            BattleAnimUtil_SetSpriteAnchoredPosition(
                ctx->sprite,
                ctx->baseY,
                ctx->battlerHeight,
                ctx->scale.data[XY_PARAM_CUR_Y],
                BATTLE_ANIM_ANCHOR_BOTTOM);
        } else {
            ctx->cycles--;

            if (ctx->cycles <= 0) {
                ctx->state++;
            } else {
                ctx->state = SCALE_POKEMON_SPRITE_STATE_INIT_SCALE;
            }
        }
        break;
    case SCALE_POKEMON_SPRITE_STATE_CLEANUP:
        Heap_Free(ctx);
        BattleAnimSystem_EndAnimTask(ctx->battleAnimSys, task);
        return;
    }

    SpriteSystem_DrawSprites(ctx->pokemonSpriteManager);
}

void BattleAnimScriptFunc_ScalePokemonSprite(BattleAnimSystem *system)
{
    ScalePokemonSpriteContext *ctx = BattleAnimUtil_Alloc(system, sizeof(ScalePokemonSpriteContext));
    ctx->battleAnimSys = system;
    ctx->pokemonSpriteManager = BattleAnimSystem_GetPokemonSpriteManager(ctx->battleAnimSys);

    PokemonSprite *battlerSprite;
    if (BattleAnimSystem_GetScriptVar(system, SCALE_POKEMON_SPRITE_VAR_TARGET) == BATTLER_ROLE_ATTACKER) {
        battlerSprite = BattleAnimSystem_GetBattlerSprite(ctx->battleAnimSys, BattleAnimSystem_GetAttacker(system));
        ctx->battlerHeight = BattleAnimSystem_GetBattlerSpriteOffset(ctx->battleAnimSys, BattleAnimSystem_GetAttacker(ctx->battleAnimSys));
    } else {
        battlerSprite = BattleAnimSystem_GetBattlerSprite(ctx->battleAnimSys, BattleAnimSystem_GetDefender(ctx->battleAnimSys));
        ctx->battlerHeight = BattleAnimSystem_GetBattlerSpriteOffset(ctx->battleAnimSys, BattleAnimSystem_GetDefender(ctx->battleAnimSys));
    }

    ctx->baseY = PokemonSprite_GetAttribute(battlerSprite, MON_SPRITE_Y_CENTER);
    ctx->baseY -= PokemonSprite_GetAttribute(battlerSprite, MON_SPRITE_SHADOW_HEIGHT);
    ctx->spriteAlpha = BattleAnimSystem_GetScriptVar(system, SCALE_POKEMON_SPRITE_VAR_SPRITE_ALPHA);
    ctx->startScale = BattleAnimSystem_GetScriptVar(system, SCALE_POKEMON_SPRITE_VAR_START_SCALE);
    ctx->endScale = BattleAnimSystem_GetScriptVar(system, SCALE_POKEMON_SPRITE_VAR_END_SCALE);
    ctx->refScale = BattleAnimSystem_GetScriptVar(system, SCALE_POKEMON_SPRITE_VAR_REF_SCALE);
    ctx->cycles = BattleAnimSystem_GetScriptVar(system, SCALE_POKEMON_SPRITE_VAR_CYCLES);
    ctx->scaleFrames = BattleAnimSystem_GetScriptVar(system, SCALE_POKEMON_SPRITE_VAR_FRAMES);
    ctx->sprite = BattleAnimSystem_GetPokemonSprite(ctx->battleAnimSys, BattleAnimSystem_GetScriptVar(system, SCALE_POKEMON_SPRITE_VAR_SPRITE));

    ManagedSprite_SetPriority(ctx->sprite, BATTLE_ANIM_HW_SPRITE_PRIORITY);
    ManagedSprite_SetExplicitPriority(ctx->sprite, BATTLE_ANIM_HW_SPRITE_EXP_PRIORITY);
    ManagedSprite_SetExplicitOamMode(ctx->sprite, GX_OAM_MODE_XLU);
    ManagedSprite_SetAffineOverwriteMode(ctx->sprite, AFFINE_OVERWRITE_MODE_DOUBLE);

    BattleAnimUtil_SetSpriteBgBlending(ctx->battleAnimSys, ctx->spriteAlpha, SCALE_POKEMON_SPRITE_BG_ALPHA - ctx->spriteAlpha);
    BattleAnimSystem_StartAnimTask(ctx->battleAnimSys, BattleAnimTask_ScalePokemonSprite, ctx);

    int battlerRole = BattleAnimSystem_GetScriptVar(system, SCALE_POKEMON_SPRITE_VAR_TARGET);
    if (battlerRole == BATTLER_ROLE_ATTACKER) {
        battlerRole = BATTLER_ROLE_ATTACKER;
    } else {
        battlerRole = BATTLER_ROLE_DEFENDER;
    }

    if (BattleAnimSystem_ShouldBattlerSpriteBeFlipped(ctx->battleAnimSys, battlerRole) == TRUE) {
        ctx->flip = TRUE;
    }
}

void BattleAnimTask_ScaleBattlerSprite(SysTask *task, void *param)
{
    ScaleBattlerSpriteContext *ctx = param;

    switch (ctx->state) {
    case SCALE_BATTLER_SPRITE_STATE_INIT_SCALE:
        ScaleLerpContext_InitXY(
            &ctx->scale,
            ctx->startX,
            ctx->endX,
            ctx->startY,
            ctx->endY,
            ctx->reference,
            SCALE_POKEMON_SPRITE_SCALE_FRAMES(ctx->scaleFrames));
        ScaleLerpContext_UpdateAndApplyToMon(&ctx->scale, ctx->monSprite);
        ctx->state++;
        break;
    case SCALE_BATTLER_SPRITE_STATE_SCALE:
        if (ScaleLerpContext_UpdateXYAndApplyToMon(&ctx->scale, ctx->monSprite)) {
            BattleAnimUtil_SetPokemonSpriteAnchoredPosition(
                ctx->monSprite,
                ctx->battlerY,
                ctx->battlerSpriteHeight,
                ctx->scale.data[XY_PARAM_CUR_Y],
                BATTLE_ANIM_ANCHOR_BOTTOM);
        } else {
            ctx->state++;
        }
        break;
    case SCALE_BATTLER_SPRITE_STATE_HOLD:
        if (ctx->hold == 0) {
            ctx->state++;
        } else {
            // BUG: Because the initial hold value isn't saved anywhere, the hold
            // will only apply to the first cycle.
            ctx->hold--;
            break;
        }
    case SCALE_BATTLER_SPRITE_STATE_INIT_RESTORE:
        ScaleLerpContext_InitXY(
            &ctx->scale,
            ctx->endX,
            ctx->startX,
            ctx->endY,
            ctx->startY,
            ctx->reference,
            SCALE_POKEMON_SPRITE_RESTORE_FRAMES(ctx->scaleFrames));
        ScaleLerpContext_UpdateXYAndApplyToMon(&ctx->scale, ctx->monSprite);
        ctx->state++;
        break;
    case SCALE_BATTLER_SPRITE_STATE_RESTORE:
        if (ScaleLerpContext_UpdateXYAndApplyToMon(&ctx->scale, ctx->monSprite)) {
            BattleAnimUtil_SetPokemonSpriteAnchoredPosition(
                ctx->monSprite,
                ctx->battlerY,
                ctx->battlerSpriteHeight,
                ctx->scale.data[XY_PARAM_CUR_Y],
                BATTLE_ANIM_ANCHOR_BOTTOM);
        } else {
            ctx->cycles--;

            if (ctx->cycles <= 0) {
                ctx->state++;
            } else {
                ctx->state = SCALE_BATTLER_SPRITE_STATE_INIT_SCALE;
            }
        }
        break;
    case SCALE_BATTLER_SPRITE_STATE_CLEANUP:
        ResetMonScale(ctx->monSprite);
        Heap_Free(ctx);
        BattleAnimSystem_EndAnimTask(ctx->battleAnimSys, task);
        return;
    }
}

void BattleAnimScriptFunc_ScaleBattlerSprite(BattleAnimSystem *system)
{
    BattleAnimSpriteInfo sprites[MAX_BATTLERS];
    int spriteCount;

    ScaleBattlerSpriteContext *ctx = BattleAnimUtil_Alloc(system, sizeof(ScaleBattlerSpriteContext));
    ctx->battleAnimSys = system;

    switch (BattleAnimSystem_GetScriptVar(system, SCALE_BATTLER_SPRITE_VAR_TARGET)) {
    case BATTLE_ANIM_BATTLER_SPRITE_ATTACKER:
    case BATTLE_ANIM_BATTLER_SPRITE_ATTACKER_PARTNER:
        ctx->battlerSpriteHeight = BattleAnimSystem_GetBattlerSpriteOffset(
            ctx->battleAnimSys,
            BattleAnimSystem_GetAttacker(ctx->battleAnimSys));
        BattleAnimUtil_GetBattlerSprites(
            ctx->battleAnimSys,
            BattleAnimSystem_GetScriptVar(system, SCALE_BATTLER_SPRITE_VAR_TARGET),
            sprites,
            &spriteCount);

        ctx->monSprite = sprites[0].monSprite;
        break;
    case BATTLE_ANIM_BATTLER_SPRITE_DEFENDER:
    case BATTLE_ANIM_BATTLER_SPRITE_DEFENDER_PARTNER:
        ctx->battlerSpriteHeight = BattleAnimSystem_GetBattlerSpriteOffset(
            ctx->battleAnimSys,
            BattleAnimSystem_GetDefender(ctx->battleAnimSys));
        BattleAnimUtil_GetBattlerSprites(
            ctx->battleAnimSys,
            BattleAnimSystem_GetScriptVar(system, SCALE_BATTLER_SPRITE_VAR_TARGET),
            sprites,
            &spriteCount);

        ctx->monSprite = sprites[0].monSprite;
        break;
    case BATTLE_ANIM_BATTLER_PLAYER_1: {
        int battler = BATTLER_NONE;

        for (int i = 0; i < MAX_BATTLERS; i++) {
            int type = BattleAnimSystem_GetBattlerType(system, i);
            if (type == BATTLER_TYPE_SOLO_PLAYER || type == BATTLER_TYPE_PLAYER_SIDE_SLOT_1) {
                battler = i;
                break;
            }
        }

        if (battler == BATTLER_NONE) {
            battler = BATTLER_PLAYER_1;
        }

        ctx->monSprite = BattleAnimSystem_GetBattlerSprite(ctx->battleAnimSys, battler);
        break;
    }
    case BATTLE_ANIM_BATTLER_PLAYER_2: {
        int battler = BATTLER_NONE;

        for (int i = 0; i < MAX_BATTLERS; i++) {
            int type = BattleAnimSystem_GetBattlerType(system, i);
            if (type == BATTLER_TYPE_PLAYER_SIDE_SLOT_2) {
                battler = i;
                break;
            }
        }

        if (battler == BATTLER_NONE) {
            battler = BATTLER_PLAYER_1;
        }

        ctx->monSprite = BattleAnimSystem_GetBattlerSprite(ctx->battleAnimSys, battler);
        break;
    }
    case BATTLE_ANIM_BATTLER_ENEMY_1: {
        int battler = BATTLER_NONE;

        for (int i = 0; i < MAX_BATTLERS; i++) {
            int type = BattleAnimSystem_GetBattlerType(system, i);
            if (type == BATTLER_TYPE_SOLO_ENEMY || type == BATTLER_TYPE_ENEMY_SIDE_SLOT_1) {
                battler = i;
                break;
            }
        }

        if (battler == BATTLER_NONE) {
            battler = BATTLER_PLAYER_1;
        }

        ctx->monSprite = BattleAnimSystem_GetBattlerSprite(ctx->battleAnimSys, battler);
        break;
    }
    case BATTLE_ANIM_BATTLER_ENEMY_2: {
        int battler = BATTLER_NONE;

        for (int i = 0; i < MAX_BATTLERS; i++) {
            int type = BattleAnimSystem_GetBattlerType(system, i);
            if (type == BATTLER_TYPE_ENEMY_SIDE_SLOT_2) {
                battler = i;
                break;
            }
        }

        if (battler == BATTLER_NONE) {
            battler = BATTLER_PLAYER_1;
        }

        ctx->monSprite = BattleAnimSystem_GetBattlerSprite(ctx->battleAnimSys, battler);
        break;
    }
    }

    if (ctx->monSprite == NULL) {
        Heap_Free(ctx);
        return;
    }

    ctx->battlerY = PokemonSprite_GetAttribute(ctx->monSprite, MON_SPRITE_Y_CENTER);
    ctx->battlerSpriteHeight = PokemonSprite_GetAttribute(ctx->monSprite, MON_SPRITE_SHADOW_HEIGHT);
    ctx->battlerSpriteHeight += 16;

    ctx->startX = BattleAnimSystem_GetScriptVar(system, SCALE_BATTLER_SPRITE_VAR_START_X);
    ctx->endX = BattleAnimSystem_GetScriptVar(system, SCALE_BATTLER_SPRITE_VAR_END_X);
    ctx->startY = BattleAnimSystem_GetScriptVar(system, SCALE_BATTLER_SPRITE_VAR_START_Y);
    ctx->endY = BattleAnimSystem_GetScriptVar(system, SCALE_BATTLER_SPRITE_VAR_END_Y);
    ctx->reference = BattleAnimSystem_GetScriptVar(system, SCALE_BATTLER_SPRITE_VAR_REFERENCE);
    ctx->cycles = BattleAnimSystem_GetScriptVar(system, SCALE_BATTLER_SPRITE_VAR_HOLD_CYCLES);
    ctx->scaleFrames = BattleAnimSystem_GetScriptVar(system, SCALE_BATTLER_SPRITE_VAR_FRAMES);
    ctx->cycles = SCALE_BATTLER_SPRITE_CYCLES(BattleAnimSystem_GetScriptVar(system, SCALE_BATTLER_SPRITE_VAR_HOLD_CYCLES));
    ctx->hold = SCALE_BATTLER_SPRITE_HOLD(BattleAnimSystem_GetScriptVar(system, SCALE_BATTLER_SPRITE_VAR_HOLD_CYCLES));

    SysTask *task = BattleAnimSystem_StartAnimTask(ctx->battleAnimSys, BattleAnimTask_ScaleBattlerSprite, ctx);
    BattleAnimTask_ScaleBattlerSprite(task, ctx);
}

void BattleAnimTask_AlphaFadePokemonSprite(SysTask *task, void *param)
{
    AlphaFadePokemonSpriteContext *ctx = param;

    if (AlphaFadeContext_IsDone(&ctx->alpha)) {
        Heap_Free(ctx);
        BattleAnimSystem_EndAnimTask(ctx->battleAnimSys, task);
    } else {
        SpriteSystem_DrawSprites(ctx->pokemonSpriteManager);
    }
}

void BattleAnimScriptFunc_AlphaFadePokemonSprite(BattleAnimSystem *system)
{
    AlphaFadePokemonSpriteContext *ctx = BattleAnimUtil_Alloc(system, sizeof(AlphaFadePokemonSpriteContext));

    ctx->battleAnimSys = system;
    ctx->pokemonSpriteManager = BattleAnimSystem_GetPokemonSpriteManager(ctx->battleAnimSys);

    int targets = BattleAnimSystem_GetScriptVar(system, ALPHA_FADE_POKEMON_SPRITE_VAR_TARGETS);

    for (int i = 0; i < MAX_BATTLERS; i++) {
        if (targets & BATTLE_ANIM_MON_SPRITE_F(i)) {
            ManagedSprite *sprite = BattleAnimSystem_GetPokemonSprite(ctx->battleAnimSys, i);
            ManagedSprite_SetExplicitOamMode(sprite, GX_OAM_MODE_XLU);
        }
    }

    int spriteStartAlpha = BattleAnimSystem_GetScriptVar(system, ALPHA_FADE_POKEMON_SPRITE_VAR_SPRITE_START_ALPHA);
    int bgStartAlpha = BattleAnimSystem_GetScriptVar(system, ALPHA_FADE_POKEMON_SPRITE_VAR_BG_START_ALPHA);

    BattleAnimUtil_SetSpriteBgBlending(ctx->battleAnimSys, spriteStartAlpha, bgStartAlpha);
    AlphaFadeContext_Init(
        &ctx->alpha,
        spriteStartAlpha,
        BattleAnimSystem_GetScriptVar(system, ALPHA_FADE_POKEMON_SPRITE_VAR_SPRITE_END_ALPHA),
        bgStartAlpha,
        BattleAnimSystem_GetScriptVar(system, ALPHA_FADE_POKEMON_SPRITE_VAR_BG_END_ALPHA),
        BattleAnimSystem_GetScriptVar(system, ALPHA_FADE_POKEMON_SPRITE_VAR_FRAMES));

    BattleAnimSystem_StartAnimTask(ctx->battleAnimSys, BattleAnimTask_AlphaFadePokemonSprite, ctx);
}

void BattleAnimScriptFunc_HideBattler(BattleAnimSystem *system)
{
    int i; // required to match
    BOOL hide = BattleAnimSystem_GetScriptVar(system, HIDE_BATTLER_VAR_HIDE);

    // BUG: spriteInfo should really be an array here so you can pass in multiple sprites at once.
    int spriteCount;
    BattleAnimSpriteInfo spriteInfo;
    BattleAnimUtil_GetBattlerSprites(
        system,
        BattleAnimSystem_GetScriptVar(system, HIDE_BATTLER_VAR_TARGET),
        &spriteInfo,
        &spriteCount);

    for (i = 0; i < spriteCount; i++) {
        if (BattleAnimSystem_IsBattlerSemiInvulnerable(system, spriteInfo.battler) == TRUE && hide == FALSE) {
            continue;
        }

        PokemonSprite_SetAttribute(spriteInfo.monSprite, MON_SPRITE_HIDE, hide);
    }
}

void BattleAnimTask_BlinkAttacker(SysTask *task, void *param)
{
    BlinkAttackerContext *ctx = param;

    if (ctx->timer >= ctx->interval) {
        if (ctx->count == 0) {
            PokemonSprite_SetAttribute(ctx->spriteInfo.monSprite, MON_SPRITE_HIDE, FALSE);
            Heap_Free(ctx);
            BattleAnimSystem_EndAnimTask(ctx->battleAnimSys, task);
        } else {
            BOOL hide = PokemonSprite_GetAttribute(ctx->spriteInfo.monSprite, MON_SPRITE_HIDE);
            PokemonSprite_SetAttribute(ctx->spriteInfo.monSprite, MON_SPRITE_HIDE, hide ^ 1);
            ctx->count--;
            ctx->timer = 0;
        }
    } else {
        ctx->timer++;
    }
}

void BattleAnimScriptFunc_BlinkAttacker(BattleAnimSystem *system)
{
    BlinkAttackerContext *ctx = BattleAnimUtil_Alloc(system, sizeof(BlinkAttackerContext));

    ctx->battleAnimSys = system;
    ctx->count = BattleAnimSystem_GetScriptVar(system, BLINK_ATTACKER_VAR_COUNT) * 2;
    ctx->interval = BattleAnimSystem_GetScriptVar(system, BLINK_ATTACKER_VAR_INTERVAL);

    BattleAnimSystem_GetCommonData(system, &ctx->common);
    ctx->spriteInfo.monSprite = BattleAnimSystem_GetBattlerSprite(system, BattleAnimSystem_GetAttacker(system));
    BattleAnimSystem_StartAnimTask(ctx->battleAnimSys, BattleAnimTask_BlinkAttacker, ctx);
}

void BattleAnimTask_MoveBattlerX(SysTask *task, void *param)
{
    MoveBattlerXContext *ctx = param;

    switch (ctx->common.state) {
    case MOVE_BATTLER_X_STATE_INIT:
        PosLerpContext_Init(
            &ctx->pos,
            ctx->spriteInfo.pos.x,
            ctx->spriteInfo.pos.x + ctx->offset,
            ctx->spriteInfo.pos.y,
            ctx->spriteInfo.pos.y,
            ctx->frames);
        ctx->common.state++;
        break;
    case MOVE_BATTLER_X_STATE_MOVE:
        if (PosLerpContext_Update(&ctx->pos) == FALSE) {
            ctx->common.state++;
        }

        PokemonSprite_SetAttribute(ctx->spriteInfo.monSprite, MON_SPRITE_X_CENTER, ctx->pos.x);
        break;
    default:
        BattleAnimSystem_EndAnimTask(ctx->battleAnimSys, task);
        Heap_Free(ctx);
        break;
    }
}

void BattleAnimScriptFunc_MoveBattlerX(BattleAnimSystem *system)
{
    MoveBattlerXContext *ctx = BattleAnimUtil_Alloc(system, sizeof(MoveBattlerXContext));

    ctx->battleAnimSys = system;
    ctx->frames = BattleAnimSystem_GetScriptVar(system, MOVE_BATTLER_X_VAR_FRAMES);
    ctx->offset = BattleAnimSystem_GetScriptVar(system, MOVE_BATTLER_X_VAR_OFFSET);
    int target = BattleAnimSystem_GetScriptVar(system, MOVE_BATTLER_X_VAR_TARGET);
    int battler = BATTLER_NONE;

    switch (target) {
    case BATTLE_ANIM_BATTLER_SPRITE_ATTACKER:
        battler = BattleAnimSystem_GetAttacker(system);
        break;
    case BATTLE_ANIM_BATTLER_SPRITE_ATTACKER_PARTNER:
        if (BattleAnimSystem_IsDoubleBattle(system) == TRUE) {
            battler = BattleAnimUtil_GetAlliedBattler(system, BattleAnimSystem_GetAttacker(system));
        }
        break;
    case BATTLE_ANIM_BATTLER_SPRITE_DEFENDER:
        battler = BattleAnimSystem_GetDefender(system);
        break;
    case BATTLE_ANIM_BATTLER_SPRITE_DEFENDER_PARTNER:
        if (BattleAnimSystem_IsDoubleBattle(system) == TRUE) {
            battler = BattleAnimUtil_GetAlliedBattler(system, BattleAnimSystem_GetDefender(system));
        }
        break;
    default:
        GF_ASSERT(FALSE);
        break;
    }

    if (battler == BATTLER_NONE) {
        Heap_Free(ctx);
        return;
    }

    BattleAnimSystem_GetCommonData(system, &ctx->common);
    ctx->spriteInfo.monSprite = BattleAnimSystem_GetBattlerSprite(system, battler);

    BattleAnimUtil_GetMonSpritePos(ctx->spriteInfo.monSprite, &ctx->spriteInfo.pos);

    int dir = BattleAnimUtil_GetTransformDirectionX(system, battler);
    if (dir > 0) {
        ctx->offset *= +1;
    } else {
        ctx->offset *= -1;
    }

    BattleAnimSystem_StartAnimTask(ctx->battleAnimSys, BattleAnimTask_MoveBattlerX, ctx);
}

void BattleAnimTask_MoveBattlerX2(SysTask *task, void *param)
{
    MoveBattlerX2Context *ctx = param;

    switch (ctx->common.state) {
    case MOVE_BATTLER_X_STATE_INIT:
        if (ctx->spriteInfo.monSprite == NULL) {
            ctx->common.state = 0xFF;
            break;
        }

        PosLerpContext_Init(
            &ctx->pos,
            ctx->spriteInfo.pos.x,
            ctx->spriteInfo.pos.x + ctx->offset,
            ctx->spriteInfo.pos.y,
            ctx->spriteInfo.pos.y,
            ctx->frames);
        ctx->common.state++;
    case MOVE_BATTLER_X_STATE_MOVE:
        if (PosLerpContext_Update(&ctx->pos) == FALSE) {
            ctx->common.state++;
        }

        PokemonSprite_SetAttribute(ctx->spriteInfo.monSprite, MON_SPRITE_X_CENTER, ctx->pos.x);
        break;
    default:
        BattleAnimSystem_EndAnimTask(ctx->battleAnimSys, task);
        Heap_Free(ctx);
        break;
    }
}

void BattleAnimScriptFunc_MoveBattlerX2(BattleAnimSystem *system)
{
    MoveBattlerX2Context *ctx = BattleAnimUtil_Alloc(system, sizeof(MoveBattlerX2Context));

    ctx->battleAnimSys = system;
    ctx->frames = BattleAnimSystem_GetScriptVar(system, MOVE_BATTLER_X_VAR_FRAMES);
    ctx->offset = BattleAnimSystem_GetScriptVar(system, MOVE_BATTLER_X_VAR_OFFSET);
    int target = BattleAnimSystem_GetScriptVar(system, MOVE_BATTLER_X_VAR_TARGET);
    BattleAnimSystem_GetCommonData(system, &ctx->common);

    int battler = BATTLER_NONE;

    switch (target) {
    case BATTLE_ANIM_BATTLER_SPRITE_ATTACKER:
        battler = BattleAnimSystem_GetAttacker(system);
        break;
    case BATTLE_ANIM_BATTLER_SPRITE_ATTACKER_PARTNER:
        if (BattleAnimSystem_IsDoubleBattle(system) == TRUE) {
            battler = BattleAnimUtil_GetAlliedBattler(system, BattleAnimSystem_GetAttacker(system));
        }
        break;
    case BATTLE_ANIM_BATTLER_SPRITE_DEFENDER:
        battler = BattleAnimSystem_GetDefender(system);
        break;
    case BATTLE_ANIM_BATTLER_SPRITE_DEFENDER_PARTNER:
        if (BattleAnimSystem_IsDoubleBattle(system) == TRUE) {
            battler = BattleAnimUtil_GetAlliedBattler(system, BattleAnimSystem_GetDefender(system));
        }
        break;
    default:
        GF_ASSERT(FALSE);
        break;
    }

    if (battler == BATTLER_NONE) {
        Heap_Free(ctx);
        return;
    }

    ctx->spriteInfo.monSprite = BattleAnimSystem_GetBattlerSprite(system, battler);
    BattleAnimUtil_GetMonSpritePos(ctx->spriteInfo.monSprite, &ctx->spriteInfo.pos);

    int dir = BattleAnimUtil_GetTransformDirectionX(system, battler);
    if (dir > 0) {
        ctx->offset *= +1;
    } else {
        ctx->offset *= -1;
    }

    // Required to match
    if (BattleAnimSystem_IsContest(system) == TRUE) {
        UNUSED(FALSE);
    }

    SysTask *task = BattleAnimSystem_StartAnimTask(ctx->battleAnimSys, BattleAnimTask_MoveBattlerX2, ctx);
    BattleAnimTask_MoveBattlerX2(task, ctx);
}

void BattleAnimTask_ShakeAndScaleAttacker(SysTask *task, void *param)
{
    ShakeAndScaleAttackerContext *ctx = param;

    switch (ctx->state) {
    case SHAKE_AND_SCALE_ATTACKER_STATE_SCALE_1:
        if (ScaleLerpContext_Update(&ctx->scale) == TRUE) {
            ShakeContext_Update(&ctx->shake);

            PokemonSprite_SetAttribute(ctx->sprite, MON_SPRITE_SCALE_X, ctx->scale.x);
            PokemonSprite_SetAttribute(ctx->sprite, MON_SPRITE_SCALE_Y, ctx->scale.y);
            PokemonSprite_AddAttribute(ctx->sprite, MON_SPRITE_X_CENTER, ctx->shake.x);

            s16 offset = BattleAnimUtil_GetGroundAnchoredScaleOffset(ctx->spriteY, ctx->spriteHeight, ctx->scale.data[XY_PARAM_CUR_Y]);
            PokemonSprite_SetAttribute(ctx->sprite, MON_SPRITE_Y_CENTER, ctx->spriteY + offset);
        } else {
            ctx->state++;
        }
        break;
    case SHAKE_AND_SCALE_ATTACKER_STATE_HOLD:
        if (++ctx->timer > ctx->holdFrames) {
            ScaleLerpContext_Init(
                &ctx->scale,
                BattleAnimSystem_GetScriptVar(ctx->battleAnimSys, SHAKE_AND_SCALE_ATTACKER_VAR_SCALE_1),
                BASE_SCALE_XY,
                BattleAnimSystem_GetScriptVar(ctx->battleAnimSys, SHAKE_AND_SCALE_ATTACKER_VAR_SCALE_2),
                BattleAnimSystem_GetScriptVar(ctx->battleAnimSys, SHAKE_AND_SCALE_ATTACKER_VAR_FRAMES_2));
            ctx->state++;
        }
        break;
    case SHAKE_AND_SCALE_ATTACKER_STATE_SCALE_2:
        if (ScaleLerpContext_Update(&ctx->scale) == TRUE) {
            PokemonSprite_SetAttribute(ctx->sprite, MON_SPRITE_SCALE_X, ctx->scale.x);
            PokemonSprite_SetAttribute(ctx->sprite, MON_SPRITE_SCALE_Y, ctx->scale.y);
            s16 offset = BattleAnimUtil_GetGroundAnchoredScaleOffset(ctx->spriteY, ctx->spriteHeight, ctx->scale.data[XY_PARAM_CUR_Y]);
            PokemonSprite_SetAttribute(ctx->sprite, MON_SPRITE_Y_CENTER, ctx->spriteY + offset);
        } else {
            ctx->state++;
        }
        break;
    case SHAKE_AND_SCALE_ATTACKER_STATE_WAIT:
        if (ScaleLerpContext_Update(&ctx->scale) == TRUE) {
            PokemonSprite_SetAttribute(ctx->sprite, MON_SPRITE_SCALE_X, ctx->scale.x);
            PokemonSprite_SetAttribute(ctx->sprite, MON_SPRITE_SCALE_Y, ctx->scale.y);

            s16 offset = BattleAnimUtil_GetGroundAnchoredScaleOffset(ctx->spriteY, ctx->spriteHeight, ctx->scale.data[XY_PARAM_CUR_Y]);
            PokemonSprite_SetAttribute(ctx->sprite, MON_SPRITE_Y_CENTER, ctx->spriteY + offset);
        } else {
            PokemonSprite_SetAttribute(ctx->sprite, MON_SPRITE_SCALE_X, MON_AFFINE_SCALE(1));
            PokemonSprite_SetAttribute(ctx->sprite, MON_SPRITE_SCALE_Y, MON_AFFINE_SCALE(1));
            PokemonSprite_SetAttribute(ctx->sprite, MON_SPRITE_Y_CENTER, ctx->spriteY);
            ctx->state++;
        }
        break;
    default:
        BattleAnimSystem_EndAnimTask(ctx->battleAnimSys, task);
        Heap_Free(ctx);
        break;
    }
}

void BattleAnimScriptFunc_ShakeAndScaleAttacker(BattleAnimSystem *system)
{
    ShakeAndScaleAttackerContext *ctx = Heap_Alloc(BattleAnimSystem_GetHeapID(system), sizeof(ShakeAndScaleAttackerContext));

    ctx->unused1 = 0;
    ctx->state = SHAKE_AND_SCALE_ATTACKER_STATE_SCALE_1;
    ctx->battleAnimSys = system;
    ctx->sprite = BattleAnimSystem_GetBattlerSprite(ctx->battleAnimSys, BattleAnimSystem_GetAttacker(ctx->battleAnimSys));
    ctx->timer = 0;
    ctx->holdFrames = BattleAnimSystem_GetScriptVar(system, SHAKE_AND_SCALE_ATTACKER_VAR_HOLD_FRAMES);
    ctx->spriteY = PokemonSprite_GetAttribute(ctx->sprite, MON_SPRITE_Y_CENTER);
    ctx->spriteHeight = BattleAnimSystem_GetBattlerSpriteOffset(ctx->battleAnimSys, BattleAnimSystem_GetAttacker(ctx->battleAnimSys));

    ScaleLerpContext_Init(
        &ctx->scale,
        BASE_SCALE_XY,
        BASE_SCALE_XY,
        BattleAnimSystem_GetScriptVar(system, SHAKE_AND_SCALE_ATTACKER_VAR_SCALE_1),
        BattleAnimSystem_GetScriptVar(system, SHAKE_AND_SCALE_ATTACKER_VAR_FRAMES_1));

    ShakeContext_Init(
        &ctx->shake,
        SHAKE_AND_SCALE_ATTACKER_EXTENT_X,
        SHAKE_AND_SCALE_ATTACKER_EXTENT_Y,
        SHAKE_AND_SCALE_ATTACKER_INTERVAL,
        SHAKE_AND_SCALE_ATTACKER_AMOUNT);

    BattleAnimSystem_StartAnimTask(ctx->battleAnimSys, BattleAnimTask_ShakeAndScaleAttacker, ctx);
}

void BattleAnimTask_ShakeAndScaleAttacker2(SysTask *task, void *param)
{
    ShakeAndScaleAttacker2Context *ctx = param;

    switch (ctx->state) {
    case SHAKE_AND_SCALE_ATTACKER_2_STATE_SCALE_1:
        if (ScaleLerpContext_UpdateXY(&ctx->scale) == TRUE) {
            ShakeContext_Update(&ctx->shake);

            PokemonSprite_SetAttribute(ctx->sprite, MON_SPRITE_SCALE_X, ctx->scale.x);
            PokemonSprite_SetAttribute(ctx->sprite, MON_SPRITE_SCALE_Y, ctx->scale.y);
            PokemonSprite_AddAttribute(ctx->sprite, MON_SPRITE_X_CENTER, ctx->shake.x);

            s16 offset = BattleAnimUtil_GetGroundAnchoredScaleOffset(ctx->posY, ctx->spriteOffset, ctx->scale.data[XY_PARAM_CUR_Y]);
            PokemonSprite_SetAttribute(ctx->sprite, MON_SPRITE_Y_CENTER, ctx->posY + offset);
        } else {
            ctx->state++;
        }
        break;
    case SHAKE_AND_SCALE_ATTACKER_2_STATE_HOLD:
        if (++ctx->timer > ctx->holdFrames) {
            s16 sx = SHAKE_AND_SCALE_ATTACKER_START(ctx->scale2X);
            s16 ex = SHAKE_AND_SCALE_ATTACKER_END(ctx->scale2X);
            s16 sy = SHAKE_AND_SCALE_ATTACKER_START(ctx->scale2Y);
            s16 ey = SHAKE_AND_SCALE_ATTACKER_END(ctx->scale2Y);

            ScaleLerpContext_InitXY(&ctx->scale, sx, ex, sy, ey, BASE_SCALE_XY, ctx->scale2Frames);

            ctx->state++;
        }
        break;
    case SHAKE_AND_SCALE_ATTACKER_2_STATE_SCALE_2:
        if (ScaleLerpContext_UpdateXY(&ctx->scale) == TRUE) {
            PokemonSprite_SetAttribute(ctx->sprite, MON_SPRITE_SCALE_X, ctx->scale.x);
            PokemonSprite_SetAttribute(ctx->sprite, MON_SPRITE_SCALE_Y, ctx->scale.y);

            s16 offset = BattleAnimUtil_GetGroundAnchoredScaleOffset(ctx->posY, ctx->spriteOffset, ctx->scale.data[XY_PARAM_CUR_Y]);
            PokemonSprite_SetAttribute(ctx->sprite, MON_SPRITE_Y_CENTER, ctx->posY + offset);
        } else {
            ctx->state++;
        }
        break;
    case SHAKE_AND_SCALE_ATTACKER_2_STATE_WAIT:
        if (ScaleLerpContext_UpdateXY(&ctx->scale) == TRUE) {
            PokemonSprite_SetAttribute(ctx->sprite, MON_SPRITE_SCALE_X, ctx->scale.x);
            PokemonSprite_SetAttribute(ctx->sprite, MON_SPRITE_SCALE_Y, ctx->scale.y);

            s16 offset = BattleAnimUtil_GetGroundAnchoredScaleOffset(ctx->posY, ctx->spriteOffset, ctx->scale.data[XY_PARAM_CUR_Y]);
            PokemonSprite_SetAttribute(ctx->sprite, MON_SPRITE_Y_CENTER, ctx->posY + offset);
        } else {
            PokemonSprite_SetAttribute(ctx->sprite, MON_SPRITE_SCALE_X, MON_AFFINE_SCALE(1));
            PokemonSprite_SetAttribute(ctx->sprite, MON_SPRITE_SCALE_Y, MON_AFFINE_SCALE(1));
            PokemonSprite_SetAttribute(ctx->sprite, MON_SPRITE_Y_CENTER, ctx->posY);
            ctx->state++;
        }
        break;
    default:
        BattleAnimSystem_EndAnimTask(ctx->battleAnimSys, task);
        Heap_Free(ctx);
        break;
    }
}

void BattleAnimScriptFunc_ShakeAndScaleAttacker2(BattleAnimSystem *system)
{
    ShakeAndScaleAttacker2Context *ctx = Heap_Alloc(BattleAnimSystem_GetHeapID(system), sizeof(ShakeAndScaleAttacker2Context));

    ctx->unused1 = 0;
    ctx->state = SHAKE_AND_SCALE_ATTACKER_2_STATE_SCALE_1;
    ctx->battleAnimSys = system;
    ctx->sprite = BattleAnimSystem_GetBattlerSprite(ctx->battleAnimSys, BattleAnimSystem_GetAttacker(ctx->battleAnimSys));
    ctx->timer = 0;
    ctx->holdFrames = BattleAnimSystem_GetScriptVar(system, SHAKE_AND_SCALE_ATTACKER_2_VAR_HOLD_FRAMES);
    ctx->scale2X = BattleAnimSystem_GetScriptVar(ctx->battleAnimSys, SHAKE_AND_SCALE_ATTACKER_2_VAR_SCALE_2_X);
    ctx->scale2Y = BattleAnimSystem_GetScriptVar(ctx->battleAnimSys, SHAKE_AND_SCALE_ATTACKER_2_VAR_SCALE_2_Y);
    ctx->scale2Frames = BattleAnimSystem_GetScriptVar(ctx->battleAnimSys, SHAKE_AND_SCALE_ATTACKER_2_VAR_SCALE_2_FRAMES);

    BattleAnimUtil_GetBattlerDefaultPos2(system, BattleAnimSystem_GetAttacker(ctx->battleAnimSys), NULL, &ctx->posY);

    ctx->spriteOffset = BattleAnimSystem_GetBattlerSpriteOffset(ctx->battleAnimSys, BattleAnimSystem_GetAttacker(ctx->battleAnimSys));
    ctx->posY += ctx->spriteOffset;

    // Need to be declared like this because of the decl order
    s16 sx, sy, ex, ey;
    sx = SHAKE_AND_SCALE_ATTACKER_START(BattleAnimSystem_GetScriptVar(system, SHAKE_AND_SCALE_ATTACKER_2_VAR_SCALE_1_X));
    ex = SHAKE_AND_SCALE_ATTACKER_END(BattleAnimSystem_GetScriptVar(system, SHAKE_AND_SCALE_ATTACKER_2_VAR_SCALE_1_X));
    sy = SHAKE_AND_SCALE_ATTACKER_START(BattleAnimSystem_GetScriptVar(system, SHAKE_AND_SCALE_ATTACKER_2_VAR_SCALE_1_Y));
    ey = SHAKE_AND_SCALE_ATTACKER_END(BattleAnimSystem_GetScriptVar(system, SHAKE_AND_SCALE_ATTACKER_2_VAR_SCALE_1_Y));

    ScaleLerpContext_InitXY(
        &ctx->scale,
        sx,
        ex,
        sy,
        ey,
        BASE_SCALE_XY,
        BattleAnimSystem_GetScriptVar(system, SHAKE_AND_SCALE_ATTACKER_2_VAR_SCALE_1_FRAMES));
    ShakeContext_Init(
        &ctx->shake,
        SHAKE_AND_SCALE_ATTACKER_2_EXTENT_X,
        SHAKE_AND_SCALE_ATTACKER_2_EXTENT_Y,
        SHAKE_AND_SCALE_ATTACKER_2_INTERVAL,
        SHAKE_AND_SCALE_ATTACKER_2_AMOUNT);

    BattleAnimSystem_StartAnimTask(ctx->battleAnimSys, BattleAnimTask_ShakeAndScaleAttacker2, ctx);
}

void BattleAnimTask_Superpower(SysTask *task, void *param)
{
    SuperpowerContext *ctx = param;

    GX_SetVisibleWnd(GX_WNDMASK_NONE);
    BattleAnimSystem_UnloadBaseBg(ctx->common.battleAnimSys, BATTLE_BG_BASE);
    BattleAnimSystem_EndAnimTask(ctx->common.battleAnimSys, task);
    Heap_Free(ctx);
}

void BattleAnimScriptFunc_Superpower(BattleAnimSystem *system)
{
    SuperpowerContext *ctx = BattleAnimUtil_Alloc(system, sizeof(SuperpowerContext));
    UNUSED(BattleAnimSystem_GetScriptVar(system, 0));

    BattleAnimSystem_GetCommonData(system, &ctx->common);
    BattleAnimSystem_LoadBaseBg(ctx->common.battleAnimSys, BATTLE_BG_BASE);

    ctx->sprite = BattleAnimSystem_GetPokemonSprite(ctx->common.battleAnimSys, BATTLE_ANIM_MON_SPRITE_0);

    ManagedSprite_SetExplicitOamMode(ctx->sprite, GX_OAM_MODE_OBJWND);
    ManagedSprite_SetAffineOverwriteMode(ctx->sprite, AFFINE_OVERWRITE_MODE_DOUBLE);
    ManagedSprite_SetAffineScale(ctx->sprite, 1.2f, 1.2f);

    GX_SetVisibleWnd(GX_WNDMASK_OW);
    G2_SetWndOutsidePlane(BATTLE_BG_WNDMASK_3D | BATTLE_BG_WNDMASK_WINDOW | BATTLE_BG_WNDMASK_EFFECT | GX_WND_PLANEMASK_OBJ, FALSE);
    G2_SetWndOBJInsidePlane(BATTLE_BG_WNDMASK_3D | BATTLE_BG_WNDMASK_WINDOW | BATTLE_BG_WNDMASK_BASE, FALSE);

    BattleAnimSystem_StartAnimTask(ctx->common.battleAnimSys, BattleAnimTask_Superpower, ctx);
}

void BattleAnimTask_MoveBattler(SysTask *task, void *param)
{
    MoveBattlerContext *ctx = param;

    switch (ctx->common.state) {
    case MOVE_BATTLER_STATE_INIT:
        PosLerpContext_Init(
            &ctx->pos,
            ctx->spriteInfo.pos.x,
            ctx->spriteInfo.pos.x + ctx->offsetX,
            ctx->spriteInfo.pos.y,
            ctx->spriteInfo.pos.y + ctx->offsetY,
            ctx->frames);
        ctx->common.state++;
    case MOVE_BATTLER_STATE_MOVE:
        if (PosLerpContext_Update(&ctx->pos) == FALSE) {
            ctx->common.state++;
        }

        PokemonSprite_SetAttribute(ctx->spriteInfo.monSprite, MON_SPRITE_X_CENTER, ctx->pos.x);
        PokemonSprite_SetAttribute(ctx->spriteInfo.monSprite, MON_SPRITE_Y_CENTER, ctx->pos.y);
        break;
    default:
        BattleAnimSystem_EndAnimTask(ctx->battleAnimSys, task);
        Heap_Free(ctx);
        break;
    }
}

void BattleAnimScriptFunc_MoveBattler(BattleAnimSystem *system)
{
    MoveBattlerContext *ctx = BattleAnimUtil_Alloc(system, sizeof(MoveBattlerContext));

    ctx->battleAnimSys = system;
    ctx->frames = BattleAnimSystem_GetScriptVar(system, MOVE_BATTLER_VAR_FRAMES);
    ctx->offsetX = BattleAnimSystem_GetScriptVar(system, MOVE_BATTLER_VAR_OFFSET_X);
    ctx->offsetY = BattleAnimSystem_GetScriptVar(system, MOVE_BATTLER_VAR_OFFSET_Y);
    int target = BattleAnimSystem_GetScriptVar(system, MOVE_BATTLER_VAR_TARGET);

    BattleAnimSystem_GetCommonData(system, &ctx->common);
    int battler = BATTLER_NONE;

    switch (target) {
    case BATTLE_ANIM_BATTLER_SPRITE_ATTACKER:
        battler = BattleAnimSystem_GetAttacker(system);
        break;
    case BATTLE_ANIM_BATTLER_SPRITE_ATTACKER_PARTNER:
        if (BattleAnimSystem_IsDoubleBattle(system) == TRUE) {
            battler = BattleAnimUtil_GetAlliedBattler(system, BattleAnimSystem_GetAttacker(system));
        }
        break;
    case BATTLE_ANIM_BATTLER_SPRITE_DEFENDER:
        battler = BattleAnimSystem_GetDefender(system);
        break;
    case BATTLE_ANIM_BATTLER_SPRITE_DEFENDER_PARTNER:
        if (BattleAnimSystem_IsDoubleBattle(system) == TRUE) {
            battler = BattleAnimUtil_GetAlliedBattler(system, BattleAnimSystem_GetDefender(system));
        }
        break;
    default:
        GF_ASSERT(FALSE);
        break;
    }

    if (battler == BATTLER_NONE) {
        Heap_Free(ctx);
        return;
    }

    ctx->spriteInfo.monSprite = BattleAnimSystem_GetBattlerSprite(system, battler);
    if (ctx->spriteInfo.monSprite == NULL) {
        Heap_Free(ctx);
        return;
    }

    BattleAnimUtil_GetMonSpritePos(ctx->spriteInfo.monSprite, &ctx->spriteInfo.pos);

    int dir = BattleAnimUtil_GetTransformDirectionX(system, battler);
    if (dir > 0) {
        ctx->offsetX *= +1;
        ctx->offsetY *= +1;
    } else {
        ctx->offsetX *= -1;
        ctx->offsetY *= -1;
    }

    if (BattleAnimSystem_IsContest(system) == TRUE) {
        ctx->offsetY *= -1;
    }

    SysTask *task = BattleAnimSystem_StartAnimTask(ctx->battleAnimSys, BattleAnimTask_MoveBattler, ctx);
    BattleAnimTask_MoveBattler(task, ctx);
}

void BattleAnimTask_RevolveBattler(SysTask *task, void *param)
{
    RevolveBattlerContext *ctx = param;

    BOOL ative = RevolutionContext_UpdateAndApplyToMon(&ctx->revs, ctx->spriteInfo.pos.x, ctx->spriteInfo.pos.y, ctx->spriteInfo.monSprite);
    if (ative == FALSE) {
        PokemonSprite_SetAttribute(ctx->spriteInfo.monSprite, MON_SPRITE_X_CENTER, ctx->spriteInfo.pos.x);
        PokemonSprite_SetAttribute(ctx->spriteInfo.monSprite, MON_SPRITE_Y_CENTER, ctx->spriteInfo.pos.y + REVOLUTION_CONTEXT_OVAL_RADIUS_Y_INT);
        BattleAnimSystem_EndAnimTask(ctx->common.battleAnimSys, task);
        Heap_Free(ctx);
    }
}

void BattleAnimScriptFunc_RevolveBattler(BattleAnimSystem *system)
{
    RevolveBattlerContext *ctx = BattleAnimUtil_Alloc(system, sizeof(RevolveBattlerContext));
    BattleAnimSystem_GetCommonData(system, &ctx->common);

    int spriteCount;
    BattleAnimUtil_GetBattlerSprites(system, BattleAnimSystem_GetScriptVar(system, REVOLVE_BATTLER_VAR_TARGET), &ctx->spriteInfo, &spriteCount);

    ctx->spriteInfo.pos.y -= REVOLUTION_CONTEXT_OVAL_RADIUS_Y_INT;

    RevolutionContext_InitOvalRevolutions(
        &ctx->revs,
        BattleAnimSystem_GetScriptVar(system, REVOLVE_BATTLER_VAR_REVS),
        BattleAnimSystem_GetScriptVar(system, REVOLVE_BATTLER_VAR_FRAMES_PER_REV));

    ctx->revs.data[XY_PARAM_REV_RADIUS_X] /= 2;
    ctx->revs.data[XY_PARAM_REV_RADIUS_Y] /= 2;

    BattleAnimSystem_StartAnimTask(ctx->common.battleAnimSys, BattleAnimTask_RevolveBattler, ctx);
}

void BattleAnimTask_MoveBattlerOffScreen(SysTask *task, void *param)
{
    MoveBattlerOffScreenContext *ctx = param;

    switch (ctx->common.state) {
    case 0:
        if (PosLerpContext_Update(&ctx->pos) == FALSE) {
            ctx->common.state++;
        }

        PokemonSprite_SetAttribute(ctx->spriteInfo.monSprite, MON_SPRITE_X_CENTER, ctx->pos.x);
        PokemonSprite_SetAttribute(ctx->spriteInfo.monSprite, MON_SPRITE_Y_CENTER, ctx->pos.y);
        break;
    default:
        BattleAnimSystem_EndAnimTask(ctx->common.battleAnimSys, task);
        Heap_Free(ctx);
        break;
    }
}

void BattleAnimScriptFunc_MoveBattlerOffScreen(BattleAnimSystem *system)
{
    // Need to be declared here to match
    int target, battler, frames;

    MoveBattlerOffScreenContext *ctx = BattleAnimUtil_Alloc(system, sizeof(MoveBattlerOffScreenContext));
    BattleAnimSystem_GetCommonData(system, &ctx->common);

    target = BattleAnimSystem_GetScriptVar(system, MOVE_BATTLER_OFF_SCREEN_VAR_TARGET);
    frames = BattleAnimSystem_GetScriptVar(system, MOVE_BATTLER_OFF_SCREEN_VAR_FRAMES);

    switch (target) {
    case BATTLE_ANIM_ATTACKER:
        battler = BattleAnimSystem_GetAttacker(system);
        break;
    case BATTLE_ANIM_ATTACKER_PARTNER:
        battler = BattleAnimUtil_GetAlliedBattler(system, BattleAnimSystem_GetAttacker(system));
        break;
    case BATTLE_ANIM_DEFENDER:
        battler = BattleAnimSystem_GetDefender(system);
        break;
    case BATTLE_ANIM_DEFENDER_PARTNER:
        battler = BattleAnimUtil_GetAlliedBattler(system, BattleAnimSystem_GetDefender(system));
        break;
    default:
        GF_ASSERT(FALSE);
        break;
    }

    BattleAnimUtil_GetBattlerDefaultPos(system, battler, &ctx->unused);

    int spriteCount;
    BattleAnimUtil_GetBattlerSprites(system, target, &ctx->spriteInfo, &spriteCount);

    ctx->destPos.x = 0;
    ctx->destPos.y = 0;

    if (BattleAnimUtil_GetBattlerSide(ctx->common.battleAnimSys, battler) == BTLSCR_PLAYER) {
        ctx->destPos.x = -MON_SPRITE_FRAME_WIDTH;
    } else {
        ctx->destPos.x = HW_LCD_WIDTH + MON_SPRITE_FRAME_WIDTH;
    }

    PosLerpContext_Init(&ctx->pos, ctx->spriteInfo.pos.x, ctx->destPos.x, ctx->spriteInfo.pos.y, ctx->spriteInfo.pos.y, frames);
    BattleAnimSystem_StartAnimTask(ctx->common.battleAnimSys, BattleAnimTask_MoveBattlerOffScreen, ctx);
}

void BattleAnimScriptFunc_MoveBattlerOnOrOffScreen(BattleAnimSystem *system)
{
    int mode, battler, count;
    MoveBattlerOffScreenContext *ctx = BattleAnimUtil_Alloc(system, sizeof(MoveBattlerOffScreenContext));

    BattleAnimSystem_GetCommonData(system, &ctx->common);

    mode = BattleAnimSystem_GetScriptVar(system, MOVE_BATTLER_ON_OR_OFF_SCREEN_VAR_MODE);
    int target = BattleAnimSystem_GetScriptVar(system, MOVE_BATTLER_ON_OR_OFF_SCREEN_VAR_TARGET);
    int frames = BattleAnimSystem_GetScriptVar(system, MOVE_BATTLER_ON_OR_OFF_SCREEN_VAR_FRAMES);

    switch (target) {
    case BATTLE_ANIM_ATTACKER:
        battler = BattleAnimSystem_GetAttacker(system);
        break;
    case BATTLE_ANIM_ATTACKER_PARTNER:
        battler = BattleAnimUtil_GetAlliedBattler(system, BattleAnimSystem_GetAttacker(system));
        break;
    case BATTLE_ANIM_DEFENDER:
        battler = BattleAnimSystem_GetDefender(system);
        break;
    case BATTLE_ANIM_DEFENDER_PARTNER:
        battler = BattleAnimUtil_GetAlliedBattler(system, BattleAnimSystem_GetDefender(system));
        break;
    default:
        GF_ASSERT(FALSE);
        break;
    }

    BattleAnimUtil_GetBattlerDefaultPos(system, battler, &ctx->unused);
    BattleAnimUtil_GetBattlerSprites(system, target, &ctx->spriteInfo, &count);

    ctx->destPos.x = 0;
    ctx->destPos.y = 0;

    if (BattleAnimUtil_GetBattlerSide(ctx->common.battleAnimSys, battler) == BTLSCR_PLAYER) {
        ctx->destPos.x = -MON_SPRITE_FRAME_WIDTH;
    } else {
        ctx->destPos.x = HW_LCD_WIDTH + MON_SPRITE_FRAME_WIDTH;
    }

    if (mode == MOVE_BATTLER_OFF_SCREEN) {
        PosLerpContext_Init(&ctx->pos, ctx->spriteInfo.pos.x, ctx->destPos.x, ctx->spriteInfo.pos.y, ctx->spriteInfo.pos.y, frames);
    } else {
        s16 battlerX = BattleAnimUtil_GetBattlerPos(system, battler, BATTLE_ANIM_POSITION_MON_X);
        PosLerpContext_Init(&ctx->pos, ctx->destPos.x, battlerX, ctx->spriteInfo.pos.y, ctx->spriteInfo.pos.y, frames);
    }

    BattleAnimSystem_StartAnimTask(ctx->common.battleAnimSys, BattleAnimTask_MoveBattlerOffScreen, ctx);
}

#define MOVE_BATTLER_TO_DEFAULT_POS_VAR_TARGET 0

void BattleAnimScriptFunc_MoveBattlerToDefaultPos(BattleAnimSystem *system)
{
    // Need to be declared here to match
    int battler, count;
    Point2D destPos;
    BattleAnimSpriteInfo spriteInfo;

    int target = BattleAnimSystem_GetScriptVar(system, MOVE_BATTLER_TO_DEFAULT_POS_VAR_TARGET);

    switch (target) {
    case BATTLE_ANIM_ATTACKER:
        battler = BattleAnimSystem_GetAttacker(system);
        break;
    case BATTLE_ANIM_ATTACKER_PARTNER:
        battler = BattleAnimUtil_GetAlliedBattler(system, BattleAnimSystem_GetAttacker(system));
        break;
    case BATTLE_ANIM_DEFENDER:
        battler = BattleAnimSystem_GetDefender(system);
        break;
    case BATTLE_ANIM_DEFENDER_PARTNER:
        battler = BattleAnimUtil_GetAlliedBattler(system, BattleAnimSystem_GetDefender(system));
        break;
    default:
        GF_ASSERT(FALSE);
        break;
    }

    BattleAnimUtil_GetBattlerDefaultPos(system, battler, &destPos);
    BattleAnimUtil_GetBattlerSprites(system, target, &spriteInfo, &count);

    s16 height = BattleAnimSystem_GetBattlerSpriteOffset(system, battler);
    PokemonSprite_SetAttribute(spriteInfo.monSprite, MON_SPRITE_X_CENTER, destPos.x);
    PokemonSprite_SetAttribute(spriteInfo.monSprite, MON_SPRITE_Y_CENTER, destPos.y + height);
}

void BattleAnimTask_FadePokemonSprite(SysTask *task, void *param)
{
    FadePokemonSpriteContext *ctx = param;

    if (PaletteFadeContext_IsActive(ctx->paletteFade) == FALSE) {
        PaletteFadeContext_Free(ctx->paletteFade);
        BattleAnimSystem_EndAnimTask(ctx->common.battleAnimSys, task);
        Heap_Free(ctx);
    }
}

void BattleAnimScriptFunc_FadePokemonSprite(BattleAnimSystem *system)
{
    FadePokemonSpriteContext *ctx = BattleAnimUtil_Alloc(system, sizeof(FadePokemonSpriteContext));
    BattleAnimSystem_GetCommonData(system, &ctx->common);

    int target = BattleAnimSystem_GetScriptVar(system, FADE_POKEMON_SPRITE_VAR_TARGET);
    int stepFrames = BattleAnimSystem_GetScriptVar(system, FADE_POKEMON_SPRITE_VAR_STEP_FRAMES);
    int step = BattleAnimSystem_GetScriptVar(system, FADE_POKEMON_SPRITE_VAR_STEP_SIZE);
    int startFrac = BattleAnimSystem_GetScriptVar(system, FADE_POKEMON_SPRITE_VAR_START_FRAC);
    int endFrac = BattleAnimSystem_GetScriptVar(system, FADE_POKEMON_SPRITE_VAR_END_FRAC);
    int color = BattleAnimSystem_GetScriptVar(system, FADE_POKEMON_SPRITE_VAR_COLOR);

    int count;
    BattleAnimUtil_GetPokemonSprites(system, target, &ctx->spriteInfo, &count);

    int palDest = PlttTransfer_GetPlttOffset(Sprite_GetPaletteProxy(ctx->spriteInfo.hwSprite->sprite), NNS_G2D_VRAM_TYPE_2DMAIN);
    ctx->paletteFade = PaletteFadeContext_New(
        ctx->common.paletteData,
        BattleAnimSystem_GetHeapID(system),
        PLTTBUF_MAIN_OBJ,
        PLTT_DEST(palDest),
        PALETTE_SIZE,
        stepFrames,
        step,
        startFrac,
        endFrac,
        color,
        FADE_POKEMON_SPRITE_TASK_PRIORITY);

    BattleAnimSystem_StartAnimTask(ctx->common.battleAnimSys, BattleAnimTask_FadePokemonSprite, ctx);
}

void BattleAnimTask_BattlerPartialDrawTest(SysTask *task, void *param)
{
    BattlerPartialDrawTestContext *ctx = param;

    switch (ctx->common.state) {
    case 0: {
        if (++ctx->timer < ctx->stepFrames) {
            return;
        }

        ctx->timer = 0;

        if (ctx->mode == 0) {
            if (ctx->drawHeight < 0) {
                ctx->drawHeight = 0;
            }

            if (ctx->drawHeight == 0) {
                ctx->common.state++;
            }
        } else {
            if (ctx->drawHeight > MON_SPRITE_FRAME_HEIGHT) {
                ctx->drawHeight = MON_SPRITE_FRAME_HEIGHT;
            }

            if (ctx->drawHeight == MON_SPRITE_FRAME_HEIGHT) {
                ctx->common.state++;
            }
        }

        PokemonSprite_SetAttribute(ctx->spriteInfo.monSprite, MON_SPRITE_DRAW_HEIGHT, ctx->drawHeight);
        PokemonSprite_SetAttribute(ctx->spriteInfo.monSprite, MON_SPRITE_Y_CENTER, ctx->y);

        ctx->y -= ctx->step;
        ctx->drawHeight += ctx->step;
        break;
    }
    default:
        ResetMonScale(ctx->spriteInfo.monSprite);
        BattleAnimSystem_EndAnimTask(ctx->common.battleAnimSys, task);
        Heap_Free(ctx);
        break;
    }
}

void BattleAnimScriptFunc_BattlerPartialDrawTest(BattleAnimSystem *system)
{
    BattlerPartialDrawTestContext *ctx = BattleAnimUtil_Alloc(system, sizeof(BattlerPartialDrawTestContext));
    BattleAnimSystem_GetCommonData(system, &ctx->common);

    int target = BattleAnimSystem_GetScriptVar(system, BATTLER_PARTIAL_DRAW_TEST_VAR_TARGET);

    int count;
    BattleAnimUtil_GetBattlerSprites(system, target, &ctx->spriteInfo, &count);

    int battler;
    switch (target) {
    case BATTLE_ANIM_ATTACKER:
        battler = BattleAnimSystem_GetAttacker(system);
        break;
    case BATTLE_ANIM_ATTACKER_PARTNER:
        battler = BattleAnimUtil_GetAlliedBattler(system, BattleAnimSystem_GetAttacker(system));
        break;
    case BATTLE_ANIM_DEFENDER:
        battler = BattleAnimSystem_GetDefender(system);
        break;
    case BATTLE_ANIM_DEFENDER_PARTNER:
        battler = BattleAnimUtil_GetAlliedBattler(system, BattleAnimSystem_GetDefender(system));
        break;
    default:
        GF_ASSERT(FALSE);
        break;
    }

    ctx->mode = BattleAnimSystem_GetScriptVar(system, BATTLER_PARTIAL_DRAW_TEST_VAR_MODE);
    if (ctx->mode == 0) {
        ctx->y = PokemonSprite_GetAttribute(ctx->spriteInfo.monSprite, MON_SPRITE_Y_CENTER);
        ctx->drawHeight = MON_SPRITE_FRAME_HEIGHT - PokemonSprite_GetAttribute(ctx->spriteInfo.monSprite, MON_SPRITE_DRAW_HEIGHT);
        ctx->unused = BattleAnimSystem_GetScriptVar(system, BATTLER_PARTIAL_DRAW_TEST_VAR_UNUSED);
        ctx->step = BattleAnimSystem_GetScriptVar(system, BATTLER_PARTIAL_DRAW_TEST_VAR_STEP);
        ctx->step *= -1;
    } else {
        ctx->y = PokemonSprite_GetAttribute(ctx->spriteInfo.monSprite, MON_SPRITE_Y_CENTER);
        ctx->drawHeight = PokemonSprite_GetAttribute(ctx->spriteInfo.monSprite, MON_SPRITE_DRAW_HEIGHT);
        ctx->unused = BattleAnimSystem_GetScriptVar(system, BATTLER_PARTIAL_DRAW_TEST_VAR_UNUSED);
        ctx->step = BattleAnimSystem_GetScriptVar(system, BATTLER_PARTIAL_DRAW_TEST_VAR_STEP);
    }

    ctx->xOffset = 0;
    ctx->yOffset = 0;
    ctx->width = MON_SPRITE_FRAME_WIDTH;
    ctx->height = MON_SPRITE_FRAME_HEIGHT - BattleAnimSystem_GetBattlerSpriteOffset(system, battler);
    ctx->stepFrames = BattleAnimSystem_GetScriptVar(system, BATTLER_PARTIAL_DRAW_TEST_VAR_STEP_FRAMES);
    ctx->timer = 0;

    PokemonSprite_SetPartialDraw(ctx->spriteInfo.monSprite, ctx->xOffset, ctx->yOffset, ctx->width, ctx->height);

    BattleAnimSystem_StartAnimTask(ctx->common.battleAnimSys, BattleAnimTask_BattlerPartialDrawTest, ctx);
}

int GetBattlerFromBattlerFlags(BattleAnimSystem *system, int battlerFlags)
{
    int battler = BATTLER_PLAYER_1;

    switch (battlerFlags) {
    case BATTLE_ANIM_ATTACKER:
        battler = BattleAnimSystem_GetAttacker(system);
        break;
    case BATTLE_ANIM_ATTACKER_PARTNER:
        battler = BattleAnimUtil_GetAlliedBattler(system, BattleAnimSystem_GetAttacker(system));
        break;
    case BATTLE_ANIM_DEFENDER:
        battler = BattleAnimSystem_GetDefender(system);
        break;
    case BATTLE_ANIM_DEFENDER_PARTNER:
        battler = BattleAnimUtil_GetAlliedBattler(system, BattleAnimSystem_GetDefender(system));
        break;
    default:
        GF_ASSERT(FALSE);
        break;
    }

    return battler;
}

void BattleAnimTask_BattlerPartialDrawAppear(SysTask *task, void *param)
{
    BattlerPartialDrawContext *ctx = param;

    switch (ctx->common.state) {
    case BATTLE_PARTIAL_DRAW_STATE_DRAW:
        if (++ctx->timer < ctx->stepInterval) {
            break;
        }

        ctx->timer = 0;
        ctx->y += ctx->step;
        PokemonSprite_SetAttribute(ctx->spriteInfo.monSprite, MON_SPRITE_Y_CENTER, ctx->y);
        ctx->yOffset -= ctx->step;

        if (ctx->yOffset > ctx->height) {
            ctx->yOffset = ctx->height;
            ctx->common.state++;
        }

        PokemonSprite_SetAttribute(ctx->spriteInfo.monSprite, MON_SPRITE_DRAW_HEIGHT, ctx->yOffset);
        break;
    case BATTLE_PARTIAL_DRAW_STATE_CLEANUP:
        PokemonSprite_SetAttribute(ctx->spriteInfo.monSprite, MON_SPRITE_PARTIAL_DRAW, FALSE);
        PokemonSprite_SetAttribute(ctx->spriteInfo.monSprite, MON_SPRITE_Y_CENTER, ctx->baseY);
        PokemonSprite_SetAttribute(ctx->spriteInfo.monSprite, MON_SPRITE_DRAW_HEIGHT, ctx->height);
        ResetMonScale(ctx->spriteInfo.monSprite);
        BattleAnimSystem_EndAnimTask(ctx->common.battleAnimSys, task);
        Heap_Free(ctx);
        break;
    }
}

void BattleAnimTask_BattlerPartialDrawDisappear(SysTask *task, void *param)
{
    BattlerPartialDrawContext *ctx = param;

    switch (ctx->common.state) {
    case BATTLE_PARTIAL_DRAW_STATE_DRAW:
        if (++ctx->timer < ctx->stepInterval) {
            break;
        }

        ctx->timer = 0;
        ctx->y += ctx->step;
        PokemonSprite_SetAttribute(ctx->spriteInfo.monSprite, MON_SPRITE_Y_CENTER, ctx->y);
        ctx->yOffset -= ctx->step;

        if (ctx->yOffset < 0) {
            ctx->yOffset = 0;
            ctx->common.state++;
        }

        PokemonSprite_SetAttribute(ctx->spriteInfo.monSprite, MON_SPRITE_DRAW_HEIGHT, ctx->yOffset);
        break;
    case BATTLE_PARTIAL_DRAW_STATE_CLEANUP:
        PokemonSprite_SetAttribute(ctx->spriteInfo.monSprite, MON_SPRITE_PARTIAL_DRAW, FALSE);
        PokemonSprite_SetAttribute(ctx->spriteInfo.monSprite, MON_SPRITE_Y_CENTER, ctx->baseY);
        PokemonSprite_SetAttribute(ctx->spriteInfo.monSprite, MON_SPRITE_DRAW_HEIGHT, ctx->height);
        ResetMonScale(ctx->spriteInfo.monSprite);
        BattleAnimSystem_EndAnimTask(ctx->common.battleAnimSys, task);
        Heap_Free(ctx);
        break;
    }
}

void BattleAnimTask_BattlerPartialDrawSketch(SysTask *task, void *param)
{
    BattlerPartialDrawContext *ctx = param;

    switch (ctx->common.state) {
    case BATTLE_PARTIAL_DRAW_STATE_DRAW:
        if (++ctx->timer < ctx->stepInterval) {
            break;
        }

        ctx->timer = 0;
        ctx->yOffset -= ctx->step;
        ctx->height += ctx->step;

        if (ctx->yOffset < 0) {
            ctx->yOffset = 0;
            ctx->common.state++;
        }

        PokemonSprite_SetPartialDraw(ctx->spriteInfo.monSprite, 0, ctx->yOffset, MON_SPRITE_FRAME_WIDTH, ctx->height);
        break;
    case BATTLE_PARTIAL_DRAW_STATE_CLEANUP:
        PokemonSprite_SetAttribute(ctx->spriteInfo.monSprite, MON_SPRITE_PARTIAL_DRAW, FALSE);
        ResetMonScale(ctx->spriteInfo.monSprite);
        BattleAnimSystem_EndAnimTask(ctx->common.battleAnimSys, task);
        Heap_Free(ctx);
        break;
    }
}

void BattleAnimScriptFunc_BattlerPartialDraw(BattleAnimSystem *system)
{
    BattlerPartialDrawContext *ctx = BattleAnimUtil_Alloc(system, sizeof(BattlerPartialDrawContext));
    BattleAnimSystem_GetCommonData(system, &ctx->common);

    ctx->step = BattleAnimSystem_GetScriptVar(system, BATTLER_PARTIAL_DRAW_VAR_STEP_SIZE);
    ctx->stepInterval = BattleAnimSystem_GetScriptVar(system, BATTLER_PARTIAL_DRAW_VAR_STEP_INTERVAL);

    int target = BattleAnimSystem_GetScriptVar(system, BATTLER_PARTIAL_DRAW_VAR_TARGET);

    int count;
    BattleAnimUtil_GetBattlerSprites(system, target, &ctx->spriteInfo, &count);
    int battler = GetBattlerFromBattlerFlags(system, target);

    if (BattleAnimSystem_GetScriptVar(system, BATTLER_PARTIAL_DRAW_VAR_IS_SKETCH) != FALSE) {
        ctx->yOffset = BattleAnimSystem_GetBattlerSpriteOffset(system, battler);
        ctx->yOffset = MON_SPRITE_FRAME_HEIGHT - ctx->yOffset;
        ctx->height = 0;

        PokemonSprite_SetPartialDraw(ctx->spriteInfo.monSprite, 0, ctx->yOffset, MON_SPRITE_FRAME_WIDTH, ctx->height);
        BattleAnimSystem_StartAnimTask(ctx->common.battleAnimSys, BattleAnimTask_BattlerPartialDrawSketch, ctx);

        return;
    }

    ctx->y = PokemonSprite_GetAttribute(ctx->spriteInfo.monSprite, MON_SPRITE_Y_CENTER);
    ctx->baseY = ctx->y;
    ctx->yOffset = BattleAnimSystem_GetBattlerSpriteOffset(system, battler);
    ctx->yOffset = MON_SPRITE_FRAME_HEIGHT - ctx->yOffset;
    ctx->height = ctx->yOffset;

    if (ctx->step > 0) {
        PokemonSprite_SetPartialDraw(ctx->spriteInfo.monSprite, 0, 0, MON_SPRITE_FRAME_WIDTH, ctx->yOffset);
        BattleAnimSystem_StartAnimTask(ctx->common.battleAnimSys, BattleAnimTask_BattlerPartialDrawDisappear, ctx);
    } else {
        ctx->yOffset = 0;
        ctx->y += ctx->height;
        PokemonSprite_SetAttribute(ctx->spriteInfo.monSprite, MON_SPRITE_Y_CENTER, ctx->y);
        PokemonSprite_SetPartialDraw(ctx->spriteInfo.monSprite, 0, 0, MON_SPRITE_FRAME_HEIGHT, ctx->yOffset);
        BattleAnimSystem_StartAnimTask(ctx->common.battleAnimSys, BattleAnimTask_BattlerPartialDrawAppear, ctx);
    }
}

void BattleAnimTask_ShakeBg(SysTask *task, void *param)
{
    ShakeBgContext *ctx = param;

    switch (ctx->state) {
    case SHAKE_BG_STATE_INIT:
        ShakeContext_Init(&ctx->shake, ctx->extentX, ctx->extentY, ctx->interval, ctx->amount);
        ctx->state++;
    case SHAKE_BG_STATE_SHAKE: {
        if (ShakeContext_Update(&ctx->shake) == FALSE) {
            if (ctx->iteration >= ctx->cycles) {
                ctx->state++;
            } else {
                ctx->state--;
            }

            if (ctx->resetX != FALSE) {
                Bg_SetOffset(ctx->bgConfig, ctx->bgLayer, BG_OFFSET_UPDATE_SET_X, 0);
            }

            if (ctx->resetY != FALSE) {
                Bg_SetOffset(ctx->bgConfig, ctx->bgLayer, BG_OFFSET_UPDATE_SET_Y, 0);
            }

            ctx->iteration++;
        } else {
            if (ctx->shake.x != 0) {
                ctx->resetX = TRUE;
                Bg_SetOffset(ctx->bgConfig, ctx->bgLayer, BG_OFFSET_UPDATE_SET_X, ctx->shake.x);
            }

            if (ctx->shake.y != 0) {
                ctx->resetY = TRUE;
                Bg_SetOffset(ctx->bgConfig, ctx->bgLayer, BG_OFFSET_UPDATE_SET_Y, ctx->shake.y);
            }
        }
        break;
    }
    default:
        BattleAnimSystem_EndAnimTask(ctx->battleAnimSys, task);
        Heap_Free(ctx);
        break;
    }
}

void BattleAnimScriptFunc_ShakeBg(BattleAnimSystem *system)
{
    ShakeBgContext *ctx = BattleAnimUtil_Alloc(system, sizeof(ShakeBgContext));

    ctx->state = SHAKE_BG_STATE_INIT;
    ctx->iteration = 0;
    ctx->battleAnimSys = system;
    ctx->pokemonSpriteManager = BattleAnimSystem_GetPokemonSpriteManager(ctx->battleAnimSys);
    ctx->bgConfig = BattleAnimSystem_GetBgConfig(ctx->battleAnimSys);

    ctx->extentX = BattleAnimSystem_GetScriptVar(system, SHAKE_BG_VAR_EXTENT_X);
    ctx->extentY = BattleAnimSystem_GetScriptVar(system, SHAKE_BG_VAR_EXTENT_Y);
    ctx->interval = BattleAnimSystem_GetScriptVar(system, SHAKE_BG_VAR_INTERVAL);
    ctx->amount = BattleAnimSystem_GetScriptVar(system, SHAKE_BG_VAR_AMOUNT);
    ctx->cycles = BattleAnimSystem_GetScriptVar(system, SHAKE_BG_VAR_CYCLES);

    if (BattleAnimSystem_GetScriptVar(system, SHAKE_BG_VAR_TARGET) == SHAKE_BG_TARGET_EFFECT) {
        ctx->bgLayer = BATTLE_BG_EFFECT;
    } else {
        ctx->bgLayer = BATTLE_BG_BASE;
    }

    BattleAnimSystem_StartAnimTask(ctx->battleAnimSys, BattleAnimTask_ShakeBg, ctx);
}

void BattleAnimTask_PixelatePokemonSprite(SysTask *task, void *param)
{
    PixelatePokemonSpriteContext *ctx = param;

    if (ctx->scaleX == ctx->targetScale || ctx->scaleY == ctx->targetScale) {
        BattleAnimSystem_EndAnimTask(ctx->common.battleAnimSys, task);
        Heap_Free(ctx);
        return;
    }

    if (ctx->scaleStep < 0) {
        if (ctx->scaleX + ctx->scaleStep > PIXELATE_POKEMON_SPRITE_MIN_SCALE) {
            ctx->scaleX += ctx->scaleStep;
            ctx->scaleY += ctx->scaleStep;
        } else {
            ctx->scaleX = ctx->targetScale;
            ctx->scaleY = ctx->targetScale;
        }
    } else {
        if (ctx->scaleX + ctx->scaleStep < PIXELATE_POKEMON_SPRITE_MAX_SCALE) {
            ctx->scaleX += ctx->scaleStep;
            ctx->scaleY += ctx->scaleStep;
        } else {
            ctx->scaleX = ctx->targetScale;
            ctx->scaleY = ctx->targetScale;
        }
    }

    ManagedSprite_TickFrame(ctx->sprite);
    G2_SetOBJMosaicSize(ctx->scaleX, ctx->scaleY);
    SpriteSystem_DrawSprites(ctx->common.pokemonSpriteManager);
}

void BattleAnimScriptFunc_PixelatePokemonSprite(BattleAnimSystem *system)
{
    PixelatePokemonSpriteContext *ctx = BattleAnimUtil_Alloc(system, sizeof(PixelatePokemonSpriteContext));
    BattleAnimSystem_GetCommonData(system, &ctx->common);

    ctx->scaleStep = BattleAnimSystem_GetScriptVar(ctx->common.battleAnimSys, PIXELATE_POKEMON_SPRITE_VAR_STEP);
    ctx->scaleX = BattleAnimSystem_GetScriptVar(ctx->common.battleAnimSys, PIXELATE_POKEMON_SPRITE_VAR_START_X);
    ctx->scaleY = BattleAnimSystem_GetScriptVar(ctx->common.battleAnimSys, PIXELATE_POKEMON_SPRITE_VAR_START_Y);
    ctx->sprite = BattleAnimSystem_GetPokemonSprite(
        ctx->common.battleAnimSys,
        BattleAnimSystem_GetScriptVar(ctx->common.battleAnimSys, PIXELATE_POKEMON_SPRITE_VAR_TARGET));

    ManagedSprite_SetDrawFlag(ctx->sprite, TRUE);

    if (ctx->scaleStep < PIXELATE_POKEMON_SPRITE_MIN_SCALE) {
        ctx->targetScale = PIXELATE_POKEMON_SPRITE_MIN_SCALE;
    } else {
        ctx->targetScale = PIXELATE_POKEMON_SPRITE_MAX_SCALE;
    }

    ManagedSprite_SetMosaicFlag(ctx->sprite, TRUE);

    SysTask *task = BattleAnimSystem_StartAnimTask(ctx->common.battleAnimSys, BattleAnimTask_PixelatePokemonSprite, ctx);
    BattleAnimTask_PixelatePokemonSprite(task, ctx);
}

void EmitterAnimationContext_Init(BattleAnimSystem *system, EmitterAnimationContext *ctx)
{
    ctx->emitterID = BattleAnimSystem_GetScriptVar(system, EMITTER_ANIMATION_VAR_EMITTER_ID);
    ctx->offset.x = BattleAnimSystem_GetScriptVar(system, EMITTER_ANIMATION_VAR_OFFSET_X);
    ctx->offset.y = BattleAnimSystem_GetScriptVar(system, EMITTER_ANIMATION_VAR_OFFSET_Y);
    ctx->startDelay = BattleAnimSystem_GetScriptVar(system, EMITTER_ANIMATION_VAR_START_DELAY);
    ctx->frames = BattleAnimSystem_GetScriptVar(system, EMITTER_ANIMATION_VAR_FRAMES);
    ctx->radius = BattleAnimSystem_GetScriptVar(system, EMITTER_ANIMATION_VAR_RADIUS);
    ctx->mode = BattleAnimSystem_GetScriptVar(system, EMITTER_ANIMATION_VAR_MODE);
    ctx->curve = BattleAnimSystem_GetScriptVar(system, EMITTER_ANIMATION_VAR_CURVE);

    int params = BattleAnimSystem_GetScriptVar(system, EMITTER_ANIMATION_VAR_PARAMS);

    ctx->frame = 0;
    ctx->skipFrames = EMITTER_ANIMATION_SKIP_FRAMES(params);
    ctx->maxFrames = EMITTER_ANIMATION_MAX_FRAMES(params);

    if (ctx->skipFrames == 0) {
        ctx->skipFrames = 0;
    }

    if (ctx->maxFrames == 0) {
        ctx->maxFrames = EMITTER_ANIMATION_DEFAULT_FRAMES;
    }

    ctx->emitter = BattleAnimSystem_GetEmitter(system, ctx->emitterID);
    ctx->particleSys = BattleAnimSystem_GetCurrentParticleSystem(system);

    if (ctx->mode == EMITTER_ANIMATION_MODE_ATK_TO_DEF) {
        ctx->startBattler = BattleAnimSystem_GetAttacker(system);
        ctx->endBattler = BattleAnimSystem_GetDefender(system);
    } else if (ctx->mode == EMITTER_ANIMATION_MODE_DEF_TO_ATK) {
        ctx->startBattler = BattleAnimSystem_GetDefender(system);
        ctx->endBattler = BattleAnimSystem_GetAttacker(system);
    } else {
        GF_ASSERT("FALSE"); // bruh
    }

    if (ctx->emitter == NULL) {
        GF_ASSERT(FALSE);
    }
}

BOOL IsEmitterActive(SPLEmitter *emitter)
{
    BOOL active = FALSE;
    SPLParticle *particle = emitter->particles.first;

    int age;
    int lifeTime;
    while (particle != NULL) {
        age = particle->age;
        lifeTime = particle->lifeTime;
        particle = particle->next;
    }

    // If the youngest particle is still alive, the emitter is active
    if (age != lifeTime) {
        active = TRUE;
    }

    return active;
}

void BattleAnimTask_MoveEmitterA2BLinear(SysTask *task, void *param)
{
    EmitterAnimationContext *ctx = param;
    BOOL emitterActive = IsEmitterActive(ctx->emitter);

    if (ctx->timer < ctx->startDelay) {
        ctx->timer++;
        return;
    }

    if (PosLerpContext_Update(&ctx->transforms[0]) == FALSE && emitterActive == FALSE) {
        ParticleSystem_DeleteEmitter(ctx->particleSys, ctx->emitter);
        BattleAnimSystem_EndAnimTask(ctx->common.battleAnimSys, task);
        BattleAnimUtil_Free(ctx);
        ctx = NULL;
        return;
    } else {
        if ((ctx->skipFrames > ctx->frame || ctx->maxFrames < ctx->frame) && ctx->maxFrames != EMITTER_ANIMATION_DEFAULT_FRAMES) {
            return;
        }

        SPLEmitter_SetPosX(ctx->emitter, BATTLE_PARTICLE_SCREEN_TO_WORLD(ctx->transforms[0].x));
        SPLEmitter_SetPosY(ctx->emitter, BATTLE_PARTICLE_SCREEN_TO_WORLD(ctx->transforms[0].y));

        if (ctx->curve) {
            ctx->angle += 360 / (ctx->frames);
            SPLEmitter_SetPosY(ctx->emitter, BATTLE_PARTICLE_SCREEN_TO_WORLD(ctx->transforms[0].y) + CalcSineDegrees_Wraparound(ctx->angle));
        }
    }
}

void BattleAnimScriptFunc_MoveEmitterA2BLinear(BattleAnimSystem *system)
{
    EmitterAnimationContext *ctx = BattleAnimUtil_Alloc(system, sizeof(EmitterAnimationContext));

    BattleAnimSystem_GetCommonData(system, &ctx->common);
    EmitterAnimationContext_Init(system, ctx);

    int dir = BattleAnimUtil_GetTransformDirectionX(system, BattleAnimSystem_GetAttacker(system));

    VecFx32 startPos, endPos;
    BattleAnimUtil_GetBattlerWorldPos_Normal(system, ctx->startBattler, &startPos);
    BattleAnimUtil_GetBattlerWorldPos_Normal(system, ctx->endBattler, &endPos);

    PosLerpContext_Init(
        &ctx->transforms[0],
        BATTLE_PARTICLE_WORLD_TO_SCREEN(startPos.x),
        BATTLE_PARTICLE_WORLD_TO_SCREEN(endPos.x) + (ctx->offset.x * dir),
        BATTLE_PARTICLE_WORLD_TO_SCREEN(startPos.y),
        BATTLE_PARTICLE_WORLD_TO_SCREEN(endPos.y) + (ctx->offset.y * dir),
        ctx->frames);

    if (dir > 0) {
        ValueLerpContext_Init(&ctx->unused, DEG_TO_IDX(20) * dir, DEG_TO_IDX(130) * dir, 10);
    } else {
        ValueLerpContext_Init(&ctx->unused, DEG_TO_IDX(90) * dir, DEG_TO_IDX(130) * dir, 10);
    }

    for (int i = 0; i < ctx->skipFrames; i++) {
        PosLerpContext_Update(&ctx->transforms[0]);
    }

    if (ctx->maxFrames != EMITTER_ANIMATION_DEFAULT_FRAMES) {
        ctx->frame = ctx->maxFrames + 1;
    }

    SPLEmitter_SetPosX(ctx->emitter, BATTLE_PARTICLE_SCREEN_TO_WORLD(ctx->transforms[0].x));
    SPLEmitter_SetPosY(ctx->emitter, BATTLE_PARTICLE_SCREEN_TO_WORLD(ctx->transforms[0].y));

    BattleAnimSystem_StartAnimTask(ctx->common.battleAnimSys, BattleAnimTask_MoveEmitterA2BLinear, ctx);
}

void BattleAnimScriptFunc_MoveEmitterViewportTop(BattleAnimSystem *system)
{
    EmitterAnimationContext *ctx = BattleAnimUtil_Alloc(system, sizeof(EmitterAnimationContext));
    BattleAnimSystem_GetCommonData(system, &ctx->common);

    ctx->emitterID = BattleAnimSystem_GetScriptVar(system, EMITTER_ANIMATION_VAR_EMITTER_ID_ALT);
    ctx->mode = BattleAnimSystem_GetScriptVar(system, EMITTER_ANIMATION_VAR_MODE_ALT);

    int type = BattleAnimSystem_GetScriptVar(system, EMITTER_ANIMATION_VAR_TYPE_ALT);

    ctx->frames = BattleAnimSystem_GetScriptVar(system, EMITTER_ANIMATION_VAR_FRAMES_ALT);
    ctx->startDelay = BattleAnimSystem_GetScriptVar(system, EMITTER_ANIMATION_VAR_START_DELAY_ALT);
    ctx->timer = 0;

    int params = BattleAnimSystem_GetScriptVar(system, EMITTER_ANIMATION_VAR_PARAMS_ALT);

    ctx->frame = 0;
    ctx->skipFrames = EMITTER_ANIMATION_SKIP_FRAMES(params);
    ctx->maxFrames = EMITTER_ANIMATION_MAX_FRAMES(params);

    if (ctx->skipFrames == 0) {
        ctx->skipFrames = 0;
    }

    if (ctx->maxFrames == 0) {
        ctx->maxFrames = EMITTER_ANIMATION_DEFAULT_FRAMES;
    }

    ctx->emitter = BattleAnimSystem_GetEmitter(system, ctx->emitterID);
    ctx->particleSys = BattleAnimSystem_GetCurrentParticleSystem(system);

    if (ctx->mode == EMITTER_ANIMATION_MODE_ATK_TO_DEF) {
        ctx->startBattler = BattleAnimSystem_GetAttacker(system);
        ctx->endBattler = BattleAnimSystem_GetAttacker(system);
    } else {
        ctx->startBattler = BattleAnimSystem_GetDefender(system);
        ctx->endBattler = BattleAnimSystem_GetDefender(system);
    }

    if (ctx->emitter == NULL) {
        GF_ASSERT(FALSE);
    }

    VecFx32 startPos, endPos;
    BattleAnimUtil_GetBattlerWorldPos_Normal(system, ctx->startBattler, &startPos);
    BattleAnimUtil_GetBattlerWorldPos_Normal(system, ctx->endBattler, &endPos);

    if (type == EMITTER_ANIMATION_FROM_TOP) {
        BattleAnimUtil_GetParticleViewportTopPosition(&startPos);
        startPos.x = endPos.x;
    } else {
        BattleAnimUtil_GetParticleViewportTopPosition(&endPos);
        endPos.x = startPos.x;
    }

    PosLerpContext_Init(
        &ctx->transforms[0],
        BATTLE_PARTICLE_WORLD_TO_SCREEN(startPos.x),
        BATTLE_PARTICLE_WORLD_TO_SCREEN(endPos.x),
        BATTLE_PARTICLE_WORLD_TO_SCREEN(startPos.y),
        BATTLE_PARTICLE_WORLD_TO_SCREEN(endPos.y),
        ctx->frames);

    for (int i = 0; i < ctx->skipFrames; i++) {
        PosLerpContext_Update(&ctx->transforms[0]);
    }

    if (ctx->maxFrames != EMITTER_ANIMATION_DEFAULT_FRAMES) {
        ctx->frame = ctx->maxFrames + 1;
    }

    SPLEmitter_SetPosX(ctx->emitter, BATTLE_PARTICLE_SCREEN_TO_WORLD(ctx->transforms[0].x));
    SPLEmitter_SetPosY(ctx->emitter, BATTLE_PARTICLE_SCREEN_TO_WORLD(ctx->transforms[0].y));

    BattleAnimSystem_StartAnimTask(ctx->common.battleAnimSys, BattleAnimTask_MoveEmitterA2BLinear, ctx);
}

void BattleAnimTask_MoveEmitterA2BParabolic(SysTask *task, void *param)
{
    EmitterAnimationContext *ctx = param;
    BOOL emitterActive = IsEmitterActive(ctx->emitter);

    if (XYTransformContext_UpdateParabolic(&ctx->transforms[0], &ctx->transforms[1]) == FALSE && emitterActive == FALSE) {
        ParticleSystem_DeleteEmitter(ctx->particleSys, ctx->emitter);
        BattleAnimSystem_EndAnimTask(ctx->common.battleAnimSys, task);
        BattleAnimUtil_Free(ctx);
        ctx = NULL;
        return;
    } else {
        SPLEmitter_SetPosX(ctx->emitter, BATTLE_PARTICLE_SCREEN_TO_WORLD(ctx->transforms[0].x));
        SPLEmitter_SetPosY(ctx->emitter, BATTLE_PARTICLE_SCREEN_TO_WORLD(ctx->transforms[0].y));
    }
}

void BattleAnimScriptFunc_MoveEmitterA2BParabolic(BattleAnimSystem *system)
{
    EmitterAnimationContext *ctx = BattleAnimUtil_Alloc(system, sizeof(EmitterAnimationContext));

    BattleAnimSystem_GetCommonData(system, &ctx->common);
    EmitterAnimationContext_Init(system, ctx);

    int dir = BattleAnimUtil_GetTransformDirectionX(system, BattleAnimSystem_GetAttacker(system));

    VecFx32 startPos, endPos;
    BattleAnimUtil_GetBattlerWorldPos_Normal(system, ctx->startBattler, &startPos);
    BattleAnimUtil_GetBattlerWorldPos_Normal(system, ctx->endBattler, &endPos);
    XYTransformContext_InitParabolic(
        &ctx->transforms[0],
        &ctx->transforms[1],
        BATTLE_PARTICLE_WORLD_TO_SCREEN(startPos.x),
        BATTLE_PARTICLE_WORLD_TO_SCREEN(endPos.x) + (ctx->offset.x * dir),
        BATTLE_PARTICLE_WORLD_TO_SCREEN(startPos.y),
        BATTLE_PARTICLE_WORLD_TO_SCREEN(endPos.y) + (ctx->offset.y * dir),
        ctx->frames,
        ctx->radius * -FX32_ONE);

    if (dir > 0) {
        ValueLerpContext_Init(&ctx->unused, DEG_TO_IDX(20) * dir, DEG_TO_IDX(130) * dir, 10);
    } else {
        ValueLerpContext_Init(&ctx->unused, DEG_TO_IDX(90) * dir, DEG_TO_IDX(130) * dir, 10);
    }

    for (int i = 0; i < ctx->skipFrames; i++) {
        XYTransformContext_UpdateParabolic(&ctx->transforms[0], &ctx->transforms[1]);
    }

    if (ctx->maxFrames != EMITTER_ANIMATION_DEFAULT_FRAMES) {
        ctx->frame = ctx->maxFrames + 1;
    }

    SPLEmitter_SetPosX(ctx->emitter, BATTLE_PARTICLE_SCREEN_TO_WORLD(ctx->transforms[0].x));
    SPLEmitter_SetPosY(ctx->emitter, BATTLE_PARTICLE_SCREEN_TO_WORLD(ctx->transforms[0].y));

    BattleAnimSystem_StartAnimTask(ctx->common.battleAnimSys, BattleAnimTask_MoveEmitterA2BParabolic, ctx);
}

void BattleAnimTask_RevolveEmitter(SysTask *task, void *param)
{
    EmitterRevolutionContext *ctx = param;
    BOOL emitterActive = IsEmitterActive(ctx->emitter);

    if (RevolutionContext_Update(&ctx->revs) == FALSE && emitterActive == FALSE) {
        ParticleSystem_DeleteEmitter(ctx->particleSys, ctx->emitter);
        BattleAnimSystem_EndAnimTask(ctx->common.battleAnimSys, task);
        Heap_Free(ctx);
    } else {
        VecFx32 emitterPos;
        emitterPos.x = ctx->battlerPos.x + BATTLE_PARTICLE_SCREEN_TO_WORLD(ctx->revs.x);
        emitterPos.y = ctx->battlerPos.y + BATTLE_PARTICLE_SCREEN_TO_WORLD(ctx->revs.y);

        SPLEmitter_SetPosX(ctx->emitter, emitterPos.x);
        SPLEmitter_SetPosY(ctx->emitter, emitterPos.y);
    }
}

void BattleAnimScriptFunc_RevolveEmitter(BattleAnimSystem *system)
{
    EmitterRevolutionContext *ctx = BattleAnimUtil_Alloc(system, sizeof(EmitterRevolutionContext));
    BattleAnimSystem_GetCommonData(system, &ctx->common);

    ctx->emitterID = BattleAnimSystem_GetScriptVar(system, EMITTER_REVOLUTION_VAR_EMITTER_ID);
    ctx->sx = BattleAnimSystem_GetScriptVar(system, EMITTER_REVOLUTION_VAR_START_X);
    ctx->ex = BattleAnimSystem_GetScriptVar(system, EMITTER_REVOLUTION_VAR_END_X);
    ctx->sy = BattleAnimSystem_GetScriptVar(system, EMITTER_REVOLUTION_VAR_START_Y);
    ctx->ey = BattleAnimSystem_GetScriptVar(system, EMITTER_REVOLUTION_VAR_END_Y);
    ctx->rx = BattleAnimSystem_GetScriptVar(system, EMITTER_REVOLUTION_VAR_RADIUS_X);
    ctx->ry = BattleAnimSystem_GetScriptVar(system, EMITTER_REVOLUTION_VAR_RADIUS_Y);
    ctx->frames = BattleAnimSystem_GetScriptVar(system, EMITTER_REVOLUTION_VAR_FRAMES);
    ctx->mode = BattleAnimSystem_GetScriptVar(system, EMITTER_REVOLUTION_VAR_MODE);

    if (ctx->mode == EMITTER_REVOLUTION_MODE_ATTACKER) {
        ctx->battler = BattleAnimSystem_GetAttacker(system);
    } else {
        ctx->battler = BattleAnimSystem_GetDefender(system);
    }

    BattleAnimUtil_GetBattlerWorldPos_Normal(system, ctx->battler, &ctx->battlerPos);

    ctx->emitter = BattleAnimSystem_GetEmitter(system, ctx->emitterID);
    ctx->particleSys = BattleAnimSystem_GetParticleSystem(system, BattleAnimSystem_GetScriptVar(system, EMITTER_REVOLUTION_VAR_PARTICLE_SYSTEM));

    RevolutionContext_Init(
        &ctx->revs,
        DEG_TO_IDX(ctx->sx),
        DEG_TO_IDX(ctx->ex),
        DEG_TO_IDX(ctx->sy),
        DEG_TO_IDX(ctx->ey),
        ctx->rx * FX32_ONE,
        ctx->ry * FX32_ONE,
        ctx->frames);

    RevolutionContext_Update(&ctx->revs);

    VecFx32 startPos;
    startPos.x = ctx->battlerPos.x + BATTLE_PARTICLE_SCREEN_TO_WORLD(ctx->revs.x);
    startPos.y = ctx->battlerPos.y + BATTLE_PARTICLE_SCREEN_TO_WORLD(ctx->revs.y);

    SPLEmitter_SetPosX(ctx->emitter, startPos.x);
    SPLEmitter_SetPosY(ctx->emitter, startPos.y);

    BattleAnimSystem_StartAnimTask(ctx->common.battleAnimSys, BattleAnimTask_RevolveEmitter, ctx);
}

void BattleAnimTask_OffsetAndAnimateSprite(SysTask *task, void *param)
{
    OffsetAndAnimateSpriteContext *ctx = param;

    if (!ManagedSprite_IsAnimated(ctx->sprite)) {
        Sprite_DeleteAndFreeResources(ctx->sprite);
        BattleAnimSystem_EndAnimTask(ctx->common.battleAnimSys, task);
        Heap_Free(ctx);
        return;
    }

    ManagedSprite_TickFrame(ctx->sprite);
    SpriteSystem_DrawSprites(ctx->common.primarySpriteManager);
}

void BattleAnimSpriteFunc_OffsetAndAnimate(BattleAnimSystem *system, SpriteSystem *spriteSys, SpriteManager *spriteMan, ManagedSprite *sprite)
{
    OffsetAndAnimateSpriteContext *ctx = BattleAnimUtil_Alloc(system, sizeof(OffsetAndAnimateSpriteContext));
    BattleAnimSystem_GetCommonData(system, &ctx->common);

    ctx->sprite = sprite;

    s16 x = BattleAnimSystem_GetScriptVar(system, OFFSET_AND_ANIMATE_SPRITE_VAR_OFFSET_X);
    s16 y = BattleAnimSystem_GetScriptVar(system, OFFSET_AND_ANIMATE_SPRITE_VAR_OFFSET_Y);
    ManagedSprite_OffsetPositionXY(sprite, x, y);

    BattleAnimSystem_StartAnimTask(ctx->common.battleAnimSys, BattleAnimTask_OffsetAndAnimateSprite, ctx);
}

// Me when I'm too lazy to use sin/cos functions for oscillating movements
// even though there are literally various helper functions to do so.
extern const s16 sFollowMeSpriteOffsets[43];

void BattleAnimTask_FollowMeSprite(SysTask *task, void *param);

void BattleAnimSpriteFunc_FollowMe(BattleAnimSystem *system, SpriteSystem *spriteSys, SpriteManager *spriteMan, ManagedSprite *sprite);

void BattleAnimTask_FissureSprite(SysTask *task, void *param);

void BattleAnimSpriteFunc_Fissure(BattleAnimSystem *system, SpriteSystem *spriteSys, SpriteManager *spriteMan, ManagedSprite *sprite);

void BattleAnimTask_EscapeItemSprite(SysTask *task, void *param);

void BattleAnimSpriteFunc_EscapeItem(BattleAnimSystem *system, SpriteSystem *spriteSys, SpriteManager *spriteMan, ManagedSprite *sprite);

void BattleAnimScriptFunc_SetBgGrayscale(BattleAnimSystem *system);

void SetPokemonSpritePriorityContext_DoDarkVoidEffects(SetPokemonSpritePriorityContext *ctx);

void BattleAnimTask_SetPokemonSpritePriority(SysTask *task, void *param);

void BattleAnimScriptFunc_SetPokemonSpritePriority(BattleAnimSystem *system);

void BattleAnimTask_RenderPokemonSprites(SysTask *task, void *param);

void BattleAnimScriptFunc_RenderPokemonSprites(BattleAnimSystem *system);

void BattleAnimTask_ScrollSwitchedBg(SysTask *task, void *param);

void BattleAnimScriptFunc_ScrollSwitchedBg(BattleAnimSystem *system);
