#include "underground_map_transition.h"

#include <nitro.h>

#include "generated/genders.h"

#include "field/field_system.h"

#include "bg_window.h"
#include "graphics.h"
#include "gx_layers.h"
#include "heap.h"
#include "map_object.h"
#include "player_avatar.h"
#include "save_player.h"
#include "screen_fade.h"
#include "sound_playback.h"
#include "sprite.h"
#include "sprite_resource.h"
#include "sprite_transfer.h"
#include "sprite_util.h"
#include "sys_task_extensions.h"
#include "sys_task_manager.h"
#include "trainer_info.h"

#include "res/graphics/sprite_templates/underground_map_transition.h"
#include "res/graphics/sprite_templates/underground_map_transition_templates.naix"

typedef struct UGMapTransitionSpriteData {
    SpriteList *spriteList;
    SpriteResourcesHeaderList *resourceHeaders;
    SpriteResourceCollection *spriteResourceCollection[MAX_SPRITE_RESOURCE_GEN4];
    SpriteResourceList *resourceLists[2];
    int dummy[MAX_SPRITE_RESOURCE_GEN4];
    G2dRenderer g2dRenderer;
} UGMapTransitionSpriteData;

struct UGMapTransitionAnimManager;
typedef struct UGMapTransitionAnimManager {
    void *animContext;
    void (*initAnimContextFunc)(UGMapTransitionSpriteData *spriteData, struct UGMapTransitionAnimManager *animManager);
    void (*freeAnimContextFunc)(struct UGMapTransitionAnimManager *animManager);
    int (*animateFunc)(struct UGMapTransitionAnimManager *animManager);
} UGMapTransitionAnimManager;

typedef struct UndergroundMapTransitionContext {
    FieldSystem *fieldSystem;
    UGMapTransitionSpriteData spriteData;
    UGMapTransitionAnimManager animManagers[2];
    int activeAnimCount;
    int state;
    int timer;
    BOOL *isDone;
} UndergroundMapTransitionContext;

typedef struct DescendAnimContext {
    VecFx32 position;
    Sprite *sprite;
    int index;
} DescendAnimContext;

typedef struct AscendAnimContext {
    VecFx32 position;
    Sprite *sprite;
    int state;
    int index;
} AscendAnimContext;

typedef struct HoleAnimContext {
    VecFx32 position;
    Sprite *sprite;
    int frames;
} HoleAnimContext;

enum UGMapTransitionAnim {
    UG_MAP_TRANSITION_ANIM_JUMP_INTO_HOLE = 0,
    UG_MAP_TRANSITION_ANIM_OPEN_HOLE,
    UG_MAP_TRANSITION_ANIM_DESCEND,
    UG_MAP_TRANSITION_ANIM_ASCEND,
    UG_MAP_TRANSITION_ANIM_EMERGE_FROM_HOLE,
    UG_MAP_TRANSITION_ANIM_CLOSE_HOLE,
};

enum UGMapTransitionAnimateResult {
    ANIMATE_RESULT_DONE = 0,
    ANIMATE_RESULT_ONGOING,
    ANIMATE_RESULT_START_FADE,
};

enum UGMapTransitionPlayerAnim {
    PLAYER_ANIM_DESCEND = 0,
    PLAYER_ANIM_ASCEND,
};

enum HoleAnim {
    HOLE_ANIM_OPEN = 0,
    HOLE_ANIM_CLOSE,
};

enum EnterStartTaskState {
    ENTER_START_STATE_INIT = 0,
    ENTER_START_STATE_INIT_ANIMS,
    ENTER_START_STATE_ANIMATE,
    ENTER_START_STATE_WAIT_FOR_FADE,
    ENTER_START_STATE_FREE,
    ENTER_START_STATE_END,
};

enum EnterArriveTaskState {
    ENTER_ARRIVE_STATE_INIT = 0,
    ENTER_ARRIVE_STATE_INIT_ANIM,
    ENTER_ARRIVE_STATE_ANIMATE,
    ENTER_ARRIVE_STATE_WAIT,
    ENTER_ARRIVE_STATE_FREE,
    ENTER_ARRIVE_STATE_END,
};

enum ExitStartTaskState {
    EXIT_START_STATE_INIT = 0,
    EXIT_START_STATE_INIT_ANIM,
    EXIT_START_STATE_WAIT,
    EXIT_START_STATE_ANIMATE,
    EXIT_START_STATE_WAIT_FOR_FADE,
    EXIT_START_STATE_FREE,
    EXIT_START_STATE_END,
};

enum ExitArriveTaskState {
    EXIT_ARRIVE_STATE_INIT = 0,
    EXIT_ARRIVE_STATE_FADE,
    EXIT_ARRIVE_STATE_WAIT_FOR_FADE,
    EXIT_ARRIVE_STATE_ANIMATE_PLAYER,
    EXIT_ARRIVE_STATE_ANIMATE_HOLE,
    EXIT_ARRIVE_STATE_FREE,
    EXIT_ARRIVE_STATE_END,
};

enum AscendState {
    ASCEND_STATE_INIT = 0,
    ASCEND_STATE_BOTTOM_SCREEN,
    ASCEND_STATE_TOP_SCREEN,
    ASCEND_STATE_TOP_SCREEN_FADE,
    ASCEND_STATE_END,
};

enum EmergeFromHoleState {
    EMERGE_FROM_HOLE_INIT = 0,
    EMERGE_FROM_HOLE_JUMP,
    EMERGE_FROM_HOLE_SPIN,
    EMERGE_FROM_HOLE_END,
};

static UndergroundMapTransitionContext *UndergroundMapTransition_StartTransitionTask(SysTaskFunc func, FieldSystem *fieldSystem, NNS_G2D_VRAM_TYPE vramType);
void UndergroundMapTransition_EndTransitionTask(SysTask *sysTask, UndergroundMapTransitionContext *ctx);
void UndergroundMapTransition_InitSprites(UGMapTransitionSpriteData *spriteData, enum Gender playerGender, NNS_G2D_VRAM_TYPE vramType);
static void UndergroundMapTransition_FreeSpriteData(UGMapTransitionSpriteData *spriteData);
void UndergroundMapTransition_InitAnim(UndergroundMapTransitionContext *ctx, UGMapTransitionAnimManager *animManager, int anim);
void UndergroundMapTransition_FreeCurrentAnim(UGMapTransitionAnimManager *animManager);
static void UGMapTransitionSpriteData_Init(UGMapTransitionSpriteData *spriteData);
static void UndergroundMapTransition_LoadSpriteResources(UGMapTransitionSpriteData *spriteData, enum Gender playerGender, NNS_G2D_VRAM_TYPE vramType);
static int UndergroundMapTransition_LoadSpriteResource(SpriteResourceCollection *spriteData, SpriteResourceList **outList, u32 narcMemberIdx);
static void UGMapTransitionSpriteData_Free(UGMapTransitionSpriteData *spriteData);
static void UndergroundMapTransition_InitJumpIntoHoleAnim(UGMapTransitionSpriteData *spriteData, UGMapTransitionAnimManager *animManager);
static void UndergroundMapTransition_FreeJumpIntoHoleAnim(UGMapTransitionAnimManager *animManager);
static int UndergroundMapTransition_JumpIntoHole(UGMapTransitionAnimManager *animManager);
static void UndergroundMapTransition_InitOpenHoleAnim(UGMapTransitionSpriteData *spriteData, UGMapTransitionAnimManager *animManager);
static void UndergroundMapTransition_FreeOpenHoleAnim(UGMapTransitionAnimManager *animManager);
static int UndergroundMapTransition_OpenHole(UGMapTransitionAnimManager *animManager);
static void UndergroundMapTransition_InitDescendAnim(UGMapTransitionSpriteData *spriteData, UGMapTransitionAnimManager *animManager);
static void UndergroundMapTransition_FreeDescendAnim(UGMapTransitionAnimManager *animManager);
static int UndergroundMapTransition_Descend(UGMapTransitionAnimManager *animManager);
static void UndergroundMapTransition_InitAscendAnim(UGMapTransitionSpriteData *spriteData, UGMapTransitionAnimManager *animManager);
static void UndergroundMapTransition_FreeAscendAnim(UGMapTransitionAnimManager *animManager);
static int UndergroundMapTransition_Ascend(UGMapTransitionAnimManager *animManager);
static void UndergroundMapTransition_InitEmergeFromHoleAnim(UGMapTransitionSpriteData *spriteData, UGMapTransitionAnimManager *animManager);
static void UndergroundMapTransition_FreeEmergeFromHoleAnim(UGMapTransitionAnimManager *animManager);
static int UndergroundMapTransition_EmergeFromHole(UGMapTransitionAnimManager *animManager);
static void UndergroundMapTransition_InitCloseHoleAnim(UGMapTransitionSpriteData *spriteData, UGMapTransitionAnimManager *animManager);
static void UndergroundMapTransition_FreeCloseHoleAnim(UGMapTransitionAnimManager *animManager);
static int UndergroundMapTransition_CloseHole(UGMapTransitionAnimManager *animManager);

extern const u8 sResdatNarcIndices[2][2];

extern const u8 sVRAMTypes[UG_MAP_TRANSITION_COUNT];

void UndergroundMapTransition_EnterStartTask(SysTask *sysTask, void *data)
{
    UndergroundMapTransitionContext *ctx = (UndergroundMapTransitionContext *)data;
    int animateResults[2];
    int i;

    if (ctx->spriteData.spriteList) {
        SpriteList_Update(ctx->spriteData.spriteList);
    }

    switch (ctx->state) {
    case ENTER_START_STATE_INIT:
        MapObject_SetPauseMovementOff(PlayerAvatar_GetMapObject(ctx->fieldSystem->playerAvatar));
        PlayerAvatar_SetVisible(ctx->fieldSystem->playerAvatar, FALSE);
        ctx->state++;
        break;
    case ENTER_START_STATE_INIT_ANIMS:
        UndergroundMapTransition_InitAnim(ctx, &ctx->animManagers[UndergroundMapTransition_Template_Player], UG_MAP_TRANSITION_ANIM_JUMP_INTO_HOLE);
        UndergroundMapTransition_InitAnim(ctx, &ctx->animManagers[UndergroundMapTransition_Template_Hole], UG_MAP_TRANSITION_ANIM_OPEN_HOLE);
        ctx->activeAnimCount = 2;
        ctx->state++;
        break;
    case ENTER_START_STATE_ANIMATE:
        for (i = 0; i < ctx->activeAnimCount; i++) {
            animateResults[i] = ctx->animManagers[i].animateFunc(&ctx->animManagers[i]);
        }

        if (animateResults[UndergroundMapTransition_Template_Player] == ANIMATE_RESULT_START_FADE) {
            StartScreenFade(FADE_BOTH_SCREENS, FADE_TYPE_BRIGHTNESS_OUT, FADE_TYPE_BRIGHTNESS_OUT, COLOR_BLACK, 6, 1, HEAP_ID_FIELD1);
        }

        for (i = 0; i < ctx->activeAnimCount; i++) {
            if (animateResults[i] != ANIMATE_RESULT_DONE) {
                break;
            }
        }

        if (i == ctx->activeAnimCount) {
            ctx->state++;
        }
        break;
    case ENTER_START_STATE_WAIT_FOR_FADE:
        if (IsScreenFadeDone()) {
            ctx->state++;
        }
        break;
    case ENTER_START_STATE_FREE:
        for (i = 0; i < ctx->activeAnimCount; i++) {
            UndergroundMapTransition_FreeCurrentAnim(&ctx->animManagers[i]);
        }

        ctx->state++;
        break;
    case ENTER_START_STATE_END:
        *ctx->isDone = TRUE;
        UndergroundMapTransition_EndTransitionTask(sysTask, ctx);
        break;
    }
}

void UndergroundMapTransition_EnterArriveTask(SysTask *sysTask, void *data)
{
    UndergroundMapTransitionContext *ctx = (UndergroundMapTransitionContext *)data;
    GXRgb bgColor = GX_RGB(0, 0, 0);

    if (ctx->state != ENTER_ARRIVE_STATE_END) {
        SpriteList_Update(ctx->spriteData.spriteList);
    }

    switch (ctx->state) {
    case ENTER_ARRIVE_STATE_INIT:
        PlayerAvatar_SetVisible(ctx->fieldSystem->playerAvatar, FALSE);
        ctx->state++;
        break;
    case ENTER_ARRIVE_STATE_INIT_ANIM:
        Bg_LoadPalette(BG_LAYER_SUB_0, &bgColor, sizeof(GXRgb), 0);
        GXLayers_EngineBToggleLayers(GX_PLANEMASK_BG0, FALSE);
        GXLayers_EngineBToggleLayers(GX_PLANEMASK_BG1, FALSE);
        UndergroundMapTransition_InitAnim(ctx, &ctx->animManagers[UndergroundMapTransition_Template_Player], UG_MAP_TRANSITION_ANIM_DESCEND);
        StartScreenFade(FADE_BOTH_SCREENS, FADE_TYPE_BRIGHTNESS_IN, FADE_TYPE_BRIGHTNESS_IN, COLOR_BLACK, 6, 1, HEAP_ID_FIELD1);
        Sound_PlayEffect(SEQ_SE_DP_PYUU_sseq);
        ctx->activeAnimCount = 1;
        ctx->state++;
        break;
    case ENTER_ARRIVE_STATE_ANIMATE:
        int animateResult = ctx->animManagers[UndergroundMapTransition_Template_Player].animateFunc(&ctx->animManagers[UndergroundMapTransition_Template_Player]);

        if (animateResult == ANIMATE_RESULT_DONE && IsScreenFadeDone()) {
            Sound_PlayEffect(SEQ_SE_PL_SUTYA2_sseq_2);
            ctx->state++;
            ctx->timer = -255;
        }
        break;
    case ENTER_ARRIVE_STATE_WAIT:
        ctx->timer += 16;

        if (ctx->timer > 0) {
            ctx->state++;
            PlayerAvatar_SetVisible(ctx->fieldSystem->playerAvatar, TRUE);
        }
        break;
    case ENTER_ARRIVE_STATE_FREE:
        UndergroundMapTransition_FreeCurrentAnim(&ctx->animManagers[UndergroundMapTransition_Template_Player]);
        ctx->state++;
        break;
    case ENTER_ARRIVE_STATE_END:
        *ctx->isDone = TRUE;
        UndergroundMapTransition_EndTransitionTask(sysTask, ctx);
        break;
    }
}

void UndergroundMapTransition_ExitStartTask(SysTask *sysTask, void *data)
{
    UndergroundMapTransitionContext *ctx = (UndergroundMapTransitionContext *)data;

    if (ctx->state != EXIT_START_STATE_END) {
        SpriteList_Update(ctx->spriteData.spriteList);
    }

    switch (ctx->state) {
    case EXIT_START_STATE_INIT:
        PlayerAvatar_SetVisible(ctx->fieldSystem->playerAvatar, FALSE);
        ctx->state++;
        break;
    case EXIT_START_STATE_INIT_ANIM:
        UndergroundMapTransition_InitAnim(ctx, &ctx->animManagers[UndergroundMapTransition_Template_Player], UG_MAP_TRANSITION_ANIM_ASCEND);
        Sound_PlayEffect(SEQ_SE_DP_PYUU2_sseq);
        ctx->activeAnimCount = 1;
        ctx->state++;
        break;
    case EXIT_START_STATE_WAIT:
        ctx->timer -= 32;

        if (ctx->timer < -255) {
            GXLayers_EngineBToggleLayers(GX_PLANEMASK_BG0, FALSE);

            ctx->state++;
        }
        break;
    case EXIT_START_STATE_ANIMATE:
        int animateResult = ctx->animManagers[UndergroundMapTransition_Template_Player].animateFunc(&ctx->animManagers[UndergroundMapTransition_Template_Player]);

        if (animateResult == ANIMATE_RESULT_START_FADE) {
            ctx->timer = 0;
            StartScreenFade(FADE_BOTH_SCREENS, FADE_TYPE_BRIGHTNESS_OUT, FADE_TYPE_BRIGHTNESS_OUT, COLOR_WHITE, 6, 1, HEAP_ID_FIELD1);
        }

        if (animateResult == ANIMATE_RESULT_DONE) {
            ctx->state++;
        }
        break;
    case EXIT_START_STATE_WAIT_FOR_FADE:
        if (IsScreenFadeDone()) {
            ctx->timer = 0;
            ctx->state++;
        }
        break;
    case EXIT_START_STATE_FREE:
        UndergroundMapTransition_FreeCurrentAnim(&ctx->animManagers[UndergroundMapTransition_Template_Player]);
        ctx->state++;
        break;
    case EXIT_START_STATE_END:
        GXLayers_EngineBToggleLayers(GX_PLANEMASK_BG1, FALSE);
        *ctx->isDone = TRUE;
        UndergroundMapTransition_EndTransitionTask(sysTask, ctx);
        break;
    }
}

void UndergroundMapTransition_ExitArriveTask(SysTask *sysTask, void *data)
{
    UndergroundMapTransitionContext *ctx = (UndergroundMapTransitionContext *)data;
    int animateResults[2];

    if (ctx->state != EXIT_ARRIVE_STATE_END) {
        SpriteList_Update(ctx->spriteData.spriteList);
    }

    switch (ctx->state) {
    case EXIT_ARRIVE_STATE_INIT:
        PlayerAvatar_SetVisible(ctx->fieldSystem->playerAvatar, FALSE);
        UndergroundMapTransition_InitAnim(ctx, &ctx->animManagers[UndergroundMapTransition_Template_Player], UG_MAP_TRANSITION_ANIM_EMERGE_FROM_HOLE);
        UndergroundMapTransition_InitAnim(ctx, &ctx->animManagers[UndergroundMapTransition_Template_Hole], UG_MAP_TRANSITION_ANIM_CLOSE_HOLE);
        ctx->activeAnimCount = 2;
        ctx->state++;
        break;
    case EXIT_ARRIVE_STATE_FADE:
        StartScreenFade(FADE_BOTH_SCREENS, FADE_TYPE_BRIGHTNESS_IN, FADE_TYPE_BRIGHTNESS_IN, COLOR_WHITE, 6, 1, HEAP_ID_FIELD1);
        ctx->state++;
        break;
    case EXIT_ARRIVE_STATE_WAIT_FOR_FADE:
        if (IsScreenFadeDone()) {
            Sound_PlayEffect(SEQ_SE_DP_GYURU_sseq);
            ctx->state++;
        }
        break;
    case EXIT_ARRIVE_STATE_ANIMATE_PLAYER:
        animateResults[UndergroundMapTransition_Template_Player] = ctx->animManagers[UndergroundMapTransition_Template_Player].animateFunc(&ctx->animManagers[UndergroundMapTransition_Template_Player]);

        if (animateResults[UndergroundMapTransition_Template_Player] == ANIMATE_RESULT_DONE) {
            PlayerAvatar_SetVisible(ctx->fieldSystem->playerAvatar, TRUE);
            ctx->timer = 6;
            ctx->state++;
        }
        break;
    case EXIT_ARRIVE_STATE_ANIMATE_HOLE:
        animateResults[UndergroundMapTransition_Template_Hole] = ctx->animManagers[UndergroundMapTransition_Template_Hole].animateFunc(&ctx->animManagers[UndergroundMapTransition_Template_Hole]);

        if (ctx->timer <= 0) {
            if (ctx->timer == 0) {
                UndergroundMapTransition_FreeCurrentAnim(&ctx->animManagers[UndergroundMapTransition_Template_Player]);
                ctx->timer--;
            }
        } else {
            ctx->timer--;
        }

        if (animateResults[UndergroundMapTransition_Template_Hole] == ANIMATE_RESULT_DONE) {
            ctx->state++;
        }
        break;
    case EXIT_ARRIVE_STATE_FREE:
        UndergroundMapTransition_FreeCurrentAnim(&ctx->animManagers[UndergroundMapTransition_Template_Hole]);
        ctx->state++;
        break;
    case EXIT_ARRIVE_STATE_END:
        *ctx->isDone = TRUE;
        UndergroundMapTransition_EndTransitionTask(sysTask, ctx);
        break;
    }
}

void UndergroundMapTransition_StartTransition(FieldSystem *fieldSystem, enum UGMapTransition transition, BOOL *isDoneOut);

UndergroundMapTransitionContext *UndergroundMapTransition_StartTransitionTask(SysTaskFunc func, FieldSystem *fieldSystem, NNS_G2D_VRAM_TYPE vramType);

void UndergroundMapTransition_EndTransitionTask(SysTask *sysTask, UndergroundMapTransitionContext *ctx);

void UndergroundMapTransition_InitSprites(UGMapTransitionSpriteData *spriteData, enum Gender playerGender, NNS_G2D_VRAM_TYPE vramType);

void UndergroundMapTransition_FreeSpriteData(UGMapTransitionSpriteData *spriteData);

void UGMapTransitionSpriteData_Init(UGMapTransitionSpriteData *spriteData);

void UndergroundMapTransition_LoadSpriteResources(UGMapTransitionSpriteData *spriteData, enum Gender playerGender, NNS_G2D_VRAM_TYPE vramType);

int UndergroundMapTransition_LoadSpriteResource(SpriteResourceCollection *spriteResources, SpriteResourceList **outList, u32 narcMemberIdx);

void UGMapTransitionSpriteData_Free(UGMapTransitionSpriteData *spriteData);

void UndergroundMapTransition_InitAnim(UndergroundMapTransitionContext *ctx, UGMapTransitionAnimManager *animManager, int anim);

Sprite *UndergroundMapTransition_GetSprite(UGMapTransitionSpriteData *spriteData, int templateIdx, VecFx32 *position, int priority, NNS_G2D_VRAM_TYPE vramType);

void UndergroundMapTransition_FreeCurrentAnim(UGMapTransitionAnimManager *animManager);

void UndergroundMapTransition_InitJumpIntoHoleAnim(UGMapTransitionSpriteData *spriteData, UGMapTransitionAnimManager *animManager);

void UndergroundMapTransition_FreeJumpIntoHoleAnim(UGMapTransitionAnimManager *animManager);

int UndergroundMapTransition_JumpIntoHole(UGMapTransitionAnimManager *animManager);

void UndergroundMapTransition_InitOpenHoleAnim(UGMapTransitionSpriteData *spriteData, UGMapTransitionAnimManager *animManager);

void UndergroundMapTransition_FreeOpenHoleAnim(UGMapTransitionAnimManager *animManager);

int UndergroundMapTransition_OpenHole(UGMapTransitionAnimManager *animManager);

void UndergroundMapTransition_InitDescendAnim(UGMapTransitionSpriteData *spriteData, UGMapTransitionAnimManager *animManager);

void UndergroundMapTransition_FreeDescendAnim(UGMapTransitionAnimManager *animManager);

int UndergroundMapTransition_Descend(UGMapTransitionAnimManager *animManager);

void UndergroundMapTransition_InitAscendAnim(UGMapTransitionSpriteData *spriteData, UGMapTransitionAnimManager *animManager);

void UndergroundMapTransition_FreeAscendAnim(UGMapTransitionAnimManager *animManager);

int UndergroundMapTransition_Ascend(UGMapTransitionAnimManager *animManager);

void UndergroundMapTransition_InitEmergeFromHoleAnim(UGMapTransitionSpriteData *spriteData, UGMapTransitionAnimManager *animManager);

void UndergroundMapTransition_FreeEmergeFromHoleAnim(UGMapTransitionAnimManager *animManager);

int UndergroundMapTransition_EmergeFromHole(UGMapTransitionAnimManager *animManager);

void UndergroundMapTransition_InitCloseHoleAnim(UGMapTransitionSpriteData *spriteData, UGMapTransitionAnimManager *animManager);

void UndergroundMapTransition_FreeCloseHoleAnim(UGMapTransitionAnimManager *animManager);

int UndergroundMapTransition_CloseHole(UGMapTransitionAnimManager *animManager);
