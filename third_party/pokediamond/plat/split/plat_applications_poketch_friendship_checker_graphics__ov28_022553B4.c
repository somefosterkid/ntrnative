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

static void SetupSprites(FriendshipCheckerGraphics *graphics, const FriendshipCheckerData *friendshipData);
static void SetupIconMovement(FriendshipCheckerGraphics *graphics, const FriendshipCheckerData *friendshipData);
static void SetupTapState(FriendshipCheckerGraphics *graphics);
void SetRandomVelocity(VecFx32 *velocity);

static void EndTask(PoketchTaskManager *taskMan);
static void Task_InitGraphics(SysTask *task, void *taskMan);
static void Task_UpdateGraphics(SysTask *task, void *taskMan);
static void Task_FreeBackground(SysTask *task, void *taskMan);

static void UpdateTapState(FriendshipCheckerGraphics *graphics, enum TapState newTapState);
static void TapStateIdle(FriendshipCheckerGraphics *graphics, const FriendshipCheckerData *friendshipData);
static void TapStateFirstTap(FriendshipCheckerGraphics *graphics, const FriendshipCheckerData *friendshipData);
static void TapStateHeldTooLong(FriendshipCheckerGraphics *graphics, const FriendshipCheckerData *friendshipData);
static void TapStateReleasedFirst(FriendshipCheckerGraphics *graphics, const FriendshipCheckerData *friendshipData);
static void TapStateDoubleTap(FriendshipCheckerGraphics *graphics, const FriendshipCheckerData *friendshipData);
static void TriggerJumpSequence(FriendshipCheckerGraphics *graphics);

static void ShowHeartSprite(FriendshipCheckerGraphics *graphics, int slot);
void ShowShadowSprite(FriendshipCheckerGraphics *graphics, int slot);
void HideActionSprite(FriendshipCheckerGraphics *graphics, int slot);

static BOOL NoJumpingMons(FriendshipCheckerGraphics *graphics);
static u32 CheckIfTouchingMon(FriendshipCheckerGraphics *graphics);
static void RunIconActions(FriendshipCheckerGraphics *graphics, const FriendshipCheckerData *friendshipData);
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

void UpdateIconAction(FriendshipCheckerGraphics *graphics, int slot, enum IconActions newAction);

void TriggerJumpSequence(FriendshipCheckerGraphics *graphics);

BOOL NoJumpingMons(FriendshipCheckerGraphics *graphics);

void ShowHeartSprite(FriendshipCheckerGraphics *graphics, int slot);

void ShowShadowSprite(FriendshipCheckerGraphics *graphics, int slot);

void HideActionSprite(FriendshipCheckerGraphics *graphics, int slot);

void LimitIconSpeed(fx32 maxSpeed, u32 slowdownRate, VecFx32 *velocity);

BOOL VectorIsZero(const VecFx32 *vec);

void HandleWanderAction(FriendshipCheckerGraphics *graphics, const FriendshipCheckerData *friendshipData, int slot)
{
    PrintDebugLog(" icon[%d] Default\n", slot);

    if (friendshipData->screenHeld == FALSE) {
        LimitIconSpeed(768, 96, &graphics->pokemon[slot].velocity);
    } else {
        if (graphics->touchingMonIcon == FALSE) {
            if (PointWithinDistance(graphics->touchX, graphics->touchY, 48, &graphics->pokemon[slot].position)) {
                if (friendshipData->party[slot].friendship != FRIENDSHIP_HATE) {
                    UpdateIconAction(graphics, slot, ACTION_GATHER);
                    HandleGatherAction(graphics, friendshipData, slot);
                } else {
                    UpdateIconAction(graphics, slot, ACTION_RUN_AWAY);
                    HandleRunAwayAction(graphics, friendshipData, slot);
                }
            }
        } else if (graphics->touchedMonIdx == slot) {
            if (PointWithinDistance(graphics->touchX, graphics->touchY, 8, &graphics->pokemon[slot].position)) {
                if (friendshipData->party[slot].friendship != FRIENDSHIP_HATE) {
                    UpdateIconAction(graphics, slot, ACTION_SHOW_LIKE);
                } else {
                    UpdateIconAction(graphics, slot, ACTION_SHOW_DISLIKE);
                }
            }
        }
    }
}

void HandleGatherAction(FriendshipCheckerGraphics *graphics, const FriendshipCheckerData *friendshipData, int slot)
{
    PrintDebugLog(" icon[%d] ReaLike\n", slot);

    if (friendshipData->screenHeld && PointWithinDistance(graphics->touchX, graphics->touchY, 64, &graphics->pokemon[slot].position)) {
        static const u8 speedFactor[] = {
            100, 150, 175, 200
        };

        if ((graphics->touchingMonIcon == FALSE) || (graphics->touchedMonIdx == slot)) {
            if (PointWithinDistance(graphics->touchX, graphics->touchY, 8, &graphics->pokemon[slot].position)) {
                UpdateIconAction(graphics, slot, ACTION_SHOW_LIKE);
            } else {
                VecFx32 velocity;

                VEC_Set(&velocity, graphics->touchX << FX32_SHIFT, graphics->touchY << FX32_SHIFT, 0);
                VEC_Subtract(&velocity, &graphics->pokemon[slot].position, &velocity);
                VEC_Normalize(&velocity, &velocity);

                velocity.x = (velocity.x * speedFactor[friendshipData->party[slot].intensity]) / 100;
                velocity.y = (velocity.y * speedFactor[friendshipData->party[slot].intensity]) / 100;
                velocity.x /= TIME_STEPS_PER_FRAME;
                velocity.y /= TIME_STEPS_PER_FRAME;

                graphics->pokemon[slot].velocity = velocity;
            }
        }
    } else {
        UpdateIconAction(graphics, slot, ACTION_WANDER);
    }
}

void HandleRunAwayAction(FriendshipCheckerGraphics *graphics, const FriendshipCheckerData *friendshipData, int slot)
{
    PrintDebugLog(" icon[%d] ReaHate\n", slot);

    if (friendshipData->screenHeld && PointWithinDistance(graphics->touchX, graphics->touchY, 64, &graphics->pokemon[slot].position)) {
        static const u8 speedFactor[] = {
            100, 150, 175, 200
        };
        VecFx32 velocity;

        VEC_Set(&velocity, graphics->touchX << FX32_SHIFT, graphics->touchY << FX32_SHIFT, 0);
        VEC_Subtract(&graphics->pokemon[slot].position, &velocity, &velocity);
        VEC_Normalize(&velocity, &velocity);

        velocity.x = (velocity.x * speedFactor[friendshipData->party[slot].intensity]) / 100;
        velocity.y = (velocity.y * speedFactor[friendshipData->party[slot].intensity]) / 100;
        velocity.x /= TIME_STEPS_PER_FRAME;
        velocity.y /= TIME_STEPS_PER_FRAME;
        graphics->pokemon[slot].velocity = velocity;
    } else {
        UpdateIconAction(graphics, slot, ACTION_WANDER);
    }
}

void HandleShowLikeAction(FriendshipCheckerGraphics *graphics, const FriendshipCheckerData *friendshipData, int slot)
{
    PrintDebugLog(" icon[%d] TcgLike\n", slot);

    if (friendshipData->screenHeld) {
        VecFx32 velocity;

        VEC_Set(&velocity, graphics->touchX << FX32_SHIFT, graphics->touchY << FX32_SHIFT, 0);

        if (PointWithinDistance(graphics->touchX, graphics->touchY, 8, &graphics->pokemon[slot].position)) {
            VEC_Subtract(&velocity, &graphics->pokemon[slot].position, &velocity);

            if (VEC_Mag(&velocity) > FX32_CONST(0.375f)) {
                VEC_Normalize(&velocity, &velocity);
                velocity.x *= 0;
                velocity.y *= 0;
            }

            velocity.x /= TIME_STEPS_PER_FRAME;
            velocity.y /= TIME_STEPS_PER_FRAME;
            graphics->pokemon[slot].velocity = velocity;
            return;
        } else if (PointWithinDistance(graphics->touchX, graphics->touchY, 64, &graphics->pokemon[slot].position)) {
            UpdateIconAction(graphics, slot, ACTION_GATHER);
            return;
        }
    }

    UpdateIconAction(graphics, slot, ACTION_WANDER);
}

void HandleShowDislikeAction(FriendshipCheckerGraphics *graphics, const FriendshipCheckerData *friendshipData, int slot)
{
    PrintDebugLog(" icon[%d] TchHate\n", slot);

    if (friendshipData->screenHeld) {
        VecFx32 unused;
        VEC_Set(&unused, graphics->touchX << FX32_SHIFT, graphics->touchY << FX32_SHIFT, 0);

        if (PointWithinDistance(graphics->touchX, graphics->touchY, 8, &graphics->pokemon[slot].position)) {
            VEC_Set(&graphics->pokemon[slot].velocity, 0, 0, 0);
            return;
        } else if (PointWithinDistance(graphics->touchX, graphics->touchY, 64, &graphics->pokemon[slot].position)) {
            UpdateIconAction(graphics, slot, ACTION_RUN_AWAY);
            return;
        }
    } else {
        if (VectorIsZero(&graphics->pokemon[slot].velocity)) {
            SetRandomVelocity(&graphics->pokemon[slot].velocity);
        }
    }

    UpdateIconAction(graphics, slot, ACTION_WANDER);
}

void HandleJumpAction(FriendshipCheckerGraphics *graphics, const FriendshipCheckerData *friendshipData, int slot)
{
    PokemonGraphic *monSprite = &graphics->pokemon[slot];

    PrintDebugLog(" icon[%d] Reset!!\n", slot);

    switch (monSprite->jumpStarted) {
    case 0:
        VEC_Set(&monSprite->velocity, 0, 0, 0);
        ShowShadowSprite(graphics, slot);
        PoketchSystem_PlaySoundEffect(SEQ_SE_DP_POKETCH_010_sseq);
        monSprite->jumpStarted++;
    case 1:
        monSprite->jumpProgress += 8;

        if (monSprite->jumpPhase == 0) {
            if (monSprite->jumpProgress > 140) {
                HideActionSprite(graphics, slot);
                monSprite->jumpPhase = 1;
            }
        }

        if (monSprite->jumpProgress > 180) {
            monSprite->jumpProgress = 180;
            monSprite->jumpPhase = 2;
        }

        VEC_Set(&monSprite->iconOffset, 0, -20 * CalcSineDegrees(monSprite->jumpProgress), 0);
        VEC_Add(&monSprite->position, &monSprite->iconOffset, &graphics->offsetPosition);

        PoketchAnimation_SetSpritePosition(monSprite->iconSprite, graphics->offsetPosition.x, graphics->offsetPosition.y);
        PoketchAnimation_SetSpritePosition(monSprite->actionSprite, monSprite->position.x, monSprite->position.y + FX32_CONST(8));

        if (monSprite->jumpPhase == 2) {
            SetRandomVelocity(&monSprite->velocity);
            UpdateIconAction(graphics, slot, ACTION_WANDER);
            graphics->jumpingMons--;
        }
        break;
    }
}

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
