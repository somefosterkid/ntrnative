#include "global.h"
#include "overlay_102_app_021e937c.h"

#include "pokemon_types_def.h"
#include "touch_hitbox_controller.h"
#include "overlay_102_easy_chat_app.h"
#include "mail_misc.h"

struct EasyChatApp;

struct EasyChatArgs;

struct EasyChatWordList;

struct TouchHitboxController;


enum EasyChatMode {
    GROUP_MODE = 0,
    ABC_MODE,
};


typedef struct EasyChatWordList EasyChatWordList;

u32 sub_02091C38(const EasyChatWordList *wordList, u32 group);

u32 sub_02091C74(const EasyChatWordList *wordList, u32 letter);

typedef void (*EasyChatTaskFunc)(EasyChatApp *easyChatApp, int *state);

u32 ov102_021E8FD8(const EasyChatApp *easyChatApp);

u32 ov102_021E8FD8(const EasyChatApp *easyChatApp) {
    if (easyChatApp->mode == GROUP_MODE) {
        return sub_02091C38(easyChatApp->unk_18, easyChatApp->categoryCursorPos);
    } else {
        return sub_02091C74(easyChatApp->unk_18, easyChatApp->categoryCursorPos);
    }
}
