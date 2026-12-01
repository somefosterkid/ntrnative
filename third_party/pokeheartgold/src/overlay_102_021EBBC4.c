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

BOOL ov102_021EBBC4(EasyChatCategoriesContext *ctx);

BOOL ov102_021EBBC4(EasyChatCategoriesContext *ctx) {
    return ov102_021EC3AC(&ctx->unk_1C);
}
