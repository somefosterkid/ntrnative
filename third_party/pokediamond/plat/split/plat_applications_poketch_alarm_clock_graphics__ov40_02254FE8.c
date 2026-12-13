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

static void SetupSprites(AlarmClockGraphics *graphics, const AlarmClockData *clockData);
static void UnloadSprites(AlarmClockGraphics *graphics);
static void UpdateDigits(AlarmClockGraphics *graphics, u32 hour, u32 minute);

void EndTask(PoketchTaskManager *taskMan);
void Task_DrawBackground(SysTask *task, void *taskMan);
static void Task_FreeBackground(SysTask *task, void *taskMan);
static void Task_ShowCurrentTime(SysTask *task, void *taskMan);
static void Task_EnterEditMode(SysTask *task, void *taskMan);
static void Task_UpdateDigits(SysTask *task, void *taskMan);
static void Task_SoundAlarm(SysTask *task, void *taskMan);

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

void Task_DrawBackground(SysTask *task, void *taskMan)
{
    static const BgTemplate bgTemplate = {
        .x = 0,
        .y = 0,
        .bufferSize = 0x800,
        .baseTile = 0,
        .screenSize = BG_SCREEN_SIZE_256x256,
        .colorMode = GX_BG_COLORMODE_16,
        .screenBase = GX_BG_SCRBASE_0x7000,
        .charBase = GX_BG_CHARBASE_0x00000,
        .bgExtPltt = GX_BG_EXTPLTT_01,
        .priority = 2,
        .areaOver = 0,
        .mosaic = FALSE,
    };
    AlarmClockGraphics *graphics = PoketchTask_GetTaskData(taskMan);

    Bg_InitFromTemplate(graphics->bgConfig, BG_LAYER_SUB_2, &bgTemplate, BG_TYPE_STATIC);
    Graphics_LoadTilesToBgLayer(NARC_INDEX_GRAPHIC__POKETCH, alarm_clock_bg_tiles_NCGR_lz, graphics->bgConfig, BG_LAYER_SUB_2, 0, 0, TRUE, HEAP_ID_POKETCH_APP);
    GfGfxLoader_LoadScrnData(NARC_INDEX_GRAPHIC__POKETCH, alarm_clock_NSCR_lz, graphics->bgConfig, BG_LAYER_SUB_2, 0, 0, TRUE, HEAP_ID_POKETCH_APP);

    PoketchGraphics_LoadActivePalette(0, 0);
    Bg_CopyTilemapBufferToVRAM(graphics->bgConfig, BG_LAYER_SUB_2);

    GXSDispCnt dispCnt = GXS_GetDispCnt();
    GXS_SetVisiblePlane(dispCnt.visiblePlane | GX_PLANEMASK_BG2);

    EndTask(taskMan);
}

void Task_FreeBackground(SysTask *task, void *taskMan);

void Task_ShowCurrentTime(SysTask *task, void *taskMan);

void Task_EnterEditMode(SysTask *task, void *taskMan);

void Task_UpdateDigits(SysTask *task, void *taskMan);

void Task_SoundAlarm(SysTask *task, void *taskMan);

void StopSoundingAlarm(AlarmClockGraphics *graphics);
