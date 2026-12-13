#include "applications/poketch/move_tester/graphics.h"

#include "nitro/fx/fx.h"
#include <nitro.h>

#include "constants/graphics.h"
#include "constants/heap.h"
#include "constants/narc.h"
#include "generated/pokemon_types.h"

#include "applications/poketch/poketch_animation.h"
#include "applications/poketch/poketch_graphics.h"
#include "applications/poketch/poketch_system.h"
#include "applications/poketch/poketch_task.h"

#include "bg_window.h"
#include "font.h"
#include "graphics.h"
#include "heap.h"
#include "message.h"
#include "palette.h"
#include "string_gf.h"
#include "sys_task_manager.h"
#include "text.h"

#include "res/graphics/poketch/poketch.naix"
#include "res/sound/pl_sound_data.naix"
#include "res/text/bank/poketch_move_tester.h"

extern const PoketchAnimation_AnimationData sPoketchMoveTester_AnimDataButtons[6];

extern const PoketchAnimation_AnimationData sPoketchMoveTester_AnimDataExclamation;

extern const BgTemplate sMoveTesterBgTemplate;

void SetupSprites(PoketchMoveTesterGraphics *graphics);
void UnloadSprites(PoketchMoveTesterGraphics *graphics);
void AddWindows(PoketchMoveTesterGraphics *graphics, const MoveTesterData *moveTesterData, u32 baseTile);
void RemoveWindows(PoketchMoveTesterGraphics *graphics);

void EndTask(PoketchTaskManager *taskMan);
void Task_DrawAppScreen(SysTask *task, void *taskMan);
void Task_FreeWindowsAndBG(SysTask *task, void *taskMan);
void Task_ButtonPressed(SysTask *task, void *taskMan);
void Task_ButtonReleased(SysTask *task, void *taskMan);
void Task_UpdateGraphics(SysTask *task, void *taskMan);

void UpdateGraphics(PoketchMoveTesterGraphics *graphics, const MoveTesterData *moveTesterData);
void AddTypeText(PoketchMoveTesterGraphics *graphics, Window *window, enum PokemonType type);
void ov38_02255084(PoketchMoveTesterGraphics *graphics, Window *window, u32 exclamCount);
void DisplayExclamation(PoketchMoveTesterGraphics *graphics, u32 exclamCount);

BOOL PoketchMoveTesterGraphics_New(PoketchMoveTesterGraphics **dest, const MoveTesterData *moveTesterData, BgConfig *bgConfig);

void SetupSprites(PoketchMoveTesterGraphics *graphics);

void UnloadSprites(PoketchMoveTesterGraphics *graphics);

void PoketchMoveTesterGraphics_Free(PoketchMoveTesterGraphics *graphics);

extern const PoketchTask sMoveTesterTasks[6];

void PoketchMoveTesterGraphics_StartTask(PoketchMoveTesterGraphics *graphics, enum MoveTesterGraphicsTask taskID);

BOOL PoketchMoveTesterGraphics_TaskIsNotActive(PoketchMoveTesterGraphics *graphics, enum MoveTesterGraphicsTask taskID);

BOOL PoketchMoveTesterGraphics_NoActiveTasks(PoketchMoveTesterGraphics *graphics);

void EndTask(PoketchTaskManager *taskMan);

void Task_DrawAppScreen(SysTask *task, void *taskMan);

void AddWindows(PoketchMoveTesterGraphics *graphics, const MoveTesterData *moveTesterData, u32 baseTile);

void RemoveWindows(PoketchMoveTesterGraphics *graphics);

void Task_FreeWindowsAndBG(SysTask *task, void *taskMan);

void Task_ButtonPressed(SysTask *task, void *taskMan);

void Task_ButtonReleased(SysTask *task, void *taskMan);

void Task_UpdateGraphics(SysTask *task, void *taskMan);

void UpdateGraphics(PoketchMoveTesterGraphics *graphics, const MoveTesterData *moveTesterData);

void AddTypeText(PoketchMoveTesterGraphics *graphics, Window *window, enum PokemonType type)
{
    u32 stringWidth;

    Window_FillTilemap(window, 4);

    if (type == MOVE_TESTER_NONE_SELECTED) {
        MessageLoader_GetString(graphics->msgLoaderEffectiveness, MoveTester_Text_None, graphics->string);
    } else {
        MessageLoader_GetString(graphics->msgLoaderTypes, type, graphics->string);
    }

    stringWidth = Font_CalcStringWidth(FONT_SYSTEM, graphics->string, 0);

    Text_AddPrinterWithParamsAndColor(window, FONT_SYSTEM, graphics->string, ((6 * 8) - stringWidth) / 2, 0, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(1, 1, 4), NULL);
    Window_LoadTiles(window);
}

void ov38_02255084(PoketchMoveTesterGraphics *graphics, Window *window, u32 exclamCount)
{
    Window_FillTilemap(window, 4);
    MessageLoader_GetString(graphics->msgLoaderEffectiveness, exclamCount, graphics->string);
    Text_AddPrinterWithParamsAndColor(window, FONT_SYSTEM, graphics->string, 0, 0, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(1, 1, 4), NULL);
    Window_LoadTiles(window);
}

void DisplayExclamation(PoketchMoveTesterGraphics *graphics, u32 exclamCount);
