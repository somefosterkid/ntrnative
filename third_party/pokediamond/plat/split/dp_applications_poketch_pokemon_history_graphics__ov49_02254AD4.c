#include <nitro.h>

#include "applications/poketch/pokemon_history/graphics.h"
#include "applications/poketch/poketch_animation.h"
#include "applications/poketch/poketch_graphics.h"
#include "applications/poketch/poketch_task.h"

#include "bg_window.h"
#include "font.h"
#include "heap.h"
#include "message.h"
#include "pokemon_icon.h"
#include "string_gf.h"
#include "sys_task_manager.h"
#include "text.h"

#include "notwin/poketch_pokemon_history_dp.h"


/* rodata stays in the overlay's asm */
extern const BgTemplate ov49_02254D20;
extern const PoketchAnimation_AnimationData ov49_02254D60[MAX_HISTORY_SIZE];

void ov49_02254AC0(PoketchTaskManager *taskMan);
void ov49_02254C04(PokemonHistoryGraphics *graphics, const HistoryDataDP *history);

/* Platinum: Task_DrawBackground */
void ov49_02254AD4(SysTask *task, void *taskMan)
{
    PokemonHistoryGraphics *graphics = PoketchTask_GetTaskData(taskMan);
    const HistoryDataDP *history = PoketchTask_GetConstTaskData(taskMan);

    Bg_InitFromTemplate(graphics->bgConfig, BG_LAYER_SUB_2, &ov49_02254D20, BG_TYPE_STATIC);
    Bg_FillTilesRange(graphics->bgConfig, BG_LAYER_SUB_2, 4, 1, 0);
    Bg_FillTilemapRect(graphics->bgConfig, BG_LAYER_SUB_2, 0, 0, 0, POKETCH_WIDTH_TILES, POKETCH_HEIGHT_TILES, 0);
    PoketchGraphics_LoadActivePalette(0, 0);

    Window window;
    Window_Add(graphics->bgConfig, &window, BG_LAYER_SUB_2, 2, 2, 24, 2, 0, 1);
    Window_FillTilemap(&window, 4);
    Window_PutToTilemap(&window);

    /* D/P: NARC_INDEX_MSGDATA__MSG (26), Pokemon History bank 407 */
    String *string = MessageBank_GetNewStringFromNARC(26, 407, 0, HEAP_ID_POKETCH_APP);

    if (string) {
        Text_AddPrinterWithParamsAndColor(&window, FONT_SYSTEM, string, (192 - Font_CalcStringWidth(FONT_SYSTEM, string, 0)) / 2, 0, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(1, 1, 4), NULL);
        Window_LoadTiles(&window);
        String_Free(string);
    }

    Window_Remove(&window);
    Bg_CopyTilemapBufferToVRAM(graphics->bgConfig, BG_LAYER_SUB_2);
    ov49_02254C04(graphics, history);

    GXSDispCnt dispCnt = GXS_GetDispCnt();
    GXS_SetVisiblePlane(dispCnt.visiblePlane | GX_PLANEMASK_BG2);

    ov49_02254AC0(taskMan);
}

/* Platinum: SetupSprites */
void ov49_02254C04(PokemonHistoryGraphics *graphics, const HistoryDataDP *history);
