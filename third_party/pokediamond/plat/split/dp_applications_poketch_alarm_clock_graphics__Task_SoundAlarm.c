#include "applications/poketch/alarm_clock/graphics.h"

#include <nitro.h>

#include "applications/poketch/poketch_animation.h"
#include "applications/poketch/poketch_graphics.h"
#include "applications/poketch/poketch_system.h"

/* D/P PoketchSystem_PlayCry takes no form */
void ov20_02252B48(u32 species);
#include "applications/poketch/poketch_task.h"

#include "bg_window.h"
#include "graphics.h"
#include "heap.h"
#include "sound_playback.h"
#include "sys_task_manager.h"

#include "res/graphics/poketch/poketch.naix"

#define SPRITE_ALARM_SET_BUTTON   0
#define SPRITE_EAR_LEFT           1
#define SPRITE_EAR_RIGHT          2
#define SPRITE_EYE_LEFT           3
#define SPRITE_EYE_RIGHT          4
#define SPRITE_HOUR_UP_BUTTON     5
#define SPRITE_HOUR_DOWN_BUTTON   6
#define SPRITE_MINUTE_UP_BUTTON   7
#define SPRITE_MINUTE_DOWN_BUTTON 8
#define SPRITE_HOUR_TENS_DIGIT    9
#define SPRITE_HOUR_ONES_DIGIT    10
#define SPRITE_MINUTE_TENS_DIGIT  11
#define SPRITE_MINUTE_ONES_DIGIT  12

void SetupSprites(AlarmClockGraphics *graphics, const AlarmClockData *clockData);
void UnloadSprites(AlarmClockGraphics *graphics);
void UpdateDigits(AlarmClockGraphics *graphics, u32 hour, u32 minute);

void EndTask(PoketchTaskManager *taskMan);
void Task_DrawBackground(SysTask *task, void *taskMan);
void Task_FreeBackground(SysTask *task, void *taskMan);
void Task_ShowCurrentTime(SysTask *task, void *taskMan);
void Task_EnterEditMode(SysTask *task, void *taskMan);
void Task_UpdateDigits(SysTask *task, void *taskMan);
void Task_SoundAlarm(SysTask *task, void *taskMan);

BOOL PoketchAlarmClockGraphics_New(AlarmClockGraphics **dest, const AlarmClockData *clockData, BgConfig *bgConfig);

void PoketchAlarmClockGraphics_Free(AlarmClockGraphics *graphics);

void SetupSprites(AlarmClockGraphics *graphics, const AlarmClockData *clockData);

void UnloadSprites(AlarmClockGraphics *graphics);

void UpdateDigits(AlarmClockGraphics *graphics, u32 hour, u32 minute);

extern const PoketchTask sAlarmClockTasks[7];

void PoketchAlarmClockGraphics_StartTask(AlarmClockGraphics *graphics, enum AlarmClockGraphicsTask taskID);

BOOL PoketchAlarmClockGraphics_TaskIsNotActive(AlarmClockGraphics *graphics, enum AlarmClockGraphicsTask taskID);

BOOL PoketchAlarmClockGraphics_NoActiveTasks(AlarmClockGraphics *graphics);

void EndTask(PoketchTaskManager *taskMan);

void Task_DrawBackground(SysTask *task, void *taskMan);

void Task_FreeBackground(SysTask *task, void *taskMan);

void Task_ShowCurrentTime(SysTask *task, void *taskMan);

void Task_EnterEditMode(SysTask *task, void *taskMan);

void Task_UpdateDigits(SysTask *task, void *taskMan);

void Task_SoundAlarm(SysTask *task, void *taskMan)
{
    AlarmClockGraphics *graphics = PoketchTask_GetTaskData(taskMan);
    const AlarmClockData *clockData = PoketchTask_GetConstTaskData(taskMan);

    switch (PoketchTask_GetState(taskMan)) {
    case 0:
        graphics->stopAlarm = FALSE;
        PoketchAnimation_UpdateAnimationIdx(graphics->sprites[SPRITE_EYE_LEFT], 4);
        PoketchAnimation_UpdateAnimationIdx(graphics->sprites[SPRITE_EYE_RIGHT], 4);
        PoketchAnimation_UpdateAnimationIdx(graphics->sprites[SPRITE_EAR_LEFT], 1);
        PoketchAnimation_UpdateAnimationIdx(graphics->sprites[SPRITE_EAR_RIGHT], 1);
        PoketchSystem_PlaySoundEffect(SEQ_SE_DP_POKETCH_003_sseq);
        ov20_02252B48(SPECIES_LOUDRED);
        graphics->digitBlinkTimer = 0;
        graphics->showDigits = FALSE;
        PoketchTask_IncrementState(taskMan);
        break;
    case 1:
        if (graphics->stopAlarm) {
            PoketchAnimation_HideSprite(graphics->sprites[SPRITE_HOUR_TENS_DIGIT], FALSE);
            PoketchAnimation_HideSprite(graphics->sprites[SPRITE_HOUR_ONES_DIGIT], FALSE);
            PoketchAnimation_HideSprite(graphics->sprites[SPRITE_MINUTE_TENS_DIGIT], FALSE);
            PoketchAnimation_HideSprite(graphics->sprites[SPRITE_MINUTE_ONES_DIGIT], FALSE);
            EndTask(taskMan);
            return;
        }

        if (!Sound_IsPokemonCryPlaying()) {
            ov20_02252B48(SPECIES_LOUDRED);
        }

        if (++graphics->digitBlinkTimer >= 15) {
            graphics->digitBlinkTimer = 0;
            graphics->showDigits ^= 1;

            PoketchAnimation_HideSprite(graphics->sprites[SPRITE_HOUR_TENS_DIGIT], graphics->showDigits);
            PoketchAnimation_HideSprite(graphics->sprites[SPRITE_HOUR_ONES_DIGIT], graphics->showDigits);
            PoketchAnimation_HideSprite(graphics->sprites[SPRITE_MINUTE_TENS_DIGIT], graphics->showDigits);
            PoketchAnimation_HideSprite(graphics->sprites[SPRITE_MINUTE_ONES_DIGIT], graphics->showDigits);
        }
        break;
    }
}

void StopSoundingAlarm(AlarmClockGraphics *graphics);
