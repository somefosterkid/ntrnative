#include "global.h"
#include "overlay_102_unk_struct_ov20_021d4210.h"
#include "overlay_102_app_021e937c.h"

#include "bg_window.h"
#include "gf_gfx_loader.h"
#include "heap.h"
#include "pokemon_types_def.h"
#include "sprite.h"
#include "overlay_102_easy_chat_app.h"
#include "mail_misc.h"
#include "overlay_102_easy_chat_categories_context.h"
#include "touch_hitbox_controller.h"

struct EasyChatApp;

struct EasyChatArgs;

struct EasyChatWordList;

struct TouchHitboxController;



typedef struct EasyChatWordList EasyChatWordList;

typedef void (*EasyChatTaskFunc)(EasyChatApp *easyChatApp, int *state);



void ov102_021EB6C8(EasyChatCategoriesContext *ctx);

void ov102_021EB6C8(EasyChatCategoriesContext *ctx) {
    if (ctx->cursorSprite) {
        Sprite_Delete(ctx->cursorSprite);
    }

    Heap_Free(ctx);
}


u32 ov102_021EB77C(EasyChatCategoriesContext *ctx, BgConfig *bgConfig, u32 baseTile);

u32 ov102_021EB880(EasyChatCategoriesContext *ctx, BgConfig *bgConfig, u32 baseTile);

u32 ov102_021EB94C(EasyChatCategoriesContext *ctx, BgConfig *bgConfig, u32 baseTile);

void ov102_021EB950(EasyChatCategoriesContext *ctx);

void ov102_021EB6E0(EasyChatCategoriesContext *arg0, NARC *arg1);

void ov102_021EB6E0(EasyChatCategoriesContext *arg0, NARC *narc) {
    BgConfig *v0;

    v0 = ov102_021EA268(arg0->unk_00);
    GfGfxLoader_LoadScrnDataFromOpenNarc(narc, 2, v0, GF_BG_LYR_SUB_0_F, 0U, 0U, 1, HEAP_ID_35);
    ov102_021EB94C(arg0, v0, ov102_021EB880(arg0, v0, ov102_021EB77C(arg0, v0, GfGfxLoader_LoadCharDataFromOpenNarc(narc, 3, v0, GF_BG_LYR_SUB_0_F, 0U, 0U, 1, HEAP_ID_35) >> 5)));
    BgSetPosTextAndCommit(v0, 1U, BG_POS_OP_SET_ROT, -4);
    BgSetPosTextAndCommit(v0, 1U, BG_POS_OP_SET_XSCALE, 0x10);
    ov102_021EB950(arg0);
    G2_SetBlendBrightness(2, -0xA);
    BgCommitTilemapBufferToVram(v0, 1U);
}
