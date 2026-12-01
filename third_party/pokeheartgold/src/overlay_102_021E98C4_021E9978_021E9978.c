#include "global.h"
#include "overlay_102_app_021eb1e0.h"
#include "overlay_102_app_021e937c.h"

#include "constants/heap.h"

#include "bg_window.h"
#include "easy_chat.h"
#include "filesystem.h"
#include "mail_misc.h"
#include "msgdata.h"
#include "pm_string.h"
#include "pokemon_types_def.h"
#include "sprite.h"
#include "sys_task.h"
#include "touch_hitbox_controller.h"
#include "touchscreen.h"
#include "unk_02009D48.h"
#include "overlay_102_easy_chat_app.h"
#include "overlay_102_easy_chat_categories_context.h"
#include "overlay_102_easy_chat_sentence_view.h"
#include "overlay_102_unk_struct_ov20_021d4210.h"

typedef struct EasyChatWordList EasyChatWordList;

typedef struct ColoredArrow ColoredArrow;




typedef struct UnkStruct_ov20_021D4AD4_t UnkStruct_ov20_021D4AD4;

enum EasyChatGroup {
    GROUP_POKEMON = 0,
    GROUP_POKEMON_2,
    GROUP_MOVE,
    GROUP_MOVE_2,
    GROUP_STATUS,
    GROUP_TRAINER,
    GROUP_PEOPLE,
    GROUP_GREETINGS,
    GROUP_LIFESTYLE,
    GROUP_FEELINGS,
    GROUP_TOUGH_WORDS,
    GROUP_UNION,
    EASY_CHAT_GROUP_COUNT,
    GROUP_MODE_CANCEL_INDEX = EASY_CHAT_GROUP_COUNT,
};

enum ABCModeChars {
    A = 0,
    B,
    C,
    D,
    E,
    F,
    G,
    H,
    I,
    J,
    K,
    L,
    M,
    N,
    O,
    P,
    Q,
    R,
    S,
    T,
    U,
    V,
    W,
    X,
    Y,
    Z,
    EXCLAMATION,
    ABC_MODE_CHAR_COUNT,
};

struct EasyChatWordList {
    const EasyChatArgs *easyChatArgs;
    EasyChatManager *wordLoader;
    u32 groupWordCounts[EASY_CHAT_GROUP_COUNT];
    u32 groupStartIndices[EASY_CHAT_GROUP_COUNT];
    u16 wordsByGroup[((((((((((496 + 468) + 18) + 124) + 38) + 38) + 107) + 104) + 47) + 32) + 23)];
    u32 letterWordCounts[ABC_MODE_CHAR_COUNT];
    u32 letterStartIndices[ABC_MODE_CHAR_COUNT];
    u16 wordsByLetter[((((((((((496 + 468) + 18) + 124) + 38) + 38) + 107) + 104) + 47) + 32) + 23)];
    u8 addedWordBits[((((((((((((496 + 468) + 18) + 124) + 38) + 38) + 107) + 104) + 47) + 32) + 23) >> 3) + 1)];
};

typedef u32 TextColor;

struct ColoredArrow {
    TextColor color;
    String *string;
};

typedef void (*EasyChatTaskFunc)(EasyChatApp *easyChatApp, int *state);



typedef struct {
    s16 unk_00;
    s16 unk_02;
} UnkStruct_ov20_021D34CC;

typedef struct {
    String *unk_00;
    const u16 *unk_04;
    int unk_08;
} UnkStruct_ov20_021D33C8;








void ov102_021EB9C0(EasyChatCategoriesContext *ctx, u32 selectedIndex);

BOOL ov102_021EBA5C(EasyChatCategoriesContext *ctx);





s32 ov102_021EB98C(EasyChatCategoriesContext *, s32);

s32 ov102_021EBA44(EasyChatCategoriesContext *);

void ov102_021E9978(s32 arg0, UnkStruct_ov102_021E978C *arg1);

void ov102_021E9978(s32 arg0, UnkStruct_ov102_021E978C *arg1) {
    s32 v0;
    s32 v1;
    s32 v3;
    Ov102App_021E937C *v2;

    v0 = arg1->unk_14;
    v2 = arg1->unk_0;
    switch (v0) {
    case 0:
        ov102_021EAF44(v2->unk_1E0);
        ov102_021EAF7C(v2->unk_1E0);
        ov102_021EADF8(v2->unk_1E0, 1);
        ov102_021EAE40(v2->unk_1E0, 0);
        ov102_021EB664(v2->unk_1E4);
        ov102_021EBA44(v2->unk_1E8);
        ov102_021EA71C(v2->unk_1E0, 0);
        arg1->unk_14 = (s32)(arg1->unk_14 + 1);
        return;
    case 1:
        v3 = ov102_021EBA5C(v2->unk_1E8);
        v1 = ov102_021EA754(v2->unk_1E0);
        if ((v3 != 0) && (v1 != 0)) {
            ov102_021EB9C0(v2->unk_1E8, (u32)ov102_021E8FD0(v2->unk_18));
            ov102_021EB98C(v2->unk_1E8, 1);
            ov102_021E94A4(arg1);
        }
        return;
    }
}

void ov102_021EB624(struct Ov102App_021EB1E0 *arg0);

s32 ov102_021EB654(struct Ov102App_021EB1E0 *arg0);

void ov102_021EBBD0(void *arg0);

void ov102_021EBBF4(void *arg0);

BOOL ov102_021EBC28(void *);

void ov102_021E9A24(s32 arg0, UnkStruct_ov102_021E978C *arg1);

void ov102_021E9A24(s32 arg0, UnkStruct_ov102_021E978C *arg1) {
    s32 v0;
    Ov102App_021E937C *v1;

    v0 = arg1->unk_14;
    v1 = arg1->unk_0;
    switch (v0) {
    case 0:
        ov102_021EB624(v1->unk_1E4);
        arg1->unk_14 = (s32)(arg1->unk_14 + 1);
        return;
    case 1:
        ov102_021EBBF4(v1->unk_1E8);
        arg1->unk_14 = (s32)(arg1->unk_14 + 1);
        return;
    case 2:
        if ((ov102_021EBC28(v1->unk_1E8) != 0) && (ov102_021EB654(v1->unk_1E4) != 0)) {
            ov102_021EBBD0(v1->unk_1E8);
            ov102_021E94A4(arg1);
        }
        return;
    }
}

void ov102_021E9A8C(SysTask *param0, UnkStruct_ov102_021E978C *param1);

void ov102_021E9A8C(SysTask *param0, UnkStruct_ov102_021E978C *param1) {
    u32 v0;
    Ov102App_021E937C *v1;

    v0 = param1->unk_14;
    v1 = param1->unk_0;
    switch (v0) {
    case 0:
        ov102_021EB624(v1->unk_1E4);
        param1->unk_14 = (u32)(param1->unk_14 + 1);
        return;
    case 1:
        ov102_021EB98C(v1->unk_1E8, 0);
        ov102_021EBBF4(v1->unk_1E8);
        param1->unk_14 = (u32)(param1->unk_14 + 1);
        return;
    case 2:
        if (ov102_021EBC28(v1->unk_1E8) != 0) {
            ov102_021EBBD0(v1->unk_1E8);
            param1->unk_14 = (u32)(param1->unk_14 + 1);
            return;
        }
    default:
        return;
    case 3:
        if (ov102_021EB654(v1->unk_1E4) != 0) {
            ov102_021EB9C0(v1->unk_1E8, (u32)ov102_021E8FD0(v1->unk_18));
            ov102_021EB98C(v1->unk_1E8, 1);
            ov102_021E94A4(param1);
        }
        break;
    }
}



void ov102_021EBAAC(void *arg0);


s32 ov102_021EBAD0(void *);

void ov102_021E9B30(s32 arg0, UnkStruct_ov102_021E978C *arg1);

void ov102_021E9B30(s32 arg0, UnkStruct_ov102_021E978C *arg1) {
    s32 v0;
    s32 v1;
    s32 v3;
    Ov102App_021E937C *v2;

    v0 = arg1->unk_14;
    v2 = arg1->unk_0;
    switch (v0) {
    case 0:
        ov102_021EB67C(v2->unk_1E4);
        ov102_021EB98C(v2->unk_1E8, 0);
        ov102_021EBAAC(v2->unk_1E8);
        ov102_021EADF8(v2->unk_1E0, 0);
        ov102_021EAE40(v2->unk_1E0, 0);
        ov102_021EA71C(v2->unk_1E0, 1);
        arg1->unk_14 = (s32)(arg1->unk_14 + 1);
        return;
    case 1:
        v3 = ov102_021EBAD0(v2->unk_1E8);
        v1 = ov102_021EA754(v2->unk_1E0);
        if ((v3 != 0) && (v1 != 0)) {
            ov102_021EAFAC(v2->unk_1E0);
            ov102_021EAF50(v2->unk_1E0);
            v2->unk_1F4 = 0;
            ov102_021E94A4(arg1);
        }
        return;
    }
}
