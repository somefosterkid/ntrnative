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

EasyChatCategoriesContext *EasyChatCategoriesContext_New(UnkStruct_ov20_021D2128 *param0, const EasyChatApp *easyChatApp, const EasyChatWordList *param2)
{
    EasyChatCategoriesContext *ctx = Heap_Alloc(HEAP_ID_35, sizeof(EasyChatCategoriesContext));

    ctx->unk_00 = param0;
    ctx->easyChatApp = easyChatApp;
    ctx->unk_08 = param2;
    ctx->bgConfig = ov20_021D2E04(param0);
    ctx->unk_10 = 0;
    ctx->dummy = 0;
    ctx->cursorSprite = NULL;

    return ctx;
}

void EasyChatCategoriesContext_Free(EasyChatCategoriesContext *ctx)
{
    if (ctx->cursorSprite) {
        Sprite_Delete(ctx->cursorSprite);
    }

    Heap_Free(ctx);
}

void EasyChatCategories_DrawInterface(EasyChatCategoriesContext *ctx);

u32 EasyChatCategories_PrintGroups(EasyChatCategoriesContext *ctx, BgConfig *bgConfig, u32 baseTile);

u32 EasyChatCategories_PrintABCModeSelection(EasyChatCategoriesContext *ctx, BgConfig *bgConfig, u32 baseTile);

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
