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

UndergroundMapTransitionContext *UndergroundMapTransition_StartTransitionTask(SysTaskFunc func, FieldSystem *fieldSystem, NNS_G2D_VRAM_TYPE vramType);
void UndergroundMapTransition_EndTransitionTask(SysTask *sysTask, UndergroundMapTransitionContext *ctx);
void UndergroundMapTransition_InitSprites(UGMapTransitionSpriteData *spriteData, enum Gender playerGender, NNS_G2D_VRAM_TYPE vramType);
void UndergroundMapTransition_FreeSpriteData(UGMapTransitionSpriteData *spriteData);
void UndergroundMapTransition_InitAnim(UndergroundMapTransitionContext *ctx, UGMapTransitionAnimManager *animManager, int anim);
void UndergroundMapTransition_FreeCurrentAnim(UGMapTransitionAnimManager *animManager);
void UGMapTransitionSpriteData_Init(UGMapTransitionSpriteData *spriteData);
void UndergroundMapTransition_LoadSpriteResources(UGMapTransitionSpriteData *spriteData, enum Gender playerGender, NNS_G2D_VRAM_TYPE vramType);
int UndergroundMapTransition_LoadSpriteResource(SpriteResourceCollection *spriteData, SpriteResourceList **outList, u32 narcMemberIdx);
void UGMapTransitionSpriteData_Free(UGMapTransitionSpriteData *spriteData);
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

extern const u8 sResdatNarcIndices[2][2];

extern const u8 sVRAMTypes[UG_MAP_TRANSITION_COUNT];

void UndergroundMapTransition_EnterStartTask(SysTask *sysTask, void *data);

void UndergroundMapTransition_EnterArriveTask(SysTask *sysTask, void *data);

void UndergroundMapTransition_ExitStartTask(SysTask *sysTask, void *data);

void UndergroundMapTransition_ExitArriveTask(SysTask *sysTask, void *data);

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

void UndergroundMapTransition_FreeCurrentAnim(UGMapTransitionAnimManager *animManager)
{
    animManager->freeAnimContextFunc(animManager);
    memset(animManager, 0, sizeof(UGMapTransitionAnimManager));
}

void UndergroundMapTransition_InitJumpIntoHoleAnim(UGMapTransitionSpriteData *spriteData, UGMapTransitionAnimManager *animManager)
{
    animManager->animContext = Heap_Alloc(HEAP_ID_FIELD1, sizeof(DescendAnimContext));
    memset(animManager->animContext, 0, sizeof(DescendAnimContext));

    DescendAnimContext *ctx = (DescendAnimContext *)animManager->animContext;

    ctx->position.x = 112 * FX32_ONE;
    ctx->position.y = 69 * FX32_ONE;
    ctx->sprite = UndergroundMapTransition_GetSprite(spriteData, UndergroundMapTransition_Template_Player, &ctx->position, 0, NNS_G2D_VRAM_TYPE_2DMAIN);
}

void UndergroundMapTransition_FreeJumpIntoHoleAnim(UGMapTransitionAnimManager *animManager)
{
    DescendAnimContext *ctx = (DescendAnimContext *)animManager->animContext;

    if (animManager->animContext != NULL) {
        Sprite_Delete(ctx->sprite);
        Heap_FreeExplicit(HEAP_ID_FIELD1, animManager->animContext);
        animManager->animContext = NULL;
    }
}

int UndergroundMapTransition_JumpIntoHole(UGMapTransitionAnimManager *animManager)
{
    VecFx32 position;
    DescendAnimContext *ctx = (DescendAnimContext *)animManager->animContext;

    if (ctx->index <= 0x8000) {
        position = ctx->position;
        position.y -= FX_Mul(FX_SinIdx(ctx->index), 16 * FX32_ONE);

        Sprite_SetPosition(ctx->sprite, &position);
        ctx->index += 0x800;
        Sprite_UpdateAnim(ctx->sprite, FX32_ONE);

        if (ctx->index == 0x8000) {
            return ANIMATE_RESULT_START_FADE;
        } else {
            return ANIMATE_RESULT_ONGOING;
        }
    }

    return ANIMATE_RESULT_DONE;
}

void UndergroundMapTransition_InitOpenHoleAnim(UGMapTransitionSpriteData *spriteData, UGMapTransitionAnimManager *animManager)
{
    animManager->animContext = Heap_Alloc(HEAP_ID_FIELD1, sizeof(HoleAnimContext));
    memset(animManager->animContext, 0, sizeof(HoleAnimContext));

    HoleAnimContext *ctx = (HoleAnimContext *)animManager->animContext;

    ctx->position.x = 112 * FX32_ONE;
    ctx->position.y = 96 * FX32_ONE;
    ctx->sprite = UndergroundMapTransition_GetSprite(spriteData, UndergroundMapTransition_Template_Hole, &ctx->position, 1, NNS_G2D_VRAM_TYPE_2DMAIN);
}

void UndergroundMapTransition_FreeOpenHoleAnim(UGMapTransitionAnimManager *animManager)
{
    HoleAnimContext *ctx = (HoleAnimContext *)animManager->animContext;

    if (animManager->animContext != NULL) {
        Sprite_Delete(ctx->sprite);
        Heap_FreeExplicit(HEAP_ID_FIELD1, animManager->animContext);
        animManager->animContext = NULL;
    }
}

int UndergroundMapTransition_OpenHole(UGMapTransitionAnimManager *animManager)
{
    HoleAnimContext *ctx = (HoleAnimContext *)animManager->animContext;

    if (ctx->frames < 7) {
        Sprite_UpdateAnim(ctx->sprite, FX32_ONE);
        ctx->frames++;
        return ANIMATE_RESULT_ONGOING;
    }

    return ANIMATE_RESULT_DONE;
}

void UndergroundMapTransition_InitDescendAnim(UGMapTransitionSpriteData *spriteData, UGMapTransitionAnimManager *animManager)
{
    animManager->animContext = Heap_Alloc(HEAP_ID_FIELD1, sizeof(DescendAnimContext));
    memset(animManager->animContext, 0, sizeof(DescendAnimContext));

    DescendAnimContext *ctx = (DescendAnimContext *)animManager->animContext;

    ctx->position.x = 112 * FX32_ONE;
    ctx->position.y = HW_LCD_HEIGHT * FX32_ONE;
    ctx->sprite = UndergroundMapTransition_GetSprite(spriteData, UndergroundMapTransition_Template_Player, &ctx->position, 0, NNS_G2D_VRAM_TYPE_2DMAIN);
}

void UndergroundMapTransition_FreeDescendAnim(UGMapTransitionAnimManager *animManager)
{
    DescendAnimContext *ctx = (DescendAnimContext *)animManager->animContext;

    if (animManager->animContext != NULL) {
        Sprite_Delete(ctx->sprite);
        Heap_FreeExplicit(HEAP_ID_FIELD1, animManager->animContext);
        animManager->animContext = NULL;
    }
}

int UndergroundMapTransition_Descend(UGMapTransitionAnimManager *animManager)
{
    DescendAnimContext *ctx = (DescendAnimContext *)animManager->animContext;

    ctx->position.y += 8 * FX32_ONE;

    Sprite_SetPosition(ctx->sprite, &ctx->position);
    Sprite_UpdateAnim(ctx->sprite, FX32_ONE);

    if (ctx->index == 0) {
        // move to bottom screen when at bottom of top screen
        if (ctx->position.y >= HW_LCD_HEIGHT * 2 * FX32_ONE) {
            ctx->position.y = -32 * FX32_ONE;
            ctx->index++;
        }
    } else {
        if (ctx->position.y >= 69 * FX32_ONE) {
            ctx->position.y = 69 * FX32_ONE;
            Sprite_SetPosition(ctx->sprite, &ctx->position);
            return ANIMATE_RESULT_DONE;
        }
    }

    return ANIMATE_RESULT_ONGOING;
}

void UndergroundMapTransition_InitAscendAnim(UGMapTransitionSpriteData *spriteData, UGMapTransitionAnimManager *animManager)
{
    animManager->animContext = Heap_Alloc(HEAP_ID_FIELD1, sizeof(AscendAnimContext));
    memset(animManager->animContext, 0, sizeof(AscendAnimContext));

    AscendAnimContext *ctx = (AscendAnimContext *)animManager->animContext;

    ctx->position.x = 112 * FX32_ONE;
    ctx->position.y = 69 * FX32_ONE;
    ctx->sprite = UndergroundMapTransition_GetSprite(spriteData, UndergroundMapTransition_Template_Player, &ctx->position, 0, NNS_G2D_VRAM_TYPE_2DMAIN);

    Sprite_SetAnim(ctx->sprite, PLAYER_ANIM_ASCEND);
}

void UndergroundMapTransition_FreeAscendAnim(UGMapTransitionAnimManager *animManager)
{
    AscendAnimContext *ctx = (AscendAnimContext *)animManager->animContext;

    if (animManager->animContext != NULL) {
        Sprite_Delete(ctx->sprite);
        Heap_FreeExplicit(HEAP_ID_FIELD1, animManager->animContext);
        animManager->animContext = NULL;
    }
}

int UndergroundMapTransition_Ascend(UGMapTransitionAnimManager *animManager)
{
    AscendAnimContext *ctx = (AscendAnimContext *)animManager->animContext;
    int result = ANIMATE_RESULT_ONGOING;

    switch (ctx->state) {
    case ASCEND_STATE_INIT:
        ctx->index += FX32_CONST(0.20f);
        Sprite_UpdateAnim(ctx->sprite, ctx->index);

        if (ctx->index >= 2 * FX32_ONE) {
            ctx->state++;
        }
        break;
    case ASCEND_STATE_BOTTOM_SCREEN:
        if (ctx->position.y > -32 * FX32_ONE) {
            ctx->position.y -= 8 * FX32_ONE;
            Sprite_SetPosition(ctx->sprite, &ctx->position);
            Sprite_UpdateAnim(ctx->sprite, ctx->index);
        } else {
            // move to top screen when at top of bottom screen
            ctx->position.y = HW_LCD_HEIGHT * 2 * FX32_ONE;
            ctx->state++;
        }
        break;
    case ASCEND_STATE_TOP_SCREEN:
        ctx->position.y -= 8 * FX32_ONE;

        Sprite_SetPosition(ctx->sprite, &ctx->position);
        Sprite_UpdateAnim(ctx->sprite, ctx->index);

        if (ctx->position.y < 300 * FX32_ONE) {
            result = ANIMATE_RESULT_START_FADE;
            ctx->state++;
        }
        break;
    case ASCEND_STATE_TOP_SCREEN_FADE:
        if (ctx->position.y > HW_LCD_HEIGHT * FX32_ONE) {
            ctx->position.y -= 8 * FX32_ONE;
            Sprite_SetPosition(ctx->sprite, &ctx->position);
            Sprite_UpdateAnim(ctx->sprite, ctx->index);
        } else {
            ctx->state++;
        }
        break;
    case ASCEND_STATE_END:
        result = ANIMATE_RESULT_DONE;
        break;
    }

    return result;
}

void UndergroundMapTransition_InitEmergeFromHoleAnim(UGMapTransitionSpriteData *spriteData, UGMapTransitionAnimManager *animManager)
{
    animManager->animContext = Heap_Alloc(HEAP_ID_FIELD1, sizeof(AscendAnimContext));
    memset(animManager->animContext, 0, sizeof(AscendAnimContext));

    AscendAnimContext *ctx = (AscendAnimContext *)animManager->animContext;

    ctx->position.x = 112 * FX32_ONE;
    ctx->position.y = 69 * FX32_ONE;
    ctx->sprite = UndergroundMapTransition_GetSprite(spriteData, UndergroundMapTransition_Template_Player, &ctx->position, 0, NNS_G2D_VRAM_TYPE_2DMAIN);

    Sprite_SetAnim(ctx->sprite, PLAYER_ANIM_ASCEND);
    ctx->index = 2 * FX32_ONE;
    Sprite_SetDrawFlag(ctx->sprite, FALSE);
}

void UndergroundMapTransition_FreeEmergeFromHoleAnim(UGMapTransitionAnimManager *animManager)
{
    AscendAnimContext *ctx = (AscendAnimContext *)animManager->animContext;

    if (animManager->animContext != NULL) {
        Sprite_Delete(ctx->sprite);
        Heap_FreeExplicit(HEAP_ID_FIELD1, animManager->animContext);
        animManager->animContext = NULL;
    }
}

int UndergroundMapTransition_EmergeFromHole(UGMapTransitionAnimManager *animManager)
{
    VecFx32 position;
    AscendAnimContext *ctx = (AscendAnimContext *)animManager->animContext;
    int result = ANIMATE_RESULT_ONGOING;

    switch (ctx->state) {
    case EMERGE_FROM_HOLE_INIT:
        Sprite_SetDrawFlag(ctx->sprite, TRUE);
        ctx->state++;
        break;
    case EMERGE_FROM_HOLE_JUMP:
        if (ctx->index <= 0x8000) {
            position = ctx->position;
            position.y -= FX_Mul(FX_SinIdx(ctx->index), 32 * FX32_ONE);

            Sprite_SetPosition(ctx->sprite, &position);
            ctx->index += 0x1000;
            Sprite_UpdateAnim(ctx->sprite, FX32_ONE);
        } else {
            ctx->state++;
        }
        break;
    case EMERGE_FROM_HOLE_SPIN:
        ctx->index -= FX32_CONST(0.40f);
        Sprite_UpdateAnim(ctx->sprite, ctx->index);

        if (ctx->index <= 0) {
            ctx->state++;
        }
        break;
    case EMERGE_FROM_HOLE_END:
        result = ANIMATE_RESULT_DONE;
        break;
    }

    return result;
}

void UndergroundMapTransition_InitCloseHoleAnim(UGMapTransitionSpriteData *spriteData, UGMapTransitionAnimManager *animManager)
{
    animManager->animContext = Heap_Alloc(HEAP_ID_FIELD1, sizeof(HoleAnimContext));
    memset(animManager->animContext, 0, sizeof(HoleAnimContext));

    HoleAnimContext *ctx = (HoleAnimContext *)animManager->animContext;

    ctx->position.x = 112 * FX32_ONE;
    ctx->position.y = 96 * FX32_ONE;
    ctx->sprite = UndergroundMapTransition_GetSprite(spriteData, UndergroundMapTransition_Template_Hole, &ctx->position, 1, NNS_G2D_VRAM_TYPE_2DMAIN);

    Sprite_SetAnim(ctx->sprite, HOLE_ANIM_CLOSE);
}

void UndergroundMapTransition_FreeCloseHoleAnim(UGMapTransitionAnimManager *animManager)
{
    HoleAnimContext *ctx = (HoleAnimContext *)animManager->animContext;

    if (animManager->animContext != NULL) {
        Sprite_Delete(ctx->sprite);
        Heap_FreeExplicit(HEAP_ID_FIELD1, animManager->animContext);
        animManager->animContext = NULL;
    }
}

int UndergroundMapTransition_CloseHole(UGMapTransitionAnimManager *animManager)
{
    HoleAnimContext *ctx = (HoleAnimContext *)animManager->animContext;

    if (ctx->frames < 8) {
        Sprite_UpdateAnim(ctx->sprite, FX32_ONE);
        ctx->frames++;
        return ANIMATE_RESULT_ONGOING;
    }

    return ANIMATE_RESULT_DONE;
}
