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


enum EasyChatMode {
    GROUP_MODE = 0,
    ABC_MODE,
};


typedef struct EasyChatWordList EasyChatWordList;

typedef void (*EasyChatTaskFunc)(EasyChatApp *easyChatApp, int *state);



void ov102_021EC4CC(u32 index, u32 *outX, u32 *outY);

void ov102_021EB9C0(EasyChatCategoriesContext *ctx, u32 selectedIndex);

void ov102_021EC410(EasyChatCategoriesFade *param0, int param1, int param2, int param3, int param4);
void ov102_021EBA44(EasyChatCategoriesContext *ctx);

void ov102_021EB9C0(EasyChatCategoriesContext *ctx, u32 selectedIndex) {
    u32 mode = ov102_021E8F7C(ctx->easyChatApp);

    VecFx32 position;
    position.z = 0;

    u32 animID;

    if (selectedIndex == 0xFE) {
        position.x = 224;
        position.y = 176;
        animID = 16;
    } else {
        if (mode == GROUP_MODE) {
            position.x = 48 + 80 * (selectedIndex % 3);
            position.y = 64 + 24 * (selectedIndex / 3);
            animID = 4;
        } else {
            u32 x, y;
            ov102_021EC4CC(selectedIndex, &x, &y);

            position.x = 26 + x;
            position.y = 72 + y;
            animID = 6;
        }
    }

    position.x *= ((fx32)0x0000000000001000L);
    position.y *= ((fx32)0x0000000000001000L);

    Sprite_SetMatrix(ctx->cursorSprite, &position);
    Sprite_SetAnimCtrlSeq(ctx->cursorSprite, animID);
}

void ov102_021EBA44(EasyChatCategoriesContext *ctx) {
    ctx->unk_14 = 0;
    ov102_021EC410(&(ctx->unk_1C), GX_BLEND_PLANEMASK_BG1, -10, 0, 16);
}
