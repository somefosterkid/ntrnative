#include "applications/poketch/friendship_checker/graphics.h"

#include <nitro.h>

#include "applications/poketch/poketch_animation.h"
#include "applications/poketch/poketch_graphics.h"
#include "applications/poketch/poketch_system.h"
#include "applications/poketch/poketch_task.h"

#include "bg_window.h"
#include "graphics.h"
#include "heap.h"
#include "math_util.h"
#include "narc.h"
#include "pokemon.h"
#include "pokemon_icon.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "system.h"

#include "res/graphics/poketch/poketch.naix"
#include "res/sound/pl_sound_data.naix"

#define TIME_STEPS_PER_FRAME 16

#define POKE_ICON_SIZE 32
#define ICON_RADIUS    16

#define LEFT_EDGE   FX32_CONST(-10)
#define RIGHT_EDGE  FX32_CONST(217)
#define TOP_EDGE    FX32_CONST(-22)
#define BOTTOM_EDGE FX32_CONST(183)

#define NO_COLLISION          0
#define TWO_ICON_COLLISION    1
#define LEFT_EDGE_COLLISION   2
#define RIGHT_EDGE_COLLISION  3
#define TOP_EDGE_COLLISION    4
#define BOTTOM_EDGE_COLLISION 5

enum IconActions {
    ACTION_WANDER = 0,
    ACTION_GATHER,
    ACTION_RUN_AWAY,
    ACTION_SHOW_LIKE,
    ACTION_SHOW_DISLIKE,
    ACTION_JUMP,
};

void PrintDebugLog(const char *text, ...);

void SetupSprites(FriendshipCheckerGraphics *graphics, const FriendshipCheckerData *friendshipData);
void SetupIconMovement(FriendshipCheckerGraphics *graphics, const FriendshipCheckerData *friendshipData);
void SetupTapState(FriendshipCheckerGraphics *graphics);
void SetRandomVelocity(VecFx32 *velocity);

void EndTask(PoketchTaskManager *taskMan);
void Task_InitGraphics(SysTask *task, void *taskMan);
void Task_UpdateGraphics(SysTask *task, void *taskMan);
void Task_FreeBackground(SysTask *task, void *taskMan);

void UpdateTapState(FriendshipCheckerGraphics *graphics, enum TapState newTapState);
void TapStateIdle(FriendshipCheckerGraphics *graphics, const FriendshipCheckerData *friendshipData);
void TapStateFirstTap(FriendshipCheckerGraphics *graphics, const FriendshipCheckerData *friendshipData);
void TapStateHeldTooLong(FriendshipCheckerGraphics *graphics, const FriendshipCheckerData *friendshipData);
void TapStateReleasedFirst(FriendshipCheckerGraphics *graphics, const FriendshipCheckerData *friendshipData);
void TapStateDoubleTap(FriendshipCheckerGraphics *graphics, const FriendshipCheckerData *friendshipData);
void TriggerJumpSequence(FriendshipCheckerGraphics *graphics);

void ShowHeartSprite(FriendshipCheckerGraphics *graphics, int slot);
void ShowShadowSprite(FriendshipCheckerGraphics *graphics, int slot);
void HideActionSprite(FriendshipCheckerGraphics *graphics, int slot);

BOOL NoJumpingMons(FriendshipCheckerGraphics *graphics);
u32 CheckIfTouchingMon(FriendshipCheckerGraphics *graphics);
void RunIconActions(FriendshipCheckerGraphics *graphics, const FriendshipCheckerData *friendshipData);
void UpdateIconAction(FriendshipCheckerGraphics *graphics, int slot, enum IconActions newAction);
static inline void UpdateIconDirection(PokemonGraphic *pokemon);

void LimitIconSpeed(fx32 maxSpeed, u32 slowdownRate, VecFx32 *velocity);
BOOL PointWithinDistance(u32 x, u32 y, u32 distance, const VecFx32 *point);
BOOL VectorIsZero(const VecFx32 *vec);
static inline BOOL VectorIsZeroInline(const VecFx32 *vec);
static inline void InvertVector(VecFx32 *vec);

void HandleWanderAction(FriendshipCheckerGraphics *graphics, const FriendshipCheckerData *friendshipData, int slot);
void HandleGatherAction(FriendshipCheckerGraphics *graphics, const FriendshipCheckerData *friendshipData, int slot);
void HandleRunAwayAction(FriendshipCheckerGraphics *graphics, const FriendshipCheckerData *friendshipData, int slot);
void HandleShowLikeAction(FriendshipCheckerGraphics *graphics, const FriendshipCheckerData *friendshipData, int slot);
void HandleShowDislikeAction(FriendshipCheckerGraphics *graphics, const FriendshipCheckerData *friendshipData, int slot);
void HandleJumpAction(FriendshipCheckerGraphics *graphics, const FriendshipCheckerData *friendshipData, int slot);
void UpdateIconPositions(FriendshipCheckerGraphics *graphics, const FriendshipCheckerData *friendshipData);

BOOL PoketchFriendshipCheckerGraphics_New(FriendshipCheckerGraphics **dest, const FriendshipCheckerData *friendshipData, BgConfig *bgConfig);

void PoketchFriendshipCheckerGraphics_Free(FriendshipCheckerGraphics *graphics);

extern const PoketchTask sFrienshipCheckerTasks[3];

void PoketchFriendshipCheckerGraphics_StartTask(FriendshipCheckerGraphics *graphics, enum FriendshipCheckerGraphicsTask taskID);

BOOL PoketchFriendshipCheckerGraphics_TaskIsNotActive(FriendshipCheckerGraphics *graphics, enum FriendshipCheckerGraphicsTask taskID);

BOOL PoketchFriendshipCheckerGraphics_NoActiveTasks(FriendshipCheckerGraphics *graphics);

void EndTask(PoketchTaskManager *taskMan);

void Task_InitGraphics(SysTask *task, void *taskMan);

void SetupSprites(FriendshipCheckerGraphics *graphics, const FriendshipCheckerData *friendshipData);

void SetRandomVelocity(VecFx32 *velocity);

static inline void UpdateIconDirection(PokemonGraphic *pokemon)
{
    if (pokemon->flipSprite) {
        PoketchAnimation_UpdateAnimationIdx(pokemon->iconSprite, 6);
    } else {
        PoketchAnimation_UpdateAnimationIdx(pokemon->iconSprite, (pokemon->velocity.x > 0) ? 7 : 6);
    }
}

void SetupIconMovement(FriendshipCheckerGraphics *graphics, const FriendshipCheckerData *friendshipData);

void Task_FreeBackground(SysTask *task, void *taskMan);

void SetupTapState(FriendshipCheckerGraphics *graphics);

void UpdateTapState(FriendshipCheckerGraphics *graphics, enum TapState newTapState);

void Task_UpdateGraphics(SysTask *task, void *taskData);

u32 CheckIfTouchingMon(FriendshipCheckerGraphics *graphics);

BOOL PointWithinDistance(u32 x, u32 y, u32 distance, const VecFx32 *point);

void TapStateIdle(FriendshipCheckerGraphics *graphics, const FriendshipCheckerData *friendshipData);

void TapStateFirstTap(FriendshipCheckerGraphics *graphics, const FriendshipCheckerData *friendshipData);

void TapStateHeldTooLong(FriendshipCheckerGraphics *graphics, const FriendshipCheckerData *friendshipData);

void TapStateReleasedFirst(FriendshipCheckerGraphics *graphics, const FriendshipCheckerData *friendshipData);

void TapStateDoubleTap(FriendshipCheckerGraphics *graphics, const FriendshipCheckerData *friendshipData);

void PrintDebugLog(const char *text, ...);

void RunIconActions(FriendshipCheckerGraphics *graphics, const FriendshipCheckerData *friendshipData);

void UpdateIconAction(FriendshipCheckerGraphics *graphics, int slot, enum IconActions newAction)
{
    switch (graphics->pokemon[slot].action) {
    case ACTION_SHOW_LIKE:
        HideActionSprite(graphics, slot);
        break;
    }

    graphics->pokemon[slot].action = newAction;
    graphics->pokemon[slot].jumpState = 0;

    VEC_Set(&graphics->pokemon[slot].iconOffset, 0, 0, 0);

    switch (graphics->pokemon[slot].action) {
    case ACTION_SHOW_LIKE:
        ShowHeartSprite(graphics, slot);
        break;
    }
}

void TriggerJumpSequence(FriendshipCheckerGraphics *graphics)
{
    for (int slot = 0; slot < graphics->friendshipData->monCount; slot++) {
        UpdateIconAction(graphics, slot, ACTION_JUMP);
        graphics->pokemon[slot].collisionCooldown = 0;
    }

    graphics->jumpingMons = graphics->friendshipData->monCount;
}

BOOL NoJumpingMons(FriendshipCheckerGraphics *graphics)
{
    return graphics->jumpingMons == 0;
}

void ShowHeartSprite(FriendshipCheckerGraphics *graphics, int slot)
{
    if (graphics->friendshipData->party[slot].friendship == FRIENDSHIP_LIKE) {
        PoketchAnimation_SetSpritePrority(graphics->animMan, graphics->pokemon[slot].actionSprite, 0);
        PoketchAnimation_UpdateAnimationIdx(graphics->pokemon[slot].actionSprite, graphics->friendshipData->party[slot].intensity - 1);
        PoketchAnimation_HideSprite(graphics->pokemon[slot].actionSprite, FALSE);
    }
}

void ShowShadowSprite(FriendshipCheckerGraphics *graphics, int slot)
{
    PoketchAnimation_SetSpritePrority(graphics->animMan, graphics->pokemon[slot].actionSprite, 2);
    PoketchAnimation_UpdateAnimationIdx(graphics->pokemon[slot].actionSprite, 3);
    PoketchAnimation_HideSprite(graphics->pokemon[slot].actionSprite, FALSE);
}

void HideActionSprite(FriendshipCheckerGraphics *graphics, int slot)
{
    PoketchAnimation_HideSprite(graphics->pokemon[slot].actionSprite, TRUE);
}

void LimitIconSpeed(fx32 maxSpeed, u32 slowdownRate, VecFx32 *velocity)
{
    fx32 speed = VEC_Mag(velocity);

    if (speed > maxSpeed) {
        VecFx32 unitVector;

        speed = (speed * slowdownRate) / 100;

        VEC_Normalize(velocity, &unitVector);
        VEC_Set(velocity, 0, 0, 0);
        VEC_MultAdd(speed, &unitVector, velocity, velocity);
    }
}

BOOL VectorIsZero(const VecFx32 *vec)
{
    return (vec->x == 0) && (vec->y == 0);
}

void HandleWanderAction(FriendshipCheckerGraphics *graphics, const FriendshipCheckerData *friendshipData, int slot);

void HandleGatherAction(FriendshipCheckerGraphics *graphics, const FriendshipCheckerData *friendshipData, int slot);

void HandleRunAwayAction(FriendshipCheckerGraphics *graphics, const FriendshipCheckerData *friendshipData, int slot);

void HandleShowLikeAction(FriendshipCheckerGraphics *graphics, const FriendshipCheckerData *friendshipData, int slot);

void HandleShowDislikeAction(FriendshipCheckerGraphics *graphics, const FriendshipCheckerData *friendshipData, int slot);

void HandleJumpAction(FriendshipCheckerGraphics *graphics, const FriendshipCheckerData *friendshipData, int slot);

void UpdateIconPositions(FriendshipCheckerGraphics *graphics, const FriendshipCheckerData *friendshipData);

static inline BOOL VectorIsZeroInline(const VecFx32 *vec)
{
    return (vec->x == 0) && (vec->y == 0);
}

static inline void InvertVector(VecFx32 *vec)
{
    vec->x *= -1;
    vec->y *= -1;
}
