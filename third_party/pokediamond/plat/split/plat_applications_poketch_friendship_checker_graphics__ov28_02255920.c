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

static void PrintDebugLog(const char *text, ...);

static void SetupSprites(FriendshipCheckerGraphics *graphics, const FriendshipCheckerData *friendshipData);
static void SetupIconMovement(FriendshipCheckerGraphics *graphics, const FriendshipCheckerData *friendshipData);
static void SetupTapState(FriendshipCheckerGraphics *graphics);
static void SetRandomVelocity(VecFx32 *velocity);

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
static void ShowShadowSprite(FriendshipCheckerGraphics *graphics, int slot);
static void HideActionSprite(FriendshipCheckerGraphics *graphics, int slot);

static BOOL NoJumpingMons(FriendshipCheckerGraphics *graphics);
static u32 CheckIfTouchingMon(FriendshipCheckerGraphics *graphics);
static void RunIconActions(FriendshipCheckerGraphics *graphics, const FriendshipCheckerData *friendshipData);
static void UpdateIconAction(FriendshipCheckerGraphics *graphics, int slot, enum IconActions newAction);
static inline void UpdateIconDirection(PokemonGraphic *pokemon);

static void LimitIconSpeed(fx32 maxSpeed, u32 slowdownRate, VecFx32 *velocity);
static BOOL PointWithinDistance(u32 x, u32 y, u32 distance, const VecFx32 *point);
static BOOL VectorIsZero(const VecFx32 *vec);
static inline BOOL VectorIsZeroInline(const VecFx32 *vec);
static inline void InvertVector(VecFx32 *vec);

static void HandleWanderAction(FriendshipCheckerGraphics *graphics, const FriendshipCheckerData *friendshipData, int slot);
static void HandleGatherAction(FriendshipCheckerGraphics *graphics, const FriendshipCheckerData *friendshipData, int slot);
static void HandleRunAwayAction(FriendshipCheckerGraphics *graphics, const FriendshipCheckerData *friendshipData, int slot);
static void HandleShowLikeAction(FriendshipCheckerGraphics *graphics, const FriendshipCheckerData *friendshipData, int slot);
static void HandleShowDislikeAction(FriendshipCheckerGraphics *graphics, const FriendshipCheckerData *friendshipData, int slot);
static void HandleJumpAction(FriendshipCheckerGraphics *graphics, const FriendshipCheckerData *friendshipData, int slot);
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

void HandleWanderAction(FriendshipCheckerGraphics *graphics, const FriendshipCheckerData *friendshipData, int slot);

void HandleGatherAction(FriendshipCheckerGraphics *graphics, const FriendshipCheckerData *friendshipData, int slot);

void HandleRunAwayAction(FriendshipCheckerGraphics *graphics, const FriendshipCheckerData *friendshipData, int slot);

void HandleShowLikeAction(FriendshipCheckerGraphics *graphics, const FriendshipCheckerData *friendshipData, int slot);

void HandleShowDislikeAction(FriendshipCheckerGraphics *graphics, const FriendshipCheckerData *friendshipData, int slot);

void HandleJumpAction(FriendshipCheckerGraphics *graphics, const FriendshipCheckerData *friendshipData, int slot);

void UpdateIconPositions(FriendshipCheckerGraphics *graphics, const FriendshipCheckerData *friendshipData)
{
    VecFx32 iconDisplacement;
    fx32 usedTimeSteps, remainingTimeSteps;
    fx32 distance;
    int collidedIcon1, collidedIcon2, collisionCheckResult, slot, slot2;
    VecFx32 collisionAngle, relativeVelocity;
    fx32 closingSpeed, collisionTimeToHit;

    remainingTimeSteps = FX32_CONST(TIME_STEPS_PER_FRAME);

    do {
        usedTimeSteps = remainingTimeSteps;
        collisionCheckResult = NO_COLLISION;

        for (slot = 0; slot < friendshipData->monCount; slot++) {
            VEC_MultAdd(usedTimeSteps, &graphics->pokemon[slot].velocity, &graphics->pokemon[slot].position, &graphics->plannedPosition[slot]);
        }

        for (slot = 0; slot < friendshipData->monCount; slot++) {
            if ((graphics->plannedPosition[slot].x < LEFT_EDGE) && (graphics->pokemon[slot].velocity.x != 0)) {
                fx32 timeToContact = usedTimeSteps - ((graphics->plannedPosition[slot].x - LEFT_EDGE) / graphics->pokemon[slot].velocity.x);

                if (timeToContact < usedTimeSteps) {
                    collisionCheckResult = LEFT_EDGE_COLLISION;
                    collidedIcon1 = slot;
                    usedTimeSteps = timeToContact;
                }
            }

            if ((graphics->plannedPosition[slot].x > RIGHT_EDGE) && (graphics->pokemon[slot].velocity.x != 0)) {
                fx32 timeToContact = usedTimeSteps - ((graphics->plannedPosition[slot].x - RIGHT_EDGE) / graphics->pokemon[slot].velocity.x);

                if (timeToContact < usedTimeSteps) {
                    collisionCheckResult = RIGHT_EDGE_COLLISION;
                    collidedIcon1 = slot;
                    usedTimeSteps = timeToContact;
                }
            }

            if ((graphics->plannedPosition[slot].y < TOP_EDGE) && (graphics->pokemon[slot].velocity.y != 0)) {
                fx32 timeToContact = usedTimeSteps - ((graphics->plannedPosition[slot].y - TOP_EDGE) / graphics->pokemon[slot].velocity.y);

                if (timeToContact < usedTimeSteps) {
                    collisionCheckResult = TOP_EDGE_COLLISION;
                    collidedIcon1 = slot;
                    usedTimeSteps = timeToContact;
                }
            }

            if ((graphics->plannedPosition[slot].y > BOTTOM_EDGE) && (graphics->pokemon[slot].velocity.y != 0)) {
                fx32 timeToContact = usedTimeSteps - ((graphics->plannedPosition[slot].y - BOTTOM_EDGE) / graphics->pokemon[slot].velocity.y);

                if (timeToContact < usedTimeSteps) {
                    collisionCheckResult = BOTTOM_EDGE_COLLISION;
                    collidedIcon1 = slot;
                    usedTimeSteps = timeToContact;
                }
            }
        }

        for (slot2 = 0; slot2 < friendshipData->monCount; slot2++) {
            for (slot = 0; slot < slot2; slot++) {
                VEC_Subtract(&graphics->plannedPosition[slot], &graphics->plannedPosition[slot2], &iconDisplacement);

                distance = VEC_Mag(&iconDisplacement);
                if (distance < FX32_CONST(32)) {
                    VEC_Normalize(&iconDisplacement, &collisionAngle);
                    VEC_Subtract(&graphics->pokemon[slot].velocity, &graphics->pokemon[slot2].velocity, &relativeVelocity);

                    closingSpeed = VEC_DotProduct(&relativeVelocity, &collisionAngle);
                    collisionTimeToHit = usedTimeSteps - ((FX32_CONST(32) - distance) / -closingSpeed);

                    if (collisionTimeToHit < usedTimeSteps) {
                        collisionCheckResult = TWO_ICON_COLLISION;
                        collidedIcon1 = slot;
                        collidedIcon2 = slot2;
                        usedTimeSteps = collisionTimeToHit;
                    }
                }
            }
        }

        if (usedTimeSteps <= 0) {
            break;
        }

        for (slot = 0; slot < friendshipData->monCount; slot++) {
            VEC_MultAdd(usedTimeSteps, &graphics->pokemon[slot].velocity, &graphics->pokemon[slot].position, &graphics->pokemon[slot].position);
        }

        switch (collisionCheckResult) {
        case TWO_ICON_COLLISION: {
            if (graphics->pokemon[collidedIcon1].action == ACTION_SHOW_LIKE) {
                VecFx32 *velocity = &graphics->pokemon[collidedIcon2].velocity;

                if (VectorIsZeroInline(velocity) || graphics->pokemon[collidedIcon2].bumpedFromRest) {
                    VEC_Subtract(&graphics->pokemon[collidedIcon2].position, &graphics->pokemon[collidedIcon1].position, &iconDisplacement);
                    VEC_Normalize(&iconDisplacement, &collisionAngle);

                    velocity->x = FX_Mul(collisionAngle.x, FX32_CONST(0.1f));
                    velocity->y = FX_Mul(collisionAngle.y, FX32_CONST(0.1f));

                    graphics->pokemon[collidedIcon2].bumpedFromRest = TRUE;

                    if (((collidedIcon1 == 1) && (collidedIcon2 == 2)) || ((collidedIcon2 == 1) && (collidedIcon1 == 2))) {
                        (void)0;
                    }
                } else {
                    InvertVector(velocity);

                    if (((collidedIcon1 == 1) && (collidedIcon2 == 2)) || ((collidedIcon2 == 1) && (collidedIcon1 == 2))) {
                        (void)0;
                    }
                }

                graphics->pokemon[collidedIcon2].collisionCooldown = 20;
            } else if (graphics->pokemon[collidedIcon2].action == ACTION_SHOW_LIKE) {
                VecFx32 *velocity = &graphics->pokemon[collidedIcon1].velocity;

                if (VectorIsZeroInline(velocity) || graphics->pokemon[collidedIcon1].bumpedFromRest) {
                    VEC_Subtract(&graphics->pokemon[collidedIcon1].position, &graphics->pokemon[collidedIcon2].position, &iconDisplacement);
                    VEC_Normalize(&iconDisplacement, &collisionAngle);
                    velocity->x = FX_Mul(collisionAngle.x, FX32_CONST(0.1f));
                    velocity->y = FX_Mul(collisionAngle.y, FX32_CONST(0.1f));

                    graphics->pokemon[collidedIcon1].bumpedFromRest = TRUE;

                    if (((collidedIcon1 == 1) && (collidedIcon2 == 2)) || ((collidedIcon2 == 1) && (collidedIcon1 == 2))) {
                        (void)0;
                    }
                } else {
                    InvertVector(velocity);

                    if (((collidedIcon1 == 1) && (collidedIcon2 == 2)) || ((collidedIcon2 == 1) && (collidedIcon1 == 2))) {
                        (void)0;
                    }
                }

                graphics->pokemon[collidedIcon1].collisionCooldown = 20;
            } else {
                VEC_Subtract(&graphics->pokemon[collidedIcon1].position, &graphics->pokemon[collidedIcon2].position, &iconDisplacement);

                distance = VEC_Mag(&iconDisplacement);

                VEC_Normalize(&iconDisplacement, &collisionAngle);
                VEC_Subtract(&graphics->pokemon[collidedIcon1].velocity, &graphics->pokemon[collidedIcon2].velocity, &relativeVelocity);

                closingSpeed = VEC_DotProduct(&relativeVelocity, &collisionAngle);

                VEC_MultAdd(-closingSpeed, &collisionAngle, &graphics->pokemon[collidedIcon1].velocity, &graphics->pokemon[collidedIcon1].velocity);
                VEC_MultAdd(closingSpeed, &collisionAngle, &graphics->pokemon[collidedIcon2].velocity, &graphics->pokemon[collidedIcon2].velocity);

                graphics->pokemon[collidedIcon1].collisionCooldown = 20;
                graphics->pokemon[collidedIcon2].collisionCooldown = 20;
                graphics->pokemon[collidedIcon1].bumpedFromRest = FALSE;
                graphics->pokemon[collidedIcon2].bumpedFromRest = FALSE;

                if (((collidedIcon1 == 1) && (collidedIcon2 == 2)) || ((collidedIcon2 == 1) && (collidedIcon1 == 2))) {
                    (void)0;
                }
            }
        } break;
        case LEFT_EDGE_COLLISION:
        case RIGHT_EDGE_COLLISION:
            graphics->pokemon[collidedIcon1].velocity.x *= -1;
            graphics->pokemon[collidedIcon1].bumpedFromRest = FALSE;
            break;
        case TOP_EDGE_COLLISION:
        case BOTTOM_EDGE_COLLISION:
            graphics->pokemon[collidedIcon1].velocity.y *= -1;
            graphics->pokemon[collidedIcon1].bumpedFromRest = FALSE;
            break;
        }

        remainingTimeSteps -= usedTimeSteps;
    } while (collisionCheckResult != NO_COLLISION);

    for (slot = 0; slot < friendshipData->monCount; slot++) {
        if (graphics->pokemon[slot].action < ACTION_SHOW_LIKE) {
            UpdateIconDirection(&graphics->pokemon[slot]);
        }

        VEC_Add(&graphics->pokemon[slot].position, &graphics->pokemon[slot].iconOffset, &graphics->offsetPosition);

        PoketchAnimation_SetSpritePosition(graphics->pokemon[slot].iconSprite, graphics->offsetPosition.x, graphics->offsetPosition.y);
        PoketchAnimation_SetSpritePosition(graphics->pokemon[slot].actionSprite, graphics->pokemon[slot].position.x, graphics->pokemon[slot].position.y + FX32_CONST(8));
    }
}

static inline BOOL VectorIsZeroInline(const VecFx32 *vec)
{
    return (vec->x == 0) && (vec->y == 0);
}

static inline void InvertVector(VecFx32 *vec)
{
    vec->x *= -1;
    vec->y *= -1;
}
