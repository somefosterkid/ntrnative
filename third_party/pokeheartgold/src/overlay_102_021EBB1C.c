#include "global.h"
#include "overlay_102_app_021e937c.h"

#include "bg_window.h"
#include "pokemon_types_def.h"
#include "sprite.h"
#include "sys_task.h"
#include "overlay_102_easy_chat_app.h"
#include "overlay_102_easy_chat_categories_context.h"

void ov102_021EBB1C(EasyChatCategoriesContext *arg0);

struct EasyChatApp;
struct EasyChatArgs;
struct EasyChatWordList;
struct TouchScreenActions;
typedef struct EasyChatArgs EasyChatArgs;
typedef struct EasyChatWordList EasyChatWordList;
typedef struct TouchScreenActions TouchScreenActions;
typedef void (*EasyChatTaskFunc)(EasyChatApp *easyChatApp, int *state);
BOOL ov102_021EC450(void *param0);
BOOL ov102_021EBB44(EasyChatCategoriesContext *ctx);

void ov102_021EBB1C(EasyChatCategoriesContext *arg0) {
    BgSetPosTextAndCommit(arg0->bgConfig, 1U, BG_POS_OP_SET_XSCALE, 0x10);
}

s32 ov102_021EC410(void *, s32, s32, s32, s32);

void ov102_021EBB2C(EasyChatCategoriesContext *arg0);

void ov102_021EBB2C(EasyChatCategoriesContext *arg0) {
    ov102_021EC410(&arg0->unk_1C, 2, 0, -0xA, 0x10);
}

BOOL ov102_021EBB44(EasyChatCategoriesContext *ctx) {
    return ov102_021EC450(&ctx->unk_1C);
}
