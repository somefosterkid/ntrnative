#include "global.h"
#include "overlay_102_easy_chat_app.h"

#include "mail_misc.h"
#include "overlay_manager.h"
#include "touch_hitbox_controller.h"
#include "overlay_102_app_021e937c.h"

void ov102_021E77F8(u32 arg0, u32 arg1, void *arg2);


s32 ov102_021E8D50(void *, s32 *);


void *sub_02091880(s32, EasyChatArgs *);

extern s32 ov102_021E8D60;

extern TouchscreenHitbox ov102_021EC648;


void *ov102_021E7888(OverlayManager *arg0);

void *ov102_021E7888(OverlayManager *man) {
    EasyChatApp *app;
    EasyChatArgs *args;

    app = OverlayManager_CreateAndGetData(man, sizeof(EasyChatApp), HEAP_ID_34);
    MI_CpuFill8(app, 0U, sizeof(EasyChatApp));
    args = OverlayManager_GetArgs(man);
    app->args = args;
    app->type = sub_02090D70(args);
    app->unk_74 = sub_02090E44(app->args);
    sub_02090D8C(app->args, app->words, &app->sentence);
    if (app->type == 2) {
        ov102_021E7934(&app->unk_64, &app->sentence);
    }
    app->unk_18 = sub_02091880(0x22, app->args);
    app->unk_14 = ov102_021E909C(app, app->unk_18);
    app->buttonAction = TouchHitboxController_Create(&ov102_021EC648, 5U, ov102_021E77F8, app, HEAP_ID_34);
    app->unk_44 = 0;
    app->unk_48 = 0;
    app->mode = 0;
    app->taskFunc = NULL;
    app->taskFuncState = 0;
    app->currentWordSlot = 0;
    ov102_021E7A4C(app, ov102_021E7AA4);
    ov102_021E8D50(app, &ov102_021E8D60);
    return app;
}
