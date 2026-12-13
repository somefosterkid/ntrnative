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
u32 EasyChatCategories_PrintABCModeSelection(EasyChatCategoriesContext *ctx, BgConfig *bgConfig, u32 baseTile);
u32 EasyChatCategories_PrintCancelText(EasyChatCategoriesContext *ctx, BgConfig *bgConfig, u32 baseTile);
void ov20_021D3E0C(EasyChatCategoriesContext *ctx);

EasyChatCategoriesContext *EasyChatCategoriesContext_New(UnkStruct_ov20_021D2128 *param0, const EasyChatApp *easyChatApp, const EasyChatWordList *param2);

void EasyChatCategoriesContext_Free(EasyChatCategoriesContext *ctx);

void EasyChatCategories_DrawInterface(EasyChatCategoriesContext *ctx);

u32 EasyChatCategories_PrintGroups(EasyChatCategoriesContext *ctx, BgConfig *bgConfig, u32 baseTile);

u32 EasyChatCategories_PrintABCModeSelection(EasyChatCategoriesContext *ctx, BgConfig *bgConfig, u32 baseTile)
{
    GF_ASSERT(baseTile < 1024 - ABC_MODE_WINDOW_WIDTH * ABC_MODE_WINDOW_HEIGHT);

    Window window;
    Window_Add(bgConfig, &window, BG_LAYER_MAIN_1, 34, 10, ABC_MODE_WINDOW_WIDTH, ABC_MODE_WINDOW_HEIGHT, 11, baseTile);
    baseTile += ABC_MODE_WINDOW_WIDTH * ABC_MODE_WINDOW_HEIGHT;

    String *string = String_Init(4, HEAP_ID_35);

    Window_FillTilemap(&window, 15);

    u32 count = EasyChatABCMode_GetCharCount();

    for (u32 i = 0; i < count; i++) {
        u32 x, y;
        EasyChatABCMode_GetCharCode(i, string);
        EasyChatABCMode_GetCharPos(i, &x, &y);

        TextColor color;
        if (EasyChatWordList_GetLetterWordCount(ctx->unk_08, i)) {
            color = TEXT_COLOR(1, 2, 15);
        } else {
            color = TEXT_COLOR(3, 4, 15);
        }

        Text_AddPrinterWithParamsAndColor(&window, FONT_SYSTEM, string, x + 3, y, TEXT_SPEED_NO_TRANSFER, color, NULL);
    }

    Window_LoadTiles(&window);
    Window_PutToTilemap(&window);

    String_Free(string);
    Window_Remove(&window);

    return baseTile;
}

u32 EasyChatCategories_PrintCancelText(EasyChatCategoriesContext *ctx, BgConfig *bgConfig, u32 baseTile);

void ov20_021D3E0C(EasyChatCategoriesContext *ctx);

void ov20_021D3E48(EasyChatCategoriesContext *ctx, BOOL param1);

void EasyChatCategories_DrawCursor(EasyChatCategoriesContext *ctx, u32 selectedIndex);

void ov20_021D3EF8(EasyChatCategoriesContext *ctx);

BOOL ov20_021D3F10(EasyChatCategoriesContext *ctx);

void ov20_021D3F60(EasyChatCategoriesContext *ctx);

BOOL ov20_021D3F84(EasyChatCategoriesContext *ctx);

void ov20_021D3FD0(EasyChatCategoriesContext *ctx);

void ov20_021D3FE0(EasyChatCategoriesContext *ctx);

BOOL ov20_021D3FF8(EasyChatCategoriesContext *ctx);

void ov20_021D4004(EasyChatCategoriesContext *ctx);

BOOL ov20_021D4020(EasyChatCategoriesContext *ctx);

void ov20_021D403C(EasyChatCategoriesContext *ctx);

BOOL ov20_021D4078(EasyChatCategoriesContext *ctx);

void ov20_021D4084(EasyChatCategoriesContext *ctx);

void ov20_021D40A8(EasyChatCategoriesContext *ctx);

BOOL ov20_021D40DC(EasyChatCategoriesContext *ctx);
