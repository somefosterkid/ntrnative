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
#include "dpcall/GfGfxLoader_LoadScrnData.h"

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

void EasyChatCategories_DrawInterface(EasyChatCategoriesContext *ctx)
{
    BgConfig *bgConfig = ov20_021D2E04(ctx->unk_00);

    GfGfxLoader_LoadScrnData(NARC_INDEX_GRAPHIC__PMSI, 2, bgConfig, BG_LAYER_MAIN_1, 0, 0, TRUE, HEAP_ID_35);

    u32 baseTile = Graphics_LoadTilesToBgLayer(NARC_INDEX_GRAPHIC__PMSI, 3, bgConfig, BG_LAYER_MAIN_1, 0, 0, TRUE, HEAP_ID_35);
    baseTile /= TILE_SIZE_4BPP;
    baseTile = EasyChatCategories_PrintGroups(ctx, bgConfig, baseTile);
    baseTile = EasyChatCategories_PrintABCModeSelection(ctx, bgConfig, baseTile);

    EasyChatCategories_PrintCancelText(ctx, bgConfig, baseTile);
    Bg_SetOffset(bgConfig, BG_LAYER_MAIN_1, BG_OFFSET_UPDATE_SET_X, GROUP_MODE_BG_X_OFFSET);
    Bg_SetOffset(bgConfig, BG_LAYER_MAIN_1, BG_OFFSET_UPDATE_SET_Y, 2);
    ov20_021D3E0C(ctx);

    G2_SetBlendBrightness(GX_BLEND_PLANEMASK_BG1, -10);
    G2_SetWnd0InsidePlane(GX_WND_PLANEMASK_ALL, TRUE);
    G2_SetWndOutsidePlane(GX_WND_PLANEMASK_ALL ^ GX_WND_PLANEMASK_BG1, TRUE);
    G2_SetWnd0Position(0, 0, 255, 160);
    GX_SetVisibleWnd(GX_WNDMASK_W0);

    Bg_CopyTilemapBufferToVRAM(bgConfig, BG_LAYER_MAIN_1);
}

u32 EasyChatCategories_PrintGroups(EasyChatCategoriesContext *ctx, BgConfig *bgConfig, u32 baseTile)
{
    int tilemapLeft, tilemapTop;

    MessageLoader *loader = MessageLoader_Init(MSG_LOADER_LOAD_ON_DEMAND, NARC_INDEX_MSGDATA__PL_MSG, TEXT_BANK_EASY_CHAT_GROUPS_DP, HEAP_ID_35);

    tilemapLeft = 1;
    tilemapTop = 9;

    for (int i = 0; i < EASY_CHAT_GROUP_COUNT; i++) {
        if (i != 0 && i % 3 == 0) {
            tilemapLeft = 1;
            tilemapTop += GROUP_WINDOW_HEIGHT + 1;
        }

        String *string;
        TextColor color;

        if (EasyChatWordList_GetGroupWordCount(ctx->unk_08, i)) {
            string = MessageLoader_GetNewString(loader, i);
            color = TEXT_COLOR(1, 2, 15);
        } else {
            string = MessageLoader_GetNewString(loader, EasyChatGroups_Text_QuestionMarks);
            color = TEXT_COLOR(3, 4, 15);
        }

        GF_ASSERT(baseTile < 1024 - GROUP_WINDOW_WIDTH * GROUP_WINDOW_HEIGHT);

        Window window;

        Window_Add(bgConfig, &window, BG_LAYER_MAIN_1, tilemapLeft, tilemapTop, GROUP_WINDOW_WIDTH, GROUP_WINDOW_HEIGHT, 11, baseTile);
        Window_FillTilemap(&window, 15);

        u32 xOffset = (GROUP_WINDOW_WIDTH * TILE_WIDTH_PIXELS - Font_CalcStringWidth(FONT_SYSTEM, string, 0)) / 2;

        Text_AddPrinterWithParamsAndColor(&window, FONT_SYSTEM, string, xOffset, 0, TEXT_SPEED_NO_TRANSFER, color, NULL);
        Window_PutToTilemap(&window);
        Window_LoadTiles(&window);
        String_Free(string);
        Window_Remove(&window);

        baseTile += GROUP_WINDOW_WIDTH * GROUP_WINDOW_HEIGHT;
        tilemapLeft += GROUP_WINDOW_WIDTH + 1;
    }

    MessageLoader_Free(loader);

    return baseTile;
}

static const struct {
    u16 tilemapLeft;
    u16 tilemapTop;
} sCancelWindowPositions[] = {
    { 12, 21 },
    { 44, 21 },
};

u32 EasyChatCategories_PrintCancelText(EasyChatCategoriesContext *ctx, BgConfig *bgConfig, u32 baseTile);
