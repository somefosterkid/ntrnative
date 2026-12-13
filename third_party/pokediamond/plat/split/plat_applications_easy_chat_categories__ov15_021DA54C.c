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

u32 EasyChatCategories_PrintABCModeSelection(EasyChatCategoriesContext *ctx, BgConfig *bgConfig, u32 baseTile);

u32 EasyChatCategories_PrintCancelText(EasyChatCategoriesContext *ctx, BgConfig *bgConfig, u32 baseTile);

void ov20_021D3E0C(EasyChatCategoriesContext *ctx)
{
    SpriteResourcesHeader v0;

    ov20_021D2E0C(ctx->unk_00, &v0, 0, 1);
    ctx->cursorSprite = ov20_021D2E50(ctx->unk_00, &v0, 48, 54, 2, NNS_G2D_VRAM_TYPE_2DMAIN);
    Sprite_SetAnim(ctx->cursorSprite, 4);
    Sprite_SetDrawFlag(ctx->cursorSprite, FALSE);
}

void ov20_021D3E48(EasyChatCategoriesContext *ctx, BOOL param1)
{
    Sprite_SetDrawFlag(ctx->cursorSprite, param1);

    if (param1) {
        if (EasyChat_GetMode(ctx->easyChatApp) == GROUP_MODE) {
            Sprite_SetAnim(ctx->cursorSprite, 4);
        } else {
            Sprite_SetAnim(ctx->cursorSprite, 6);
        }
    }
}

void EasyChatCategories_DrawCursor(EasyChatCategoriesContext *ctx, u32 selectedIndex)
{
    u32 mode = EasyChat_GetMode(ctx->easyChatApp);

    VecFx32 position;
    position.z = 0;

    u32 animID;

    if (selectedIndex == EASY_CHAT_CANCEL) {
        position.x = 132;
        position.y = 150;
        animID = 16;
    } else {
        if (mode == GROUP_MODE) {
            position.x = 48 + 80 * (selectedIndex % 3);
            position.y = 54 + 24 * (selectedIndex / 3);
            animID = 4;
        } else {
            u32 x, y;
            EasyChatABCMode_GetCharPos(selectedIndex, &x, &y);

            position.x = 26 + x;
            position.y = 62 + y;
            animID = 6;
        }
    }

    position.x *= FX32_ONE;
    position.y *= FX32_ONE;

    Sprite_SetPosition(ctx->cursorSprite, &position);
    Sprite_SetAnim(ctx->cursorSprite, animID);
}

void ov20_021D3EF8(EasyChatCategoriesContext *ctx)
{
    ctx->unk_14 = 0;
    ov20_021D4FB0(&(ctx->unk_1C), GX_BLEND_PLANEMASK_BG1, -10, 0, 16);
}

BOOL ov20_021D3F10(EasyChatCategoriesContext *ctx)
{
    switch (ctx->unk_14) {
    case 0:
        if (ov20_021D4FF0(&ctx->unk_1C)) {
            ov20_021D4E38(&(ctx->unk_3C), ctx->bgConfig, 1, 1, 24, 6);
            ctx->unk_14++;
        }
        break;
    case 1:
        return ov20_021D4E8C(&(ctx->unk_3C));
    }

    return 0;
}

void ov20_021D3F60(EasyChatCategoriesContext *ctx)
{
    ctx->unk_14 = 0;
    ov20_021D4E38(&(ctx->unk_3C), ctx->bgConfig, 1, 1, -24, 6);
}

BOOL ov20_021D3F84(EasyChatCategoriesContext *ctx)
{
    switch (ctx->unk_14) {
    case 0:
        if (ov20_021D4E8C(&(ctx->unk_3C))) {
            ov20_021D4FB0(&(ctx->unk_1C), GX_BLEND_PLANEMASK_BG1, 0, -10, 16);
            ctx->unk_14++;
        }
        break;
    case 1:
        return ov20_021D4FF0(&ctx->unk_1C);
    }

    return 0;
}

void ov20_021D3FD0(EasyChatCategoriesContext *ctx)
{
    Bg_SetOffset(ctx->bgConfig, BG_LAYER_MAIN_1, BG_OFFSET_UPDATE_SET_Y, 2);
}

void ov20_021D3FE0(EasyChatCategoriesContext *ctx)
{
    ov20_021D4FB0(&ctx->unk_1C, GX_BLEND_PLANEMASK_BG1, 0, -10, 16);
}

BOOL ov20_021D3FF8(EasyChatCategoriesContext *ctx)
{
    return ov20_021D4FF0(&ctx->unk_1C);
}

void ov20_021D4004(EasyChatCategoriesContext *ctx)
{
    ov20_021D4F1C(&ctx->unk_1C, GX_BLEND_PLANEMASK_BG1, GX_BLEND_ALL, 124, 0, (6 * 2));
}

BOOL ov20_021D4020(EasyChatCategoriesContext *ctx)
{
    if (ov20_021D4F4C(&ctx->unk_1C)) {
        Bg_ToggleLayer(BG_LAYER_MAIN_1, FALSE);
        return TRUE;
    }

    return FALSE;
}

void ov20_021D403C(EasyChatCategoriesContext *ctx)
{
    G2_SetBlendAlpha(GX_BLEND_PLANEMASK_BG1, GX_BLEND_ALL, 0, 16);
    Bg_ToggleLayer(BG_LAYER_MAIN_1, TRUE);
    ov20_021D4F1C(&ctx->unk_1C, GX_BLEND_PLANEMASK_BG1, GX_BLEND_ALL, 0, 124, (6 * 2));
}

BOOL ov20_021D4078(EasyChatCategoriesContext *ctx)
{
    return ov20_021D4F4C(&ctx->unk_1C);
}

void ov20_021D4084(EasyChatCategoriesContext *ctx)
{
    int val;

    if (EasyChat_GetMode(ctx->easyChatApp) == GROUP_MODE) {
        val = GROUP_MODE_BG_X_OFFSET;
    } else {
        val = ABC_MODE_BG_X_OFFSET;
    }

    Bg_SetOffset(ctx->bgConfig, BG_LAYER_MAIN_1, BG_OFFSET_UPDATE_SET_X, val);
}

void ov20_021D40A8(EasyChatCategoriesContext *ctx)
{
    int v0;

    if (EasyChat_GetMode(ctx->easyChatApp) == GROUP_MODE) {
        v0 = GROUP_MODE_BG_X_OFFSET - ABC_MODE_BG_X_OFFSET;
    } else {
        v0 = ABC_MODE_BG_X_OFFSET - GROUP_MODE_BG_X_OFFSET;
    }

    ov20_021D4E38(&ctx->unk_3C, ctx->bgConfig, 1, 0, v0, 16);
}

BOOL ov20_021D40DC(EasyChatCategoriesContext *ctx)
{
    return ov20_021D4E8C(&ctx->unk_3C);
}
