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

void BattleAnimTask_FadeBattlerSprite(SysTask *task, void *param);

void BattleAnimScriptFunc_FadeBattlerSprite(BattleAnimSystem *system);

void BattleAnimTask_ScalePokemonSprite(SysTask *task, void *param);

void BattleAnimScriptFunc_ScalePokemonSprite(BattleAnimSystem *system);

void BattleAnimTask_ScaleBattlerSprite(SysTask *task, void *param);

void BattleAnimScriptFunc_ScaleBattlerSprite(BattleAnimSystem *system);

void BattleAnimTask_AlphaFadePokemonSprite(SysTask *task, void *param);

void BattleAnimScriptFunc_AlphaFadePokemonSprite(BattleAnimSystem *system);

void BattleAnimScriptFunc_HideBattler(BattleAnimSystem *system);

void BattleAnimTask_BlinkAttacker(SysTask *task, void *param);

void BattleAnimScriptFunc_BlinkAttacker(BattleAnimSystem *system);

void BattleAnimTask_MoveBattlerX(SysTask *task, void *param);

void BattleAnimScriptFunc_MoveBattlerX(BattleAnimSystem *system);

void BattleAnimTask_MoveBattlerX2(SysTask *task, void *param);

void BattleAnimScriptFunc_MoveBattlerX2(BattleAnimSystem *system);

void BattleAnimTask_ShakeAndScaleAttacker(SysTask *task, void *param);

void BattleAnimScriptFunc_ShakeAndScaleAttacker(BattleAnimSystem *system);

void BattleAnimTask_ShakeAndScaleAttacker2(SysTask *task, void *param);

void BattleAnimScriptFunc_ShakeAndScaleAttacker2(BattleAnimSystem *system);

void BattleAnimTask_Superpower(SysTask *task, void *param);

void BattleAnimScriptFunc_Superpower(BattleAnimSystem *system);

void BattleAnimTask_MoveBattler(SysTask *task, void *param);

void BattleAnimScriptFunc_MoveBattler(BattleAnimSystem *system);

void BattleAnimTask_RevolveBattler(SysTask *task, void *param);

void BattleAnimScriptFunc_RevolveBattler(BattleAnimSystem *system);

void BattleAnimTask_MoveBattlerOffScreen(SysTask *task, void *param);

void BattleAnimScriptFunc_MoveBattlerOffScreen(BattleAnimSystem *system);

void BattleAnimScriptFunc_MoveBattlerOnOrOffScreen(BattleAnimSystem *system);

#define MOVE_BATTLER_TO_DEFAULT_POS_VAR_TARGET 0

void BattleAnimScriptFunc_MoveBattlerToDefaultPos(BattleAnimSystem *system);

void BattleAnimTask_FadePokemonSprite(SysTask *task, void *param);

void BattleAnimScriptFunc_FadePokemonSprite(BattleAnimSystem *system);

void BattleAnimTask_BattlerPartialDrawTest(SysTask *task, void *param);

void BattleAnimScriptFunc_BattlerPartialDrawTest(BattleAnimSystem *system);

int GetBattlerFromBattlerFlags(BattleAnimSystem *system, int battlerFlags);

void BattleAnimTask_BattlerPartialDrawAppear(SysTask *task, void *param);

void BattleAnimTask_BattlerPartialDrawDisappear(SysTask *task, void *param);

void BattleAnimTask_BattlerPartialDrawSketch(SysTask *task, void *param);

void BattleAnimScriptFunc_BattlerPartialDraw(BattleAnimSystem *system);

void BattleAnimTask_ShakeBg(SysTask *task, void *param);

void BattleAnimScriptFunc_ShakeBg(BattleAnimSystem *system);

void BattleAnimTask_PixelatePokemonSprite(SysTask *task, void *param);

void BattleAnimScriptFunc_PixelatePokemonSprite(BattleAnimSystem *system);

void EmitterAnimationContext_Init(BattleAnimSystem *system, EmitterAnimationContext *ctx);

BOOL IsEmitterActive(SPLEmitter *emitter);

void BattleAnimTask_MoveEmitterA2BLinear(SysTask *task, void *param);

void BattleAnimScriptFunc_MoveEmitterA2BLinear(BattleAnimSystem *system);

void BattleAnimScriptFunc_MoveEmitterViewportTop(BattleAnimSystem *system);

void BattleAnimTask_MoveEmitterA2BParabolic(SysTask *task, void *param);

void BattleAnimScriptFunc_MoveEmitterA2BParabolic(BattleAnimSystem *system);

void BattleAnimTask_RevolveEmitter(SysTask *task, void *param);

void BattleAnimScriptFunc_RevolveEmitter(BattleAnimSystem *system);

void BattleAnimTask_OffsetAndAnimateSprite(SysTask *task, void *param);

void BattleAnimSpriteFunc_OffsetAndAnimate(BattleAnimSystem *system, SpriteSystem *spriteSys, SpriteManager *spriteMan, ManagedSprite *sprite);

// Me when I'm too lazy to use sin/cos functions for oscillating movements
// even though there are literally various helper functions to do so.
extern const s16 sFollowMeSpriteOffsets[43];

void BattleAnimTask_FollowMeSprite(SysTask *task, void *param);

void BattleAnimSpriteFunc_FollowMe(BattleAnimSystem *system, SpriteSystem *spriteSys, SpriteManager *spriteMan, ManagedSprite *sprite)
{
    FollowMeSpriteContext *ctx = BattleAnimUtil_Alloc(system, sizeof(FollowMeSpriteContext));

    BattleAnimSystem_GetCommonData(system, &ctx->common);

    ctx->sprite = sprite;
    ctx->state = 0;

    int defender = BattleAnimSystem_GetDefender(system);
    s16 defenderX = BattleAnimUtil_GetBattlerPos(system, defender, BATTLE_ANIM_POSITION_MON_X);
    s16 defenderY = BattleAnimUtil_GetBattlerPos(system, defender, BATTLE_ANIM_POSITION_MON_Y);

    ManagedSprite_SetPositionXY(ctx->sprite, defenderX, defenderY);

    if (BattleAnimUtil_GetBattlerSide(system, BattleAnimSystem_GetAttacker(system)) == BTLSCR_ENEMY) {
        ManagedSprite_SetAnim(ctx->sprite, 1);
    } else {
        ManagedSprite_SetAnim(ctx->sprite, 0);
    }

    ManagedSprite_SetExplicitPriority(ctx->sprite, BattleAnimSystem_GetPokemonSpritePriority(ctx->common.battleAnimSys));
    ManagedSprite_OffsetPositionXY(ctx->sprite, 0, +12);

    BattleAnimSystem_StartAnimTask(ctx->common.battleAnimSys, BattleAnimTask_FollowMeSprite, ctx);
}

void BattleAnimTask_FissureSprite(SysTask *task, void *param)
{
    FissureSpriteContext *ctx = param;

    if (!ManagedSprite_IsAnimated(ctx->sprite)) {
        Sprite_DeleteAndFreeResources(ctx->sprite);
        BattleAnimSystem_EndAnimTask(ctx->common.battleAnimSys, task);
        Heap_Free(ctx);
        return;
    }

    ManagedSprite_TickFrame(ctx->sprite);
    SpriteSystem_DrawSprites(ctx->common.primarySpriteManager);
}

void BattleAnimSpriteFunc_Fissure(BattleAnimSystem *system, SpriteSystem *spriteSys, SpriteManager *spriteMan, ManagedSprite *sprite)
{
    // BUG: Should be sizeof(FissureSpriteContext)
    FissureSpriteContext *ctx = BattleAnimUtil_Alloc(system, sizeof(FollowMeSpriteContext));
    BattleAnimSystem_GetCommonData(system, &ctx->common);
    ctx->sprite = sprite;

    int anim = 0;
    int defender = BattleAnimSystem_GetDefender(system);
    s16 spriteX = BattleAnimUtil_GetBattlerPos(system, defender, BATTLE_ANIM_POSITION_MON_X);
    s16 spriteY = BattleAnimUtil_GetBattlerPos(system, defender, BATTLE_ANIM_POSITION_MON_Y);

    if (BattleAnimSystem_IsContest(system) == TRUE) {
        spriteX = FISSURE_SPRITE_CONTEST_X;
        spriteY = FISSURE_SPRITE_CONTEST_Y;
        anim = 0;
    } else {
        if (BattleAnimUtil_GetBattlerSide(ctx->common.battleAnimSys, defender) == BTLSCR_PLAYER) {
            spriteY = FISSURE_SPRITE_BATTLE_PLAYER_Y;
            anim = 1;
        } else {
            spriteY = FISSURE_SPRITE_BATTLE_ENEMY_Y;
            anim = 0;
        }
    }

    ManagedSprite_SetPositionXY(ctx->sprite, spriteX, spriteY);
    ManagedSprite_SetAnim(ctx->sprite, anim);

    ManagedSprite_SetExplicitPriority(ctx->sprite, BattleAnimSystem_GetBgPriority(ctx->common.battleAnimSys, BATTLE_ANIM_BG_EFFECT));
    BattleAnimSystem_StartAnimTask(ctx->common.battleAnimSys, BattleAnimTask_FissureSprite, ctx);
}

void BattleAnimTask_EscapeItemSprite(SysTask *task, void *param)
{
    EscapeItemSpriteContext *ctx = param;

    switch (ctx->common.state) {
    case ESCAPE_ITEM_SPRITE_STATE_INIT:
        XYTransformContext_InitParabolic(
            &ctx->pos[0],
            &ctx->pos[1],
            ESCAPE_ITEM_SPRITE_OFFSET_X,
            ESCAPE_ITEM_SPRITE_DEST_X,
            ESCAPE_ITEM_SPRITE_OFFSET_Y,
            ESCAPE_ITEM_SPRITE_DEST_Y,
            ESCAPE_ITEM_SPRITE_MOVE_FRAMES,
            ESCAPE_ITEM_SPRITE_MOVE_RADIUS);
        ctx->common.state++;
        break;
    case ESCAPE_ITEM_SPRITE_STATE_MOVE:
        if (XYTransformContext_UpdateAndApplyParabolic(&ctx->pos[0], &ctx->pos[1], ctx->sprite) == FALSE) {
            ctx->common.state++;
        }
        break;
    case ESCAPE_ITEM_SPRITE_STATE_WAIT_FOR_ANIM: {
        if (!ManagedSprite_IsAnimated(ctx->sprite)) {
            ManagedSprite_SetExplicitOamMode(ctx->sprite, GX_OAM_MODE_XLU);
            ctx->spriteAlpha = ESCAPE_ITEM_SPRITE_MAX_ALPHA;
            ctx->bgAlpha = ESCAPE_ITEM_SPRITE_MIN_ALPHA;
            BattleAnimUtil_SetSpriteBgBlending(ctx->common.battleAnimSys, ctx->spriteAlpha, ctx->bgAlpha);
            ctx->common.state++;
        }
        break;
    }
    case ESCAPE_ITEM_SPRITE_STATE_FADEOUT:
        if (ctx->spriteAlpha > ESCAPE_ITEM_SPRITE_MIN_ALPHA) {
            ctx->spriteAlpha--;
        }

        if (ctx->bgAlpha < ESCAPE_ITEM_SPRITE_MAX_ALPHA) {
            ctx->bgAlpha++;
        }

        G2_ChangeBlendAlpha(ctx->spriteAlpha, ctx->bgAlpha);

        if (ctx->spriteAlpha == ESCAPE_ITEM_SPRITE_MIN_ALPHA) {
            ctx->common.state++;
        }
        break;
    default:
        Sprite_DeleteAndFreeResources(ctx->sprite);
        BattleAnimSystem_EndAnimTask(ctx->common.battleAnimSys, task);
        Heap_Free(ctx);
        return;
    }

    ManagedSprite_TickFrame(ctx->sprite);
    SpriteSystem_DrawSprites(ctx->common.primarySpriteManager);
}

void BattleAnimSpriteFunc_EscapeItem(BattleAnimSystem *system, SpriteSystem *spriteSys, SpriteManager *spriteMan, ManagedSprite *sprite)
{
    EscapeItemSpriteContext *ctx = BattleAnimUtil_Alloc(system, sizeof(EscapeItemSpriteContext));
    BattleAnimSystem_GetCommonData(system, &ctx->common);
    ctx->sprite = sprite;

    ManagedSprite_SetPositionXY(ctx->sprite, ESCAPE_ITEM_SPRITE_OFFSET_X, ESCAPE_ITEM_SPRITE_OFFSET_Y);
    ManagedSprite_SetExplicitPriority(ctx->sprite, BattleAnimSystem_GetBgPriority(ctx->common.battleAnimSys, BATTLE_ANIM_BG_EFFECT));

    BattleAnimSystem_StartAnimTask(ctx->common.battleAnimSys, BattleAnimTask_EscapeItemSprite, ctx);
}

void BattleAnimScriptFunc_SetBgGrayscale(BattleAnimSystem *system)
{
    BOOL grayscale = BattleAnimSystem_GetScriptVar(system, 0);
    if (grayscale != FALSE) {
        BattleAnimUtil_MakeBgPalsGrayscale(system);
    } else {
        BattleAnimUtil_ReturnBgPalsToNormal(system);
    }
}

void SetPokemonSpritePriorityContext_DoDarkVoidEffects(SetPokemonSpritePriorityContext *ctx)
{
    switch (ctx->common.state) {
    case 0:
        if (ctx->windowType == 0) {
            GX_SetVisibleWnd(GX_WNDMASK_W0);
            G2_SetWnd0InsidePlane(BATTLE_BG_WNDMASK_3D | BATTLE_BG_WNDMASK_WINDOW | BATTLE_BG_WNDMASK_BASE | BATTLE_BG_WNDMASK_EFFECT, TRUE);
            G2_SetWndOutsidePlane(BATTLE_BG_WNDMASK_3D | BATTLE_BG_WNDMASK_WINDOW | BATTLE_BG_WNDMASK_BASE | BATTLE_BG_WNDMASK_EFFECT | GX_WND_PLANEMASK_OBJ, TRUE);
            G2_SetWnd0Position(0, 160, HW_LCD_WIDTH / 2, HW_LCD_HEIGHT);
            ctx->sinkFullyStartFrame = DARK_VOID_SINK_FULLY_MIN_FRAME + (LCRNG_Next() % DARK_VOID_SINK_FULLY_RNG_FRAME);
        } else {
            GX_SetVisibleWnd(GX_WNDMASK_W0);
            G2_SetWnd0InsidePlane(BATTLE_BG_WNDMASK_3D | BATTLE_BG_WNDMASK_WINDOW | BATTLE_BG_WNDMASK_BASE | BATTLE_BG_WNDMASK_EFFECT, TRUE);
            G2_SetWndOutsidePlane(BATTLE_BG_WNDMASK_3D | BATTLE_BG_WNDMASK_WINDOW | BATTLE_BG_WNDMASK_BASE | BATTLE_BG_WNDMASK_EFFECT | GX_WND_PLANEMASK_OBJ, TRUE);
            G2_SetWnd0Position(HW_LCD_WIDTH / 2, (HW_LCD_HEIGHT / 2) - 10, HW_LCD_WIDTH, HW_LCD_HEIGHT);
            ctx->sinkFullyStartFrame = DARK_VOID_SINK_FULLY_MIN_FRAME + (LCRNG_Next() % DARK_VOID_SINK_FULLY_RNG_FRAME);
        }
        break;
    case 5:
    case 6:
        if (LCRNG_Next() % 2) {
            if (ctx->stepCount == 0) {
                ctx->stepCount++;
                ManagedSprite_OffsetPositionXY(ctx->sprite, 0, DARK_VOID_RANDOM_STEP_Y);
            }
        }
        break;
    case 7:
        if (ctx->stepCount != 1) {
            ctx->stepCount++;
            ManagedSprite_OffsetPositionXY(ctx->sprite, 0, DARK_VOID_RANDOM_STEP_Y);
        }
        break;
    case 10:
    case 11:
        if (LCRNG_Next() % 2) {
            if (ctx->stepCount == 1) {
                ctx->stepCount++;
                ManagedSprite_OffsetPositionXY(ctx->sprite, 0, DARK_VOID_RANDOM_STEP_Y);
            }
        }
        break;
    case 12:
        if (ctx->stepCount != 2) {
            ctx->stepCount++;
            ManagedSprite_OffsetPositionXY(ctx->sprite, 0, DARK_VOID_RANDOM_STEP_Y);
        }
        break;
    case 15:
    case 16:
        if (LCRNG_Next() % 2) {
            if (ctx->stepCount == 2) {
                ctx->stepCount++;
                ManagedSprite_OffsetPositionXY(ctx->sprite, 0, DARK_VOID_RANDOM_STEP_Y);
            }
        }
        break;
    case 17:
        if (ctx->stepCount != 3) {
            ctx->stepCount++;
            ManagedSprite_OffsetPositionXY(ctx->sprite, 0, DARK_VOID_RANDOM_STEP_Y);
        }
        break;
    case 22:
    case 23:
        if (LCRNG_Next() % 2) {
            if (ctx->stepCount == 3) {
                ctx->stepCount++;
                ManagedSprite_OffsetPositionXY(ctx->sprite, 0, DARK_VOID_RANDOM_STEP_Y_L);
            }
        }
        break;
    case 24:
        if (ctx->stepCount != 4) {
            ctx->stepCount++;
            ManagedSprite_OffsetPositionXY(ctx->sprite, 0, DARK_VOID_RANDOM_STEP_Y_L);
        }
        break;
    default:
        if (ctx->common.state > ctx->sinkFullyStartFrame) {
            if (ctx->stepCount < 20) {
                ManagedSprite_OffsetPositionXY(ctx->sprite, 0, DARK_VOID_RANDOM_STEP_Y);

                s16 x, y;
                ManagedSprite_GetPositionXY(ctx->sprite, &x, &y);

                if (y > DARK_VOID_MAX_Y) {
                    ManagedSprite_SetDrawFlag(ctx->sprite, FALSE);
                }

                ctx->stepCount++;
            } else {
                ManagedSprite_SetDrawFlag(ctx->sprite, FALSE);
            }
        }

        break;
    }
}

void BattleAnimTask_SetPokemonSpritePriority(SysTask *task, void *param)
{
    SetPokemonSpritePriorityContext *ctx = param;

    if (ctx->mode != POKEMON_SPRITE_PRIORITY_MODE_DEFAULT) {
        SetPokemonSpritePriorityContext_DoDarkVoidEffects(ctx);
    }

    ctx->common.state++;

    if (ctx->common.state >= ctx->maxFrames) {
        GX_SetVisibleWnd(GX_WNDMASK_NONE);
        G2_SetWnd0InsidePlane(GX_WND_PLANEMASK_NONE, FALSE);
        G2_SetWndOutsidePlane(GX_WND_PLANEMASK_NONE, FALSE);
        G2_SetWnd0Position(0, 0, 0, 0);

        ManagedSprite_SetDrawFlag(ctx->sprite, FALSE);
        SpriteSystem_DrawSprites(ctx->common.pokemonSpriteManager);

        BattleAnimSystem_EndAnimTask(ctx->common.battleAnimSys, task);
        Heap_Free(ctx);
        return;
    }

    ManagedSprite_TickFrame(ctx->sprite);
    SpriteSystem_DrawSprites(ctx->common.pokemonSpriteManager);
}

void BattleAnimScriptFunc_SetPokemonSpritePriority(BattleAnimSystem *system)
{
    SetPokemonSpritePriorityContext *ctx = BattleAnimUtil_Alloc(system, sizeof(SetPokemonSpritePriorityContext));
    BattleAnimSystem_GetCommonData(system, &ctx->common);

    ctx->spriteID = BattleAnimSystem_GetScriptVar(system, SET_POKEMON_SPRITE_PRIORITY_VAR_SPRITE_ID);
    ctx->maxFrames = BattleAnimSystem_GetScriptVar(system, SET_POKEMON_SPRITE_PRIORITY_VAR_MAX_FRAMES);
    ctx->bg = BattleAnimSystem_GetScriptVar(system, SET_POKEMON_SPRITE_PRIORITY_VAR_BG);
    ctx->spritePriority = BattleAnimSystem_GetScriptVar(system, SET_POKEMON_SPRITE_PRIORITY_VAR_SPRITE_PRIORITY);
    ctx->mode = BattleAnimSystem_GetScriptVar(system, SET_POKEMON_SPRITE_PRIORITY_VAR_MODE);
    ctx->windowType = BattleAnimSystem_GetScriptVar(system, SET_POKEMON_SPRITE_PRIORITY_VAR_WINDOW_TYPE);
    ctx->sprite = BattleAnimSystem_GetPokemonSprite(ctx->common.battleAnimSys, ctx->spriteID);
    ctx->stepCount = 0;

    if (ctx->bg != BATTLE_ANIM_BG_NONE) {
        int bgPriority = BattleAnimSystem_GetBgPriority(system, ctx->bg);
        ManagedSprite_SetExplicitPriority(ctx->sprite, bgPriority);
    }

    if (ctx->spritePriority != BATTLE_ANIM_DEFAULT_PRIORITY) {
        ManagedSprite_SetPriority(ctx->sprite, ctx->spritePriority);
    }

    if (BattleAnimSystem_IsDoubleBattle(system) != TRUE) {
        if (BattleAnimSystem_GetScriptVar(system, SET_POKEMON_SPRITE_PRIORITY_VAR_BATTLER) == BATTLER_ROLE_ATTACKER_PARTNER || BattleAnimSystem_GetScriptVar(system, SET_POKEMON_SPRITE_PRIORITY_VAR_BATTLER) == BATTLER_ROLE_DEFENDER_PARTNER) {
            ManagedSprite_SetDrawFlag(ctx->sprite, FALSE);
            Heap_Free(ctx);
            return;
        }
    }

    int battlerRole = BattleAnimSystem_GetScriptVar(system, SET_POKEMON_SPRITE_PRIORITY_VAR_BATTLER);
    int attacker = BattleAnimSystem_GetAttacker(system);
    int defender = BattleAnimSystem_GetDefender(system);

    // Seems like a bug, should probably be == instead of !=
    if (ctx->spritePriority != BATTLE_ANIM_DEFAULT_PRIORITY) {
        int attackerType = BattleAnimUtil_GetBattlerType(system, attacker);
        int defenderType = BattleAnimUtil_GetBattlerType(system, defender);

        switch (battlerRole) {
        case BATTLER_ROLE_ATTACKER:
            switch (attackerType) {
            case BATTLER_TYPE_PLAYER_SIDE_SLOT_1:
                ManagedSprite_SetPriority(ctx->sprite, 20);
                break;
            case BATTLER_TYPE_ENEMY_SIDE_SLOT_1:
                ManagedSprite_SetPriority(ctx->sprite, 10);
                break;
            case BATTLER_TYPE_PLAYER_SIDE_SLOT_2:
                ManagedSprite_SetPriority(ctx->sprite, 10);
                break;
            case BATTLER_TYPE_ENEMY_SIDE_SLOT_2:
                ManagedSprite_SetPriority(ctx->sprite, 20);
                break;
            }
            break;
        case BATTLER_ROLE_ATTACKER_PARTNER:
            switch (attackerType) {
            case BATTLER_TYPE_PLAYER_SIDE_SLOT_1:
                ManagedSprite_SetPriority(ctx->sprite, 10);
                break;
            case BATTLER_TYPE_ENEMY_SIDE_SLOT_1:
                ManagedSprite_SetPriority(ctx->sprite, 20);
                break;
            case BATTLER_TYPE_PLAYER_SIDE_SLOT_2:
                ManagedSprite_SetPriority(ctx->sprite, 20);
                break;
            case BATTLER_TYPE_ENEMY_SIDE_SLOT_2:
                ManagedSprite_SetPriority(ctx->sprite, 10);
                break;
            }
            break;
        case BATTLER_ROLE_DEFENDER:
            switch (defenderType) {
            case BATTLER_TYPE_PLAYER_SIDE_SLOT_1:
                ManagedSprite_SetPriority(ctx->sprite, 20);
                break;
            case BATTLER_TYPE_ENEMY_SIDE_SLOT_1:
                ManagedSprite_SetPriority(ctx->sprite, 10);
                break;
            case BATTLER_TYPE_PLAYER_SIDE_SLOT_2:
                ManagedSprite_SetPriority(ctx->sprite, 10);
                break;
            case BATTLER_TYPE_ENEMY_SIDE_SLOT_2:
                ManagedSprite_SetPriority(ctx->sprite, 20);
                break;
            }
            break;
        case BATTLER_ROLE_DEFENDER_PARTNER:
            switch (defenderType) {
            case BATTLER_TYPE_PLAYER_SIDE_SLOT_1:
                ManagedSprite_SetPriority(ctx->sprite, 10);
                break;
            case BATTLER_TYPE_ENEMY_SIDE_SLOT_1:
                ManagedSprite_SetPriority(ctx->sprite, 20);
                break;
            case BATTLER_TYPE_PLAYER_SIDE_SLOT_2:
                ManagedSprite_SetPriority(ctx->sprite, 20);
                break;
            case BATTLER_TYPE_ENEMY_SIDE_SLOT_2:
                ManagedSprite_SetPriority(ctx->sprite, 10);
                break;
            }
            break;
        }
    }

    BattleAnimSystem_StartAnimTask(ctx->common.battleAnimSys, BattleAnimTask_SetPokemonSpritePriority, ctx);
}

void BattleAnimTask_RenderPokemonSprites(SysTask *task, void *param)
{
    RenderPokemonSpritesContext *ctx = param;

    if (ctx->frames == 0) {
        BattleAnimSystem_EndAnimTask(ctx->common.battleAnimSys, task);
        Heap_Free(ctx);
        return;
    }

    ctx->frames--;

    for (int i = BATTLER_PLAYER_1; i < MAX_BATTLERS; i++) {
        if (ctx->sprites[i] == NULL) {
            continue;
        }

        ManagedSprite_TickFrame(ctx->sprites[i]);
    }

    SpriteSystem_DrawSprites(ctx->common.pokemonSpriteManager);
}

void BattleAnimScriptFunc_RenderPokemonSprites(BattleAnimSystem *system);

void BattleAnimTask_ScrollSwitchedBg(SysTask *task, void *param);

void BattleAnimScriptFunc_ScrollSwitchedBg(BattleAnimSystem *system);
