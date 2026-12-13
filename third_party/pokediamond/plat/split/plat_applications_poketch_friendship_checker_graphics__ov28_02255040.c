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

u32 CheckIfTouchingMon(FriendshipCheckerGraphics *graphics)
{
    int x, y;

    for (int slot = 0; slot < graphics->friendshipData->monCount; slot++) {
        x = graphics->pokemon[slot].position.x >> FX32_SHIFT;
        y = graphics->pokemon[slot].position.y >> FX32_SHIFT;
        x = (graphics->touchX - x) * (graphics->touchX - x);
        y = (graphics->touchY - y) * (graphics->touchY - y);

        if (x + y < (ICON_RADIUS * ICON_RADIUS)) {
            return slot;
        }
    }

    return graphics->friendshipData->monCount;
}

BOOL PointWithinDistance(u32 x, u32 y, u32 distance, const VecFx32 *point)
{
    int deltaX, deltaY;
    int maxDistance;

    x <<= FX32_SHIFT;
    y <<= FX32_SHIFT;

    deltaX = x - point->x;
    deltaY = y - point->y;
    deltaX = (deltaX >> FX32_SHIFT) * deltaX;
    deltaY = (deltaY >> FX32_SHIFT) * deltaY;

    maxDistance = (s64)(distance * distance) << FX32_SHIFT;
    if (maxDistance > (deltaX + deltaY)) {
        return TRUE;
    }

    return FALSE;
}

void TapStateIdle(FriendshipCheckerGraphics *graphics, const FriendshipCheckerData *friendshipData)
{
    if (friendshipData->screenTapped) {
        graphics->tappedOnMonIcon = graphics->touchingMonIcon;
        UpdateTapState(graphics, TAP_STATE_FIRST_TAP);
    }
}

void TapStateFirstTap(FriendshipCheckerGraphics *graphics, const FriendshipCheckerData *friendshipData)
{
    if (friendshipData->screenHeld) {
        graphics->tapStateCounter++;

        if (graphics->tapStateCounter > 6) {
            UpdateTapState(graphics, TAP_STATE_HELD_TOO_LONG);
        }
    } else {
        if (graphics->tappedOnMonIcon) {
            UpdateTapState(graphics, TAP_STATE_IDLE);
        } else {
            UpdateTapState(graphics, TAP_STATE_FIRST_RELEASE);
        }
    }
}

void TapStateHeldTooLong(FriendshipCheckerGraphics *graphics, const FriendshipCheckerData *friendshipData)
{
    if (friendshipData->screenHeld == FALSE) {
        UpdateTapState(graphics, TAP_STATE_IDLE);
    }
}

void TapStateReleasedFirst(FriendshipCheckerGraphics *graphics, const FriendshipCheckerData *friendshipData)
{
    if (friendshipData->screenTapped == FALSE) {
        graphics->tapStateCounter++;

        if (graphics->tapStateCounter > 6) {
            UpdateTapState(graphics, TAP_STATE_IDLE);
        }
    } else {
        if (graphics->touchingMonIcon) {
            graphics->tappedOnMonIcon = TRUE;
            UpdateTapState(graphics, TAP_STATE_FIRST_TAP);
        } else {
            UpdateTapState(graphics, TAP_STATE_DOUBLE_TAP);
        }
    }
}

void TapStateDoubleTap(FriendshipCheckerGraphics *graphics, const FriendshipCheckerData *friendshipData)
{
    if (graphics->tapStateCounter == 0) {
        TriggerJumpSequence(graphics);
        graphics->tapStateCounter++;
    } else {
        if (NoJumpingMons(graphics)) {
            UpdateTapState(graphics, TAP_STATE_IDLE);
        }
    }
}

void PrintDebugLog(const char *text, ...)
{
    if (gSystem.heldKeys & PAD_BUTTON_B) {
        va_list args;
        va_start(args, text);
        va_end(args);
    }
}

void RunIconActions(FriendshipCheckerGraphics *graphics, const FriendshipCheckerData *friendshipData);

void UpdateIconAction(FriendshipCheckerGraphics *graphics, int slot, enum IconActions newAction);

void TriggerJumpSequence(FriendshipCheckerGraphics *graphics);

BOOL NoJumpingMons(FriendshipCheckerGraphics *graphics);

void ShowHeartSprite(FriendshipCheckerGraphics *graphics, int slot);

void ShowShadowSprite(FriendshipCheckerGraphics *graphics, int slot);

void HideActionSprite(FriendshipCheckerGraphics *graphics, int slot);

void LimitIconSpeed(fx32 maxSpeed, u32 slowdownRate, VecFx32 *velocity);

BOOL VectorIsZero(const VecFx32 *vec);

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
