#include "global.h"
#include "overlay_102_app_021e937c.h"

#include "overlay_manager.h"

#include "constants/heap.h"

#include "heap.h"
#include "pokemon_types_def.h"
#include "touch_hitbox_controller.h"
#include "overlay_102_easy_chat_app.h"
#include "mail_misc.h"

struct EasyChatApp;

struct EasyChatArgs;

struct EasyChatWordList;

struct TouchHitboxController;



typedef struct EasyChatWordList EasyChatWordList;

typedef void (*EasyChatTaskFunc)(EasyChatApp *easyChatApp, int *state);

void ov102_021E7A24(EasyChatApp *easyChatApp, OverlayManager *appMan);

BOOL EasyChat_Exit(OverlayManager *appMan, int *state);

BOOL EasyChat_Exit(OverlayManager *appMan, int *state) {
    ov102_021E7A24(OverlayManager_GetData(appMan), appMan);

    Heap_Destroy(HEAP_ID_34);
    Heap_Destroy(HEAP_ID_35);

    return 1;
}
