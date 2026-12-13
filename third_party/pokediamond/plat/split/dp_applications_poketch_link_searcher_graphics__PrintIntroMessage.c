#include "applications/poketch/link_searcher/graphics.h"

#include <nitro.h>

#include "applications/poketch/poketch_animation.h"
#include "applications/poketch/poketch_graphics.h"
#include "applications/poketch/poketch_system.h"
#include "applications/poketch/poketch_task.h"

#include "bg_window.h"
#include "font.h"
#include "graphics.h"
#include "heap.h"
#include "message.h"
#include "string_gf.h"
#include "sys_task_manager.h"
#include "text.h"

#include "res/graphics/poketch/poketch.naix"
#include "res/sound/pl_sound_data.naix"
#include "res/text/bank/poketch_link_searcher.h"

#define SPRITE_DS           0
#define SPRITE_WIFI_BARS    1
#define SPRITE_ERROR_BUBBLE 2
#define SPRITE_CONNECTED    3

void SetupSprites(LinkSearcherGraphics *graphics, const LinkResults *results);
void UnloadSprites(LinkSearcherGraphics *graphics);

void EndTask(PoketchTaskManager *taskMan);
void Task_DrawBackground(SysTask *task, void *taskMan);
void Task_FreeBackground(SysTask *task, void *taskMan);
void Task_ShowIntroScreen(SysTask *task, void *taskMan);
void Task_Searching(SysTask *task, void *taskMan);
void Task_ShowUnusableError(SysTask *task, void *taskMan);
void Task_ShowDontMoveError(SysTask *task, void *taskMan);
void Task_ShowResults(SysTask *task, void *taskMan);
void Task_Unused(SysTask *task, void *taskMan);

void PrintIntroMessage(LinkSearcherGraphics *graphics);
void PrintSearchingMessage(LinkSearcherGraphics *graphics);
void PrintUnusableError(LinkSearcherGraphics *graphics);
void PrintDontMoveError(LinkSearcherGraphics *graphics);
void PrintSearchResults(LinkSearcherGraphics *graphics, const LinkResults *results);

BOOL PoketchLinkSearcherGraphics_New(LinkSearcherGraphics **dest, const LinkResults *results, BgConfig *bgConfig);

void PoketchLinkSearchGraphics_Free(LinkSearcherGraphics *graphics);

void SetupSprites(LinkSearcherGraphics *graphics, const LinkResults *results);

void UnloadSprites(LinkSearcherGraphics *graphics);

extern const PoketchTask sLinkSearcherTasks[9];

void PoketchLinkSearcherGraphics_StartTask(LinkSearcherGraphics *graphics, enum LinkSearcherGraphicsTask taskID);

BOOL PoketchLinkSearcherGraphics_TaskIsNotActive(LinkSearcherGraphics *graphics, enum LinkSearcherGraphicsTask taskID);

BOOL PoketchLinkSearcherGraphics_NoActiveTasks(LinkSearcherGraphics *graphics);

void EndTask(PoketchTaskManager *taskMan);

void Task_DrawBackground(SysTask *task, void *taskMan);

void Task_FreeBackground(SysTask *task, void *taskMan);

void Task_ShowIntroScreen(SysTask *task, void *taskMan);

void Task_Searching(SysTask *task, void *taskMan);

void Task_ShowUnusableError(SysTask *task, void *taskMan);

void Task_ShowDontMoveError(SysTask *task, void *taskMan);

void Task_ShowResults(SysTask *task, void *taskMan);

void Task_Unused(SysTask *task, void *taskMan);

void PrintIntroMessage(LinkSearcherGraphics *graphics)
{
    Window_FillTilemap(&graphics->window, 4);

    MessageLoader_GetString(graphics->msgLoader, LinkSearcher_Text_Title, graphics->string);
    u32 xOffset = (192 - Font_CalcStringWidth(FONT_SYSTEM, graphics->string, 0)) / 2;
    Text_AddPrinterWithParamsAndColor(&graphics->window, FONT_SYSTEM, graphics->string, xOffset, 8, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(1, 1, 4), NULL);

    MessageLoader_GetString(graphics->msgLoader, LinkSearcher_Text_TouchToBegin, graphics->string);
    xOffset = (192 - Font_CalcStringWidth(FONT_SYSTEM, graphics->string, 0)) / 2;
    Text_AddPrinterWithParamsAndColor(&graphics->window, FONT_SYSTEM, graphics->string, xOffset, 56, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(1, 1, 4), NULL);

    Window_LoadTiles(&graphics->window);
}

void PrintSearchingMessage(LinkSearcherGraphics *graphics)
{
    Window_FillTilemap(&graphics->window, 4);

    MessageLoader_GetString(graphics->msgLoader, LinkSearcher_Text_Searching, graphics->string);
    u32 xOffset = (192 - Font_CalcMaxLineWidth(FONT_SYSTEM, graphics->string, 0)) / 2;
    Text_AddPrinterWithParamsAndColor(&graphics->window, FONT_SYSTEM, graphics->string, xOffset, 16, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(1, 1, 4), NULL);

    Window_LoadTiles(&graphics->window);
}

void PrintUnusableError(LinkSearcherGraphics *graphics)
{
    Window_FillTilemap(&graphics->window, 4);

    MessageLoader_GetString(graphics->msgLoader, LinkSearcher_Text_Error, graphics->string);
    u32 xOffset = (192 - Font_CalcStringWidth(FONT_SYSTEM, graphics->string, 0)) / 2;
    Text_AddPrinterWithParamsAndColor(&graphics->window, FONT_SYSTEM, graphics->string, xOffset, 8, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(1, 1, 4), NULL);

    MessageLoader_GetString(graphics->msgLoader, LinkSearcher_Text_Unusable, graphics->string);
    Text_AddPrinterWithParamsAndColor(&graphics->window, FONT_SYSTEM, graphics->string, 16, 24, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(1, 1, 4), NULL);

    Window_LoadTiles(&graphics->window);
}

void PrintDontMoveError(LinkSearcherGraphics *graphics)
{
    Window_FillTilemap(&graphics->window, 4);

    MessageLoader_GetString(graphics->msgLoader, LinkSearcher_Text_Error, graphics->string);
    u32 xOffset = (192 - Font_CalcStringWidth(FONT_SYSTEM, graphics->string, 0)) / 2;
    Text_AddPrinterWithParamsAndColor(&graphics->window, FONT_SYSTEM, graphics->string, xOffset, 8, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(1, 1, 4), NULL);

    MessageLoader_GetString(graphics->msgLoader, LinkSearcher_Text_DontMove, graphics->string);
    xOffset = (192 - Font_CalcMaxLineWidth(FONT_SYSTEM, graphics->string, 0)) / 2;
    Text_AddPrinterWithParamsAndColor(&graphics->window, FONT_SYSTEM, graphics->string, xOffset, 24, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(1, 1, 4), NULL);

    Window_LoadTiles(&graphics->window);
}

void PrintSearchResults(LinkSearcherGraphics *graphics, const LinkResults *results)
{
    static const u8 entryIDs[] = {
        LinkSearcher_Text_UnionRoom,
        LinkSearcher_Text_Underground,
        LinkSearcher_Text_Colosseum,
        LinkSearcher_Text_OtherLinks,
    };

    Window_FillTilemap(&graphics->window, 4);
    MessageLoader_GetString(graphics->msgLoader, LinkSearcher_Text_Status, graphics->string);

    u32 xOffset = (192 - Font_CalcStringWidth(FONT_SYSTEM, graphics->string, 0)) / 2;
    Text_AddPrinterWithParamsAndColor(&graphics->window, FONT_SYSTEM, graphics->string, xOffset, 8, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(1, 1, 4), NULL);

    for (int i = 0; i < 4; i++) {
        MessageLoader_GetString(graphics->msgLoader, entryIDs[i], graphics->string);
        Text_AddPrinterWithParamsAndColor(&graphics->window, FONT_SYSTEM, graphics->string, 8, 32 + 16 * i, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(1, 1, 4), NULL);
        String_FormatInt(graphics->string, results->results[i], 2, PADDING_MODE_ZEROES, CHARSET_MODE_EN);
        Text_AddPrinterWithParamsAndColor(&graphics->window, FONT_SYSTEM, graphics->string, 160, 32 + 16 * i, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(1, 1, 4), NULL);
    }

    Window_LoadTiles(&graphics->window);
}
