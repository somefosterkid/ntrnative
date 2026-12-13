#include "battle_anim/script_funcs_4.h"

#include <nitro.h>

#include "constants/battle/battle_anim.h"
#include "constants/graphics.h"

#include "battle_anim/battle_anim_helpers.h"
#include "battle_anim/battle_anim_system.h"
#include "battle_anim/battle_anim_util.h"

#include "battle_script_battlers.h"
#include "bg_window.h"
#include "heap.h"
#include "math_util.h"
#include "pokemon_sprite.h"
#include "sprite_system.h"
#include "sys_task_manager.h"

// -------------------------------------------------------------------
// Taunt Sprite
// -------------------------------------------------------------------
typedef struct TauntSpriteContext {
    u8 state;
    u8 fadeInCycles[3];
    u8 fadeInFrames;
    u8 handCount;
    u8 spriteAlpha;
    u8 bgAlpha;
    BattleAnimSystem *battleAnimSys;
    SpriteSystem *spriteSys;
    SpriteManager *spriteMan;
    ManagedSprite *handSprites[3];
    XYTransformContext unused;
} TauntSpriteContext;

enum TauntSpriteState {
    TAUNT_SPRITE_STATE_FADE_IN = 0,
    TAUNT_SPRITE_STATE_FADE_OUT,
};

#define TAUNT_SPRITE_VAR_HAND_COUNT 0
#define TAUNT_SPRITE_HAND_0_POS_X   128
#define TAUNT_SPRITE_HAND_0_POS_Y   80
#define TAUNT_SPRITE_MIN_ALPHA      0
#define TAUNT_SPRITE_MAX_ALPHA      15
#define TAUNT_SPRITE_FADE_IN_FRAMES 45

// -------------------------------------------------------------------
// Taunt Sprite
// -------------------------------------------------------------------
typedef struct HelpingHandSpriteContext {
    u8 state;
    u8 unused0[6];
    u8 unused1;
    u8 handCount;
    u8 spriteAlpha;
    u8 bgAlpha;
    BattleAnimSystem *battleAnimSys;
    SpriteSystem *spriteSys;
    SpriteManager *spriteMan;
    ManagedSprite *handSprites[6];
    int currentPair;
    ManagedSprite *hand1;
    ManagedSprite *hand2;
    XYTransformContext hand1Pos;
    XYTransformContext hand2Pos;
} HelpingHandSpriteContext;

enum HelpingHandSpriteState {
    HELPING_HAND_SPRITE_STATE_FADE_IN = 0,
    HELPING_HAND_SPRITE_STATE_SETUP_MOVE,
    HELPING_HAND_SPRITE_STATE_MOVE,
    HELPING_HAND_SPRITE_STATE_FADE_OUT,
};

#define HELPING_HAND_SPRITE_VAR_HAND_COUNT 0
#define HELPING_HAND_SPRITE_MIN_ALPHA      0
#define HELPING_HAND_SPRITE_MAX_ALPHA      15
#define HELPING_HAND_SPRITE_PAIR_0         0
#define HELPING_HAND_SPRITE_PAIR_1         1
#define HELPING_HAND_SPRITE_PAIR_2         2
#define HELPING_HAND_SPRITE_PAIR_3         3

// -------------------------------------------------------------------
// Assist Sprite
// -------------------------------------------------------------------
#define ASSIST_SPRITE_MAX_PAWS 20

typedef struct AssistPawSprite {
    BattleAnimSystem *battleAnimSys;
    SpriteSystem *spriteSys;
    SpriteManager *spriteMan;
    u8 state;
    u8 step;
    u8 delay;
    u8 destIndex;
    ManagedSprite *sprite;
    XYTransformContext pos;
    f32 scale;
    int *outerState;
} AssistPawSprite;

enum AssistPawSpriteState {
    ASSIST_PAW_SPRITE_STATE_DELAY_1 = 0,
    ASSIST_PAW_SPRITE_STATE_ENABLE_DRAW,
    ASSIST_PAW_SPRITE_STATE_GROW,
    ASSIST_PAW_SPRITE_STATE_SHRINK,
    ASSIST_PAW_SPRITE_STATE_ADVANCE_OUTER_1,
    ASSIST_PAW_SPRITE_STATE_DELAY_2,
    ASSIST_PAW_SPRITE_STATE_SETUP_MOVE,
    ASSIST_PAW_SPRITE_STATE_MOVE,

    ASSIST_PAW_SPRITE_OUTER_STATE_INIT = 0,
    ASSIST_PAW_SPRITE_OUTER_STATE_SCALE_DONE,
    ASSIST_PAW_SPRITE_OUTER_STATE_MOVE,
    ASSIST_PAW_SPRITE_OUTER_STATE_DONE,
};

typedef struct AssistSpriteContext {
    u8 state;
    u8 unused0;
    u8 pawCount;
    u8 unused1;
    u8 unused2;
    BattleAnimSystem *battleAnimSys;
    SpriteSystem *spriteSys;
    SpriteManager *spriteMan;
    AssistPawSprite paws[ASSIST_SPRITE_MAX_PAWS];
    int pawStates[ASSIST_SPRITE_MAX_PAWS];
} AssistSpriteContext;

enum AssistSpriteState {
    ASSIST_SPRITE_STATE_WAIT_FOR_SCALE = 0,
    ASSIST_SPRITE_STATE_BEGIN_MOVE,
    ASSIST_SPRITE_STATE_WAIT_FOR_DONE,
    ASSIST_SPRITE_STATE_CLEANUP,
};

#define ASSIST_SPRITE_VAR_PAW_COUNT          0 // Is overwritten anyway
#define ASSIST_SPRITE_DEFAULT_PAW_COUNT      12
#define ASSIST_SPRITE_CONFIG_COUNT           6
#define ASSIST_SPRITE_PAW_OFFSET_Y           0
#define ASSIST_SPRITE_PAW_OFFSET_X           1
#define ASSIST_SPRITE_PAW_RANDOM_Y           2
#define ASSIST_SPRITE_PAW_RANDOM_X           3
#define ASSIST_SPRITE_PAW_SCALE              1.0f
#define ASSIST_SPRITE_PAW_SCALE_STEP         0.1f
#define ASSIST_SPRITE_PAW_SCALE_STEPS        3
#define ASSIST_SPRITE_TASK_BASE_PRIORITY     1100
#define ASSIST_SPRITE_PAW_BASE_DELAY         10
#define ASSIST_SPRITE_PAW_RANDOM_DELAY       10
#define ASSIST_SPRITE_PAW_MOVE_DELAY         30
#define ASSIST_SPRITE_PAW_MOVE_BASE_FRAMES   10
#define ASSIST_SPRITE_PAW_MOVE_RANDOM_FRAMES 10

// -------------------------------------------------------------------
// Camouflage
// -------------------------------------------------------------------
typedef struct CamouflageContext {
    int timer;
    BattleAnimScriptFuncCommon common;
    ManagedSprite *maskSprite;
    ManagedSprite *xluSprite;
    BgScrollContext *bgScroll;
    AlphaFadeContext alpha;
} CamouflageContext;

enum CamouflageState {
    CAMOUFLAGE_STATE_INIT = 0,
    CAMOUFLAGE_STATE_FADE_OUT,
    CAMOUFLAGE_STATE_SCROLL,
    CAMOUFLAGE_STATE_FADE_IN,
};

#define CAMOUFLAGE_SPRITE_START_ALPHA   16
#define CAMOUFLAGE_SPRITE_END_ALPHA     2
#define CAMOUFLAGE_OTHER_START_ALPHA    2
#define CAMOUFLAGE_OTHER_END_ALPHA      16
#define CAMOUFLAGE_ALPHA_FADE_FRAMES    16
#define CAMOUFLAGE_BG_SCROLL_START_Y    0
#define CAMOUFLAGE_BG_SCROLL_END_Y      160
#define CAMOUFLAGE_BG_SCROLL_ANGLE_STEP DEG_TO_IDX(2)
#define CAMOUFLAGE_BG_SCROLL_AMPLITUDE  FX32_CONST(12)
#define CAMOUFLAGE_BG_SCROLL_SPEED      200
#define CAMOUFLAGE_BG_SCROLL_FRAMES     120

// -------------------------------------------------------------------
// Metal Claw Sprite
// -------------------------------------------------------------------
#define METAL_CLAW_SPRITE_CLAW_COUNT 4

typedef struct MetalClawSpriteContext {
    BattleAnimScriptFuncCommon common;
    s16 rightClawDelay;
    s16 counters[METAL_CLAW_SPRITE_CLAW_COUNT];
    ManagedSprite *sprites[METAL_CLAW_SPRITE_CLAW_COUNT];
} MetalClawSpriteContext;

#define METAL_CLAW_SPRITE_CLAW_L1             0
#define METAL_CLAW_SPRITE_CLAW_L2             1
#define METAL_CLAW_SPRITE_CLAW_R1             2
#define METAL_CLAW_SPRITE_CLAW_R2             3
#define METAL_CLAW_SPRITE_CLAW_OFFSET_X       32
#define METAL_CLAW_SPRITE_CLAW_OFFSET_Y       32
#define METAL_CLAW_SPRITE_RIGHT_CLAW_DELAY    10 // Delay in frames before the second claw appears
#define METAL_CLAW_SPRITE_CLAW_VISIBLE_FRAMES 40

// -------------------------------------------------------------------
// Ingrain Sprite
// -------------------------------------------------------------------
#define INGRAIN_SPRITE_VINE_COUNT         4
#define INGRAIN_SPRITE_PALETTE_FADE_COUNT 6

typedef struct IngrainSpriteContext {
    BattleAnimScriptFuncCommon common;
    int paletteOffset;
    s16 unused0;
    s16 delayCounters[INGRAIN_SPRITE_VINE_COUNT];
    ManagedSprite *vineSprites[INGRAIN_SPRITE_VINE_COUNT];
    PaletteFadeContext *paletteFades[INGRAIN_SPRITE_PALETTE_FADE_COUNT];
    int bgAlpha;
    int spriteAlpha;
} IngrainSpriteContext;

#define INGRAIN_SPRITE_VINE_LL               0 // Lower Left
#define INGRAIN_SPRITE_VINE_UR               1 // Upper Right
#define INGRAIN_SPRITE_VINE_LR               2 // Lower Right
#define INGRAIN_SPRITE_VINE_UL               3 // Upper Left
#define INGRAIN_SPRITE_UPPER_VINE_OFFSET_X   40
#define INGRAIN_SPRITE_UPPER_VINE_OFFSET_Y   4
#define INGRAIN_SPRITE_LOWER_VINE_OFFSET_X   32
#define INGRAIN_SPRITE_LOWER_VINE_OFFSET_Y   0
#define INGRAIN_SPRITE_PRIORITY_BEHIND       10
#define INGRAIN_SPRITE_PRIORITY_INFRONT      18
#define INGRAIN_SPRITE_VINE_Y_PLAYER         140
#define INGRAIN_SPRITE_VINE_Y_ENEMY          84
#define INGRAIN_SPRITE_VINE_MAX_DELAY        20
#define INGRAIN_SPRITE_VINE_MIN_ALPHA        0
#define INGRAIN_SPRITE_VINE_MAX_ALPHA        15
#define INGRAIN_SPRITE_VINE_ALPHA_FADE_DELAY 110
#define INGRAIN_SPRITE_VINE_PAL_FADE_DELAY_1 50 // To White
#define INGRAIN_SPRITE_VINE_PAL_FADE_DELAY_2 60 // To Normal
#define INGRAIN_SPRITE_VINE_PAL_FADE_DELAY_3 70 // To White
#define INGRAIN_SPRITE_VINE_PAL_FADE_DELAY_4 80 // To Normal
#define INGRAIN_SPRITE_VINE_PAL_FADE_DELAY_5 90 // To White
#define INGRAIN_SPRITE_VINE_PAL_FADE_DELAY_6 100 // To Normal
#define INGRAIN_SPRITE_PAL_FADE_INTERVAL     (-2) // Essentially same as 0
#define INGRAIN_SPRITE_PAL_FADE_STEP         2
#define INGRAIN_SPRITE_PAL_FADE_START_FRAC   0
#define INGRAIN_SPRITE_PAL_FADE_END_FRAC     14
#define INGRAIN_SPRITE_PAL_FADE_COLOR        RGBA_WHITE
#define INGRAIN_SPRITE_PAL_FADE_TASK_PRIO    1002

// Unused, was maybe used for some position manipulation but got removed from the looks of it.
extern const u8 sTauntSpriteFadeInFrames[][2];

void BattleAnimTask_TauntSprite(SysTask *task, void *param)
{
    int i;
    TauntSpriteContext *ctx = param;

    switch (ctx->state) {
    case TAUNT_SPRITE_STATE_FADE_IN:
        if (ctx->spriteAlpha < TAUNT_SPRITE_MAX_ALPHA) {
            ctx->spriteAlpha++;
        }

        if (ctx->bgAlpha > TAUNT_SPRITE_MIN_ALPHA) {
            ctx->bgAlpha--;
        }

        G2_ChangeBlendAlpha(ctx->spriteAlpha, ctx->bgAlpha);
        ctx->fadeInFrames++;

        for (i = 0; i < ctx->handCount; i++) {
            s16 x, y;
            ManagedSprite_GetPositionXY(ctx->handSprites[i], &x, &y);

            if (ctx->fadeInFrames >= sTauntSpriteFadeInFrames[i][0]) {
                ctx->fadeInCycles[i]++;

                if (ctx->fadeInCycles[i] >= sTauntSpriteFadeInFrames[i][1]) {
                    ctx->fadeInCycles[i] = 0;
                }
            }
        }

        if (ctx->fadeInFrames >= TAUNT_SPRITE_FADE_IN_FRAMES) {
            ctx->state++;
        }
        break;
    case TAUNT_SPRITE_STATE_FADE_OUT:
        if (ctx->spriteAlpha > TAUNT_SPRITE_MIN_ALPHA) {
            ctx->spriteAlpha--;
        }

        if (ctx->bgAlpha < TAUNT_SPRITE_MAX_ALPHA) {
            ctx->bgAlpha++;
        }

        if (ctx->spriteAlpha == TAUNT_SPRITE_MIN_ALPHA && ctx->bgAlpha == TAUNT_SPRITE_MAX_ALPHA) {
            ctx->state++;
        }

        G2_ChangeBlendAlpha(ctx->spriteAlpha, ctx->bgAlpha);
        break;
    default:
        for (i = 0; i < ctx->handCount; i++) {
            Sprite_DeleteAndFreeResources(ctx->handSprites[i]);
        }

        BattleAnimSystem_EndAnimTask(ctx->battleAnimSys, task);
        Heap_Free(ctx);

        return;
    }

    for (i = 0; i < ctx->handCount; i++) {
        Sprite_TickFrame(ctx->handSprites[i]->sprite);
    }

    SpriteSystem_DrawSprites(ctx->spriteMan);
}

void BattleAnimSpriteFunc_Taunt(BattleAnimSystem *system, SpriteSystem *spriteSys, SpriteManager *spriteMan, ManagedSprite *sprite)
{
    int i;
    SpriteTemplate template;

    TauntSpriteContext *ctx = Heap_Alloc(BattleAnimSystem_GetHeapID(system), sizeof(TauntSpriteContext));

    GF_ASSERT(ctx != NULL);

    ctx->fadeInFrames = 0;
    ctx->state = TAUNT_SPRITE_STATE_FADE_IN;
    ctx->spriteSys = spriteSys;
    ctx->spriteMan = spriteMan;
    ctx->battleAnimSys = system;

    template = BattleAnimSystem_GetLastSpriteTemplate(system);
    BattleAnimUtil_SetSpriteBgBlending(ctx->battleAnimSys, BATTLE_ANIM_DEFAULT_ALPHA, BATTLE_ANIM_DEFAULT_ALPHA);

    ctx->handCount = BattleAnimSystem_GetScriptVar(ctx->battleAnimSys, TAUNT_SPRITE_VAR_HAND_COUNT);
    ctx->spriteAlpha = TAUNT_SPRITE_MIN_ALPHA;
    ctx->bgAlpha = TAUNT_SPRITE_MAX_ALPHA;

    G2_ChangeBlendAlpha(ctx->spriteAlpha, ctx->bgAlpha);
    ctx->handSprites[0] = sprite;

    for (i = 1; i < ctx->handCount; i++) {
        ctx->handSprites[i] = SpriteSystem_NewSprite(ctx->spriteSys, ctx->spriteMan, &template);
    }

    if (BattleAnimUtil_GetBattlerSide(system, BattleAnimSystem_GetDefender(system)) == BTLSCR_PLAYER) {
        if (BattleAnimUtil_GetBattlerSide(system, BattleAnimSystem_GetDefender(system)) == BTLSCR_PLAYER
            && BattleAnimUtil_GetBattlerSide(system, BattleAnimSystem_GetAttacker(system)) == BTLSCR_PLAYER) {
            ManagedSprite_SetAnim(ctx->handSprites[0], 0);
        } else {
            ManagedSprite_SetAnim(ctx->handSprites[0], 1);
        }

        ManagedSprite_SetPositionXY(ctx->handSprites[0], TAUNT_SPRITE_HAND_0_POS_X, TAUNT_SPRITE_HAND_0_POS_Y);
    } else {
        if (BattleAnimUtil_GetBattlerSide(system, BattleAnimSystem_GetDefender(system)) == BTLSCR_ENEMY
            && BattleAnimUtil_GetBattlerSide(system, BattleAnimSystem_GetAttacker(system)) == BTLSCR_ENEMY) {
            ManagedSprite_SetAnim(ctx->handSprites[0], 1);
        } else {
            ManagedSprite_SetAnim(ctx->handSprites[0], 0);
        }

        ManagedSprite_SetPositionXY(ctx->handSprites[0], TAUNT_SPRITE_HAND_0_POS_X, TAUNT_SPRITE_HAND_0_POS_Y);
    }

    for (i = 0; i < ctx->handCount; i++) {
        ctx->fadeInCycles[i] = 0;
        ManagedSprite_SetAffineOverwriteMode(ctx->handSprites[i], AFFINE_OVERWRITE_MODE_DOUBLE);
        ManagedSprite_SetExplicitOamMode(ctx->handSprites[i], GX_OAM_MODE_XLU);

        if (BattleAnimSystem_IsContest(ctx->battleAnimSys) == TRUE) {
            ManagedSprite_SetAffineScale(ctx->handSprites[i], -1.0f, 1.0f);
        }
    }

    BattleAnimSystem_StartAnimTaskEx(system, BattleAnimTask_TauntSprite, ctx, 1100);
}

extern const Point2D sHelpingHandSpritePositions[];

extern const Point2D sHelpingHandPairMovementDests[][2];

extern const u8 sHelpingHandPairMovementFrames[];

void BattleAnimTask_HelpingHandSprite(SysTask *task, void *param);

void BattleAnimSpriteFunc_HelpingHand(BattleAnimSystem *system, SpriteSystem *spriteSys, SpriteManager *spriteMan, ManagedSprite *sprite);

extern const Point2D sAssistPawSpriteDestinations[ASSIST_SPRITE_CONFIG_COUNT];

void BattleAnimTask_AssistPaw(SysTask *task, void *param);

void BattleAnimTask_AssistSprite(SysTask *task, void *param);

extern const s16 sAssistPawOffsets[ASSIST_SPRITE_CONFIG_COUNT][4];

void BattleAnimSpriteFunc_Assist(BattleAnimSystem *system, SpriteSystem *spriteSys, SpriteManager *spriteMan, ManagedSprite *sprite);

void BattleAnimTask_Camouflage(SysTask *task, void *param);

void BattleAnimScriptFunc_Camouflage(BattleAnimSystem *system);

void BattleAnimUtil_TickSpriteIfVisible(ManagedSprite *sprite);

void BattleAnimTask_MetalClawSprite(SysTask *task, void *param);

void BattleAnimSpriteFunc_MetalClaw(BattleAnimSystem *system, SpriteSystem *spriteSys, SpriteManager *spriteMan, ManagedSprite *sprite);

void BattleAnimTask_IngrainSprite(SysTask *task, void *param);

void BattleAnimSpriteFunc_Ingrain(BattleAnimSystem *system, SpriteSystem *spriteSys, SpriteManager *spriteMan, ManagedSprite *sprite);
