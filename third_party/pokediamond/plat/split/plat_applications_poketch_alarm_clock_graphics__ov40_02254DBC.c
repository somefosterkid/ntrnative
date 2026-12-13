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
static void UnloadSprites(AlarmClockGraphics *graphics);
void UpdateDigits(AlarmClockGraphics *graphics, u32 hour, u32 minute);

static void EndTask(PoketchTaskManager *taskMan);
static void Task_DrawBackground(SysTask *task, void *taskMan);
static void Task_FreeBackground(SysTask *task, void *taskMan);
static void Task_ShowCurrentTime(SysTask *task, void *taskMan);
static void Task_EnterEditMode(SysTask *task, void *taskMan);
static void Task_UpdateDigits(SysTask *task, void *taskMan);
static void Task_SoundAlarm(SysTask *task, void *taskMan);

BOOL PoketchAlarmClockGraphics_New(AlarmClockGraphics **dest, const AlarmClockData *clockData, BgConfig *bgConfig);

void PoketchAlarmClockGraphics_Free(AlarmClockGraphics *graphics);

void SetupSprites(AlarmClockGraphics *graphics, const AlarmClockData *clockData)
{
    static const PoketchAnimation_AnimationData animationData[] = {
        {
            .translation = { FX32_CONST(192), FX32_CONST(104) },
            .animIdx = 3,
            .flip = NNS_G2D_RENDERERFLIP_NONE,
            .oamPriority = 2,
            .priority = 0,
            .hasAffineTransform = FALSE,
        },
        {
            .translation = { FX32_CONST(48), FX32_CONST(48) },
            .animIdx = 0,
            .flip = NNS_G2D_RENDERERFLIP_NONE,
            .oamPriority = 2,
            .priority = 0,
            .hasAffineTransform = FALSE,
        },
        {
            .translation = { FX32_CONST(144), FX32_CONST(48) },
            .animIdx = 0,
            .flip = NNS_G2D_RENDERERFLIP_H,
            .oamPriority = 2,
            .priority = 0,
            .hasAffineTransform = FALSE,
        },
        {
            .translation = { FX32_CONST(56), FX32_CONST(80) },
            .animIdx = 4,
            .flip = NNS_G2D_RENDERERFLIP_NONE,
            .oamPriority = 2,
            .priority = 0,
            .hasAffineTransform = FALSE,
        },
        {
            .translation = { FX32_CONST(136), FX32_CONST(80) },
            .animIdx = 4,
            .flip = NNS_G2D_RENDERERFLIP_H,
            .oamPriority = 2,
            .priority = 0,
            .hasAffineTransform = FALSE,
        },
        {
            .translation = { FX32_CONST(72), FX32_CONST(120) },
            .animIdx = 6,
            .flip = NNS_G2D_RENDERERFLIP_NONE,
            .oamPriority = 2,
            .priority = 0,
            .hasAffineTransform = FALSE,
        },
        {
            .translation = { FX32_CONST(72), FX32_CONST(164) },
            .animIdx = 6,
            .flip = NNS_G2D_RENDERERFLIP_V,
            .oamPriority = 2,
            .priority = 0,
            .hasAffineTransform = FALSE,
        },
        {
            .translation = { FX32_CONST(120), FX32_CONST(120) },
            .animIdx = 6,
            .flip = NNS_G2D_RENDERERFLIP_NONE,
            .oamPriority = 2,
            .priority = 0,
            .hasAffineTransform = FALSE,
        },
        {
            .translation = { FX32_CONST(120), FX32_CONST(164) },
            .animIdx = 6,
            .flip = NNS_G2D_RENDERERFLIP_V,
            .oamPriority = 2,
            .priority = 0,
            .hasAffineTransform = FALSE,
        },
        {
            .translation = { FX32_CONST(64), FX32_CONST(144) },
            .animIdx = 0,
            .flip = NNS_G2D_RENDERERFLIP_NONE,
            .oamPriority = 2,
            .priority = 0,
            .hasAffineTransform = FALSE,
        },
        {
            .translation = { FX32_CONST(80), FX32_CONST(144) },
            .animIdx = 0,
            .flip = NNS_G2D_RENDERERFLIP_NONE,
            .oamPriority = 2,
            .priority = 0,
            .hasAffineTransform = FALSE,
        },
        {
            .translation = { FX32_CONST(112), FX32_CONST(144) },
            .animIdx = 0,
            .flip = NNS_G2D_RENDERERFLIP_NONE,
            .oamPriority = 2,
            .priority = 0,
            .hasAffineTransform = FALSE,
        },
        {
            .translation = { FX32_CONST(128), FX32_CONST(144) },
            .animIdx = 0,
            .flip = NNS_G2D_RENDERERFLIP_NONE,
            .oamPriority = 2,
            .priority = 0,
            .hasAffineTransform = FALSE,
        },
    };

    Graphics_LoadObjectTiles(NARC_INDEX_GRAPHIC__POKETCH, digits_NCGR_lz, DS_SCREEN_SUB, 0, 0, TRUE, HEAP_ID_POKETCH_APP);
    Graphics_LoadObjectTiles(NARC_INDEX_GRAPHIC__POKETCH, alarm_clock_NCGR_lz, DS_SCREEN_SUB, POKETCH_DIGITS_NCGR_NUM_TILES * TILE_SIZE_4BPP, 0, TRUE, HEAP_ID_POKETCH_APP);

    PoketchAnimation_LoadSpriteFromNARC(&graphics->alarmSprites, NARC_INDEX_GRAPHIC__POKETCH, alarm_clock_cell_NCER_lz, alarm_clock_anim_NANR_lz, HEAP_ID_POKETCH_APP);
    PoketchAnimation_LoadSpriteFromNARC(&graphics->digitSprites, NARC_INDEX_GRAPHIC__POKETCH, digits_cell_NCER_lz, digits_anim_NANR_lz, HEAP_ID_POKETCH_APP);

    for (int i = 0; i < NUM_SPRITES; i++) {
        if (i >= SPRITE_HOUR_TENS_DIGIT && i <= SPRITE_MINUTE_ONES_DIGIT) {
            graphics->sprites[i] = PoketchAnimation_SetupNewAnimatedSprite(graphics->animMan, &animationData[i], &graphics->digitSprites);
        } else {
            graphics->sprites[i] = PoketchAnimation_SetupNewAnimatedSprite(graphics->animMan, &animationData[i], &graphics->alarmSprites);
            PoketchAnimation_SetSpriteCharNo(graphics->sprites[i], POKETCH_DIGITS_NCGR_NUM_TILES);
        }
    }

    if (clockData->alarmSet) {
        PoketchAnimation_UpdateAnimationIdx(graphics->sprites[SPRITE_ALARM_SET_BUTTON], 3);
        PoketchAnimation_UpdateAnimationIdx(graphics->sprites[SPRITE_EYE_LEFT], 5);
        PoketchAnimation_UpdateAnimationIdx(graphics->sprites[SPRITE_EYE_RIGHT], 5);
        PoketchAnimation_HideSprite(graphics->sprites[SPRITE_HOUR_UP_BUTTON], TRUE);
        PoketchAnimation_HideSprite(graphics->sprites[SPRITE_HOUR_DOWN_BUTTON], TRUE);
        PoketchAnimation_HideSprite(graphics->sprites[SPRITE_MINUTE_UP_BUTTON], TRUE);
        PoketchAnimation_HideSprite(graphics->sprites[SPRITE_MINUTE_DOWN_BUTTON], TRUE);
        UpdateDigits(graphics, clockData->currentHour, clockData->currentMinute);
    } else {
        PoketchAnimation_UpdateAnimationIdx(graphics->sprites[SPRITE_ALARM_SET_BUTTON], 2);
        PoketchAnimation_UpdateAnimationIdx(graphics->sprites[SPRITE_EYE_LEFT], 5);
        PoketchAnimation_UpdateAnimationIdx(graphics->sprites[SPRITE_EYE_RIGHT], 4);
        UpdateDigits(graphics, clockData->alarmHour, clockData->alarmMinute);
    }
}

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
