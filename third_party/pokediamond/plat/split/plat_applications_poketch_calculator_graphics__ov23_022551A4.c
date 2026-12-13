#include "applications/poketch/calculator/graphics.h"

#include <nitro.h>

#include "applications/poketch/calculator/value.h"
#include "applications/poketch/poketch_graphics.h"
#include "applications/poketch/poketch_system.h"
#include "applications/poketch/poketch_task.h"

#include "bg_window.h"
#include "graphics.h"
#include "heap.h"
#include "sys_task_manager.h"

#include "res/graphics/poketch/poketch.naix"
#include "res/sound/pl_sound_data.naix"

#define CALCULATOR_NCGR_WIDTH_TILES 40

// Indices of certain tiles within the calculator background tile NCGR
#define INDEX_BLANK_OPERATOR 41
#define INDEX_BLANK_DIGIT    43
#define INDEX_DIGITS         165
#define INDEX_OPERATORS      240

static void SaveReleasedButtonTiles(CalculatorGraphics *graphics);

void EndTask(PoketchTaskManager *taskMan);
static void Task_DrawBackground(SysTask *task, void *taskMan);
void Task_PressButton(SysTask *task, void *taskMan);
void Task_ReleaseButton(SysTask *task, void *taskMan);
static void Task_DisplayOperand1(SysTask *task, void *taskMan);
static void Task_ClearOutput(SysTask *task, void *taskMan);
static void Task_DisplayOperand2(SysTask *task, void *taskMan);
static void Task_DisplayResult(SysTask *task, void *taskMan);
static void Task_DisplayOperatorAndResult(SysTask *task, void *taskMan);
static void Task_DisplayInvalidValue(SysTask *task, void *taskMan);
static void Task_UpdateOperator(SysTask *task, void *taskMan);
static void Task_FreeBackground(SysTask *task, void *taskMan);

static void UpdateOperatorGraphic(BgConfig *bgConfig, const CalculatorData *calcState);
static void ClearOperatorGraphic(BgConfig *bgConfig);
static void UpdateValueGraphic(BgConfig *bgConfig, const u16 *displayValues);

// clang-format off
// These are all indices of tiles in the background tile NCGR that draw the
// button in a pressed state
extern const u16 sPressed0Tiles[BUTTON_SIZE_TILES_LARGE];

extern const u16 sPressed1Tiles[BUTTON_SIZE_TILES_SMALL];

extern const u16 sPressed2Tiles[BUTTON_SIZE_TILES_SMALL];

extern const u16 sPressed3Tiles[BUTTON_SIZE_TILES_SMALL];

extern const u16 sPressed4Tiles[BUTTON_SIZE_TILES_SMALL];

extern const u16 sPressed5Tiles[BUTTON_SIZE_TILES_SMALL];

extern const u16 sPressed6Tiles[BUTTON_SIZE_TILES_SMALL];

extern const u16 sPressed7Tiles[BUTTON_SIZE_TILES_SMALL];

extern const u16 sPressed8Tiles[BUTTON_SIZE_TILES_SMALL];

extern const u16 sPressed9Tiles[BUTTON_SIZE_TILES_SMALL];

extern const u16 sPressedDotTiles[BUTTON_SIZE_TILES_SMALL];

extern const u16 sPressedClearTiles[BUTTON_SIZE_TILES_LARGE];

extern const u16 sPressedPlusTiles[BUTTON_SIZE_TILES_SMALL];

extern const u16 sPressedMinusTiles[BUTTON_SIZE_TILES_SMALL];

extern const u16 sPressedTimesTiles[BUTTON_SIZE_TILES_SMALL];

extern const u16 sPressedDivideTiles[BUTTON_SIZE_TILES_SMALL];

extern const u16 sPressedEqualsTiles[BUTTON_SIZE_TILES_LARGE];

extern const u16 *const sPressedButtonTiles[17];

static const struct {
    u8 x;
    u8 y;
    u8 width;
    u8 height;
} sButtonPositions[] = {
    {  4, 18, 8, 4 }, // 0
    {  4, 14, 4, 4 }, // 1
    {  8, 14, 4, 4 }, // 2
    { 12, 14, 4, 4 }, // 3
    {  4, 10, 4, 4 }, // 4
    {  8, 10, 4, 4 }, // 5
    { 12, 10, 4, 4 }, // 6
    {  4,  6, 4, 4 }, // 7
    {  8,  6, 4, 4 }, // 8
    { 12,  6, 4, 4 }, // 9
    { 12, 18, 4, 4 }, // decimal point
    { 20, 10, 4, 4 },
    { 16, 10, 4, 4 },
    { 16, 14, 4, 4 }, // times
    { 20, 14, 4, 4 }, // divide
    { 16, 18, 8, 4 }, // equals
    { 16,  6, 8, 4 }, // clear
};
// clang-format on

BOOL PoketchCalculatorGraphics_New(CalculatorGraphics **dest, const CalculatorData *calcState, BgConfig *bgConfig);

void PoketchCalculatorGraphics_Free(CalculatorGraphics *graphics);

extern const PoketchTask sCalculatorTasks[12];

void PoketchCalculatorGraphics_StartTask(CalculatorGraphics *graphics, enum CalculatorGraphicsTask taskID);

BOOL PoketchCalculatorGraphics_TaskIsNotActive(CalculatorGraphics *graphics, enum CalculatorGraphicsTask taskID);

BOOL PoketchCalculatorGraphics_NoActiveTasks(CalculatorGraphics *graphics);

void EndTask(PoketchTaskManager *taskMan);

void Task_DrawBackground(SysTask *task, void *taskMan);

void SaveReleasedButtonTiles(CalculatorGraphics *graphics);

void Task_PressButton(SysTask *task, void *taskMan)
{
    const CalculatorData *calcState = PoketchTask_GetConstTaskData(taskMan);
    CalculatorGraphics *graphics = PoketchTask_GetTaskData(taskMan);
    u32 button = calcState->pressedButton;

    PoketchSystem_PlaySoundEffect(SEQ_SE_DP_POKETCH_003_sseq);

    Bg_LoadToTilemapRect(graphics->bgConfig, BG_LAYER_SUB_2, sPressedButtonTiles[button], sButtonPositions[button].x, sButtonPositions[button].y, sButtonPositions[button].width, sButtonPositions[button].height);
    Bg_CopyTilemapBufferToVRAM(graphics->bgConfig, BG_LAYER_SUB_2);

    EndTask(taskMan);
}

void Task_ReleaseButton(SysTask *task, void *taskMan)
{
    const CalculatorData *calcState = PoketchTask_GetConstTaskData(taskMan);
    u32 button = calcState->pressedButton;

    CalculatorGraphics *graphics = PoketchTask_GetTaskData(taskMan);

    Bg_LoadToTilemapRect(graphics->bgConfig, BG_LAYER_SUB_2, graphics->releasedButtonTiles[button], sButtonPositions[button].x, sButtonPositions[button].y, sButtonPositions[button].width, sButtonPositions[button].height);
    Bg_CopyTilemapBufferToVRAM(graphics->bgConfig, BG_LAYER_SUB_2);

    EndTask(taskMan);
}

void Task_DisplayOperand1(SysTask *task, void *taskMan);

void Task_ClearOutput(SysTask *task, void *taskMan);

void Task_DisplayOperand2(SysTask *task, void *taskMan);

void Task_DisplayResult(SysTask *task, void *taskMan);

void Task_DisplayOperatorAndResult(SysTask *task, void *taskMan);

void Task_DisplayInvalidValue(SysTask *task, void *taskMan);

void Task_UpdateOperator(SysTask *task, void *taskMan);

void UpdateOperatorGraphic(BgConfig *bgConfig, const CalculatorData *calcState);

void ClearOperatorGraphic(BgConfig *bgConfig);

void Task_FreeBackground(SysTask *task, void *taskMan);

void UpdateValueGraphic(BgConfig *bgConfig, const u16 *displayValues);
