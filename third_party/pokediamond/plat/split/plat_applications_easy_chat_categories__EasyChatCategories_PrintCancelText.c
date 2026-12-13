#include "applications/easy_chat/categories.h"

#include <nitro.h>

#include "applications/easy_chat/abc_mode.h"
#include "applications/easy_chat/defs.h"
#include "applications/easy_chat/main.h"
#include "applications/easy_chat/ov20_021D2098.h"
#include "applications/easy_chat/ov20_021D4E38.h"
#include "applications/easy_chat/struct_ov20_021D2128_decl.h"
#include "applications/easy_chat/struct_ov20_021D4E8C.h"
#include "applications/easy_chat/struct_ov20_021D4FF0.h"

#include "bg_window.h"
#include "easy_chat_word_list.h"
#include "enums.h"
#include "font.h"
#include "graphics.h"
#include "heap.h"
#include "message.h"
#include "narc.h"
#include "sprite.h"
#include "string_gf.h"
#include "sys_task_manager.h"
#include "text.h"

#include "res/text/bank/easy_chat_groups.h"

#define GROUP_MODE_BG_X_OFFSET -4
#define ABC_MODE_BG_X_OFFSET   252

#define GROUP_WINDOW_WIDTH  9
#define GROUP_WINDOW_HEIGHT 2

#define ABC_MODE_WINDOW_WIDTH  25
#define ABC_MODE_WINDOW_HEIGHT 8

#define CANCEL_WINDOW_WIDTH  8
#define CANCEL_WINDOW_HEIGHT 2

u32 EasyChatCategories_PrintGroups(EasyChatCategoriesContext *ctx, BgConfig *bgConfig, u32 baseTile);
static u32 EasyChatCategories_PrintABCModeSelection(EasyChatCategoriesContext *ctx, BgConfig *bgConfig, u32 baseTile);
u32 EasyChatCategories_PrintCancelText(EasyChatCategoriesContext *ctx, BgConfig *bgConfig, u32 baseTile);
static void ov20_021D3E0C(EasyChatCategoriesContext *ctx);


#define TEXT_BANK_EASY_CHAT_GROUPS_DP 385 // D/P msg bank NARC_msg_narc_0385_bin

void EasyChatCategories_DrawInterface(EasyChatCategoriesContext *ctx);

u32 EasyChatCategories_PrintGroups(EasyChatCategoriesContext *ctx, BgConfig *bgConfig, u32 baseTile);

static const struct {
    u16 tilemapLeft;
    u16 tilemapTop;
} sCancelWindowPositions[] = {
    { 12, 21 },
    { 44, 21 },
};

u32 EasyChatCategories_PrintCancelText(EasyChatCategoriesContext *ctx, BgConfig *bgConfig, u32 baseTile)
{
    MessageLoader *loader = MessageLoader_Init(MSG_LOADER_LOAD_ON_DEMAND, NARC_INDEX_MSGDATA__PL_MSG, TEXT_BANK_EASY_CHAT_GROUPS_DP, HEAP_ID_35);
    String *string = MessageLoader_GetNewString(loader, EasyChatGroups_Text_Cancel);
    int xOffset = (8 * TILE_WIDTH_PIXELS - Font_CalcStringWidth(FONT_SYSTEM, string, 0)) / 2;

    for (int i = 0; i < NELEMS(sCancelWindowPositions); i++) {
        GF_ASSERT(baseTile < 1024 - CANCEL_WINDOW_WIDTH * CANCEL_WINDOW_HEIGHT);

        Window window;

        Window_Add(bgConfig, &window, BG_LAYER_MAIN_1, sCancelWindowPositions[i].tilemapLeft, sCancelWindowPositions[i].tilemapTop, CANCEL_WINDOW_WIDTH, CANCEL_WINDOW_HEIGHT, 11, baseTile);
        Window_FillTilemap(&window, 15);
        Text_AddPrinterWithParamsAndColor(&window, FONT_SYSTEM, string, xOffset, 0, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(1, 2, 15), NULL);
        Window_PutToTilemap(&window);
        Window_LoadTiles(&window);
        Window_Remove(&window);

        baseTile += CANCEL_WINDOW_WIDTH * CANCEL_WINDOW_HEIGHT;
    }

    String_Free(string);
    MessageLoader_Free(loader);

    return baseTile;
}
