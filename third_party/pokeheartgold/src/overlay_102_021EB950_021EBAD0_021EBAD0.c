#include "global.h"
#include "overlay_102_unk_struct_ov20_021d4210.h"
#include "overlay_102_app_021e937c.h"

#include "bg_window.h"
#include "pokemon_types_def.h"
#include "sprite.h"
#include "sys_task.h"
#include "overlay_102_easy_chat_app.h"
#include "mail_misc.h"
#include "touch_hitbox_controller.h"
#include "overlay_102_easy_chat_categories_context.h"

struct EasyChatApp;

struct EasyChatArgs;

struct EasyChatWordList;

struct TouchHitboxController;



typedef struct EasyChatWordList EasyChatWordList;

typedef void (*EasyChatTaskFunc)(EasyChatApp *easyChatApp, int *state);


void ov102_021EC410(EasyChatCategoriesFade *param0, int param1, int param2, int param3, int param4);

BOOL ov102_021EC450(EasyChatCategoriesFade *param0);

BOOL ov102_021EBAD0(EasyChatCategoriesContext *ctx);

BOOL ov102_021EBAD0(EasyChatCategoriesContext *ctx) {
    switch (ctx->unk_14) {
    case 0:
        if (ov102_021EC2EC(&(ctx->unk_3C))) {
            ov102_021EC410(&(ctx->unk_1C), GX_BLEND_PLANEMASK_BG1, 0, -10, 16);
            ctx->unk_14++;
        }
        break;
    case 1:
        return ov102_021EC450(&ctx->unk_1C);
    }

    return 0;
}
