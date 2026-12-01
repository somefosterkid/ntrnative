#include "global.h"
#include "overlay_102_app_021e937c.h"

#include "pm_string.h"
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

void sub_02091C40(const EasyChatWordList *wordList, u32 group, u32 index, String *out);

void sub_02091C84(const EasyChatWordList *wordList, u32 letter, u32 index, String *out);

typedef void (*EasyChatTaskFunc)(EasyChatApp *easyChatApp, int *state);

void ov102_021E8FFC(const EasyChatApp *easyChatApp, u32 param1, String *param2);

s32 ov102_021E878C(const UnkStruct_ov20_021D18BC *);
s32 ov102_021E9028(const EasyChatApp *arg0);

void ov102_021E8FFC(const EasyChatApp *easyChatApp, u32 param1, String *param2) {
    if (easyChatApp->mode == GROUP_MODE) {
        sub_02091C40(easyChatApp->unk_18, easyChatApp->categoryCursorPos, param1, param2);
    } else {
        sub_02091C84(easyChatApp->unk_18, easyChatApp->categoryCursorPos, param1, param2);
    }
}

s32 ov102_021E9028(const EasyChatApp *arg0) {
    if (arg0->unk_54.unk_0C.unk_00 != 0) {
        return -1;
    }
    return ov102_021E878C(&arg0->unk_54);
}
