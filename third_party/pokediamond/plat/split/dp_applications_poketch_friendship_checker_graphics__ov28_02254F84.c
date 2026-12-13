#include "applications/poketch/friendship_checker/graphics.h"

#include <nitro.h>

/* D/P PoketchSystem_PlayCry takes no form */
void ov20_02252B48(u32 species);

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

void ov28_02254CB4(FriendshipCheckerGraphics *graphics, const FriendshipCheckerData *friendshipData);
void SetupIconMovement(FriendshipCheckerGraphics *graphics, const FriendshipCheckerData *friendshipData);
void SetupTapState(FriendshipCheckerGraphics *graphics);
void SetRandomVelocity(VecFx32 *velocity);

void EndTask(PoketchTaskManager *taskMan);
void Task_InitGraphics(SysTask *task, void *taskMan);
void ov28_02254F84(SysTask *task, void *taskMan);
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
inline void UpdateIconDirection(PokemonGraphic *pokemon);

void LimitIconSpeed(fx32 maxSpeed, u32 slowdownRate, VecFx32 *velocity);
BOOL PointWithinDistance(u32 x, u32 y, u32 distance, const VecFx32 *point);
BOOL VectorIsZero(const VecFx32 *vec);
inline BOOL VectorIsZeroInline(const VecFx32 *vec);
inline void InvertVector(VecFx32 *vec);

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

void ov28_02254CB4(FriendshipCheckerGraphics *graphics, const FriendshipCheckerData *friendshipData);

void SetRandomVelocity(VecFx32 *velocity);

inline void UpdateIconDirection(PokemonGraphic *pokemon);

void SetupIconMovement(FriendshipCheckerGraphics *graphics, const FriendshipCheckerData *friendshipData);

void Task_FreeBackground(SysTask *task, void *taskMan);

void SetupTapState(FriendshipCheckerGraphics *graphics);

void UpdateTapState(FriendshipCheckerGraphics *graphics, enum TapState newTapState);

void ov28_02254F84(SysTask *task, void *taskData)
{
    static void (*const tapStateHandlers[])(FriendshipCheckerGraphics *, const FriendshipCheckerData *) = {
        TapStateIdle,
        TapStateFirstTap,
        TapStateHeldTooLong,
        TapStateReleasedFirst,
        TapStateDoubleTap
    };

    FriendshipCheckerGraphics *graphics = taskData;
    const FriendshipCheckerData *friendshipData = graphics->friendshipData;

    if (friendshipData->screenHeld) {
        graphics->touchX = friendshipData->touchX;
        graphics->touchY = friendshipData->touchY - 8;
        graphics->touchedMonIdx = CheckIfTouchingMon(graphics);
        graphics->touchingMonIcon = (graphics->touchedMonIdx < friendshipData->monCount);

        if (graphics->touchingMonIcon && (graphics->touchedMonIdx != graphics->prevTouchedMonIdx)) {
            ov20_02252B48(friendshipData->party[graphics->touchedMonIdx].species);
        }

        graphics->prevTouchedMonIdx = graphics->touchedMonIdx;
    } else {
        graphics->touchingMonIcon = FALSE;
        graphics->prevTouchedMonIdx = friendshipData->monCount;
    }

    tapStateHandlers[graphics->tapState](graphics, friendshipData);

    RunIconActions(graphics, friendshipData);

    if (graphics->tapState != TAP_STATE_DOUBLE_TAP) {
        UpdateIconPositions(graphics, friendshipData);
    }
}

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

void UpdateIconPositions(FriendshipCheckerGraphics *graphics, const FriendshipCheckerData *friendshipData);

inline BOOL VectorIsZeroInline(const VecFx32 *vec);

inline void InvertVector(VecFx32 *vec);
