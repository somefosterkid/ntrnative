#include "applications/poketch/alarm_clock/graphics.h"

#include <nitro.h>

#include "applications/poketch/poketch_animation.h"
#include "applications/poketch/poketch_graphics.h"
#include "applications/poketch/poketch_system.h"
#include "applications/poketch/poketch_task.h"

#include "bg_window.h"
#include "graphics.h"
#include "heap.h"
#include "sound_playback.h"
#include "sys_task_manager.h"

#include "res/graphics/poketch/poketch.naix"
#include "dpcall/GfGfxLoader_LoadScrnData.h"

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

BOOL PoketchAlarmClockGraphics_New(AlarmClockGraphics **dest, const AlarmClockData *clockData, BgConfig *bgConfig)
{
    AlarmClockGraphics *graphics = Heap_Alloc(HEAP_ID_POKETCH_APP, sizeof(AlarmClockGraphics));

    if (graphics != NULL) {
        PoketchTask_InitActiveTaskList(graphics->activeTasks, ALARM_CLOCK_TASK_SLOTS);
        graphics->clockData = clockData;
        graphics->bgConfig = PoketchGraphics_GetBgConfig();
        graphics->animMan = PoketchGraphics_GetAnimationManager();
        SetupSprites(graphics, clockData);
        *dest = graphics;
        return TRUE;
    }

    return FALSE;
}

void PoketchAlarmClockGraphics_Free(AlarmClockGraphics *graphics)
{
    if (graphics != NULL) {
        UnloadSprites(graphics);
        Heap_Free(graphics);
    }
}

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

void Task_SoundAlarm(SysTask *task, void *taskMan);

void StopSoundingAlarm(AlarmClockGraphics *graphics);
