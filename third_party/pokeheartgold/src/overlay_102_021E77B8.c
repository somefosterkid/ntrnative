#include "global.h"
#include "overlay_102_app_021e937c.h"

#include "pokemon_types_def.h"
#include "sys_task.h"
#include "screen_fade_internal.h"
#include "overlay_manager.h"
#include "system.h"
#include "touch_hitbox_controller.h"
#include "overlay_102_easy_chat_app.h"

struct OverlayManager;
struct EasyChatApp;
struct EasyChatArgs;
struct EasyChatWordList;
struct SysTaskQueue;
struct TouchHitboxController;
typedef struct EasyChatArgs EasyChatArgs;
typedef struct EasyChatWordList EasyChatWordList;
typedef BOOL (*OverlayFunc)(OverlayManager *appMan, int *state);
void *OverlayManager_GetData(OverlayManager *appMan);
typedef void (*UnkCallback)(void);
enum ButtonMode {
    BUTTON_MODE_NORMAL = 0,
    BUTTON_MODE_START_IS_X = 1,
    BUTTON_MODE_SWAP_XY = 2,
    BUTTON_MODE_L_IS_A = 3,
};
BOOL EasyChat_Main(OverlayManager *appMan, int *state);

s32 ov102_021E940C(Ov102App_021E937C *, s32);
void ov102_021E77F8(u32 arg0, u32 arg1, void *arg2);

BOOL EasyChat_Main(OverlayManager *appMan, int *state) {
    EasyChatApp *easyChatApp = OverlayManager_GetData(appMan);

    easyChatApp->pressedKeys = gSystem.newKeys;
    easyChatApp->heldKeysUnused = gSystem.heldKeys;
    easyChatApp->pressedKeysRepeatable = gSystem.newAndRepeatedKeys;

    TouchHitboxController_IsTriggered(easyChatApp->buttonAction);

    if (easyChatApp->taskFunc != 0L) {
        easyChatApp->taskFunc(easyChatApp, &easyChatApp->taskFuncState);
        return 0;
    } else {
        return easyChatApp->mainFunc(easyChatApp, &easyChatApp->state);
    }
}

void ov102_021E77F8(u32 arg0, u32 arg1, void *arg2) {
    EasyChatApp *app = arg2;

    switch (arg1) {
    case 0:
        app->touchedButtonIndex = arg0;
        switch (arg0) {
        case 2:
            ov102_021E940C(app->unk_14, 0x1C);
            return;
        case 3:
            ov102_021E940C(app->unk_14, 0x1D);
            return;
        }
        break;
    case 1:
    case 3:
        switch (arg0) {
        case 2:
            ov102_021E940C(app->unk_14, 0x1E);
            break;
        case 3:
            ov102_021E940C(app->unk_14, 0x1F);
            break;
        }
        app->touchedButtonIndex = 4;
        return;
    case 2:
        if ((u32)(arg0 - 2) <= 1U) {
            app->touchedButtonIndex = arg0;
            return;
        }
        return;
    default:
        app->touchedButtonIndex = 4;
        break;
    }
}
