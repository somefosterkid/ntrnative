#include "global.h"
#include "overlay_102_app_021e937c.h"

#include "constants/heap.h"

#include "bg_window.h"
#include "easy_chat.h"
#include "filesystem.h"
#include "mail_message.h"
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




void ov102_021E940C(Ov102App_021E937C *param0, int param1);

s32 ov102_021E8D50(void *, s32 *);

s32 ov102_021E8EF8(void *);

s32 ov102_021E8F14(void *);


s32 ov102_021E9464(Ov102App_021E937C *);

s32 ov102_021EA258(Ov102App_021E937C *);


extern s32 ov102_021E8E84;

void ov102_021E8D94(EasyChatApp *arg0, u32 *arg1);

void ov102_021E8D94(EasyChatApp *arg0, u32 *arg1) {
    s32 v0;
    u32 v1;

    v1 = *arg1;
    switch (v1) {
    case 0:
        if ((ov102_021E8EF8(arg0) != 0) || (sub_02090D88(arg0->args) != 0)) {
            if (ov102_021E8F14(arg0) != 0) {
                ov102_021E8F5C(&arg0->unk_70, 1, 0);
                ov102_021E940C(((Ov102App_021E937C *)arg0->unk_14), 0x15);
                *arg1 = 1;
                return;
            }
            ov102_021E940C(((Ov102App_021E937C *)arg0->unk_14), 0x17);
            *arg1 = 2;
            return;
        }
        ov102_021E8D50(arg0, &ov102_021E8E84);
        return;
    case 1:
        v0 = ov102_021EA258(((Ov102App_021E937C *)arg0->unk_14));
        switch (v0) {
        case 0:
            ov102_021E940C(((Ov102App_021E937C *)arg0->unk_14), 0x19);
            *arg1 = 3;
            return;
        case 1:
            if (*((s32 *)&arg0->type) == 2) {
                MailMsg_SetTrailingFieldsEmpty(&arg0->sentence);
            }
            sub_02090E04(arg0->args, arg0->words, &arg0->sentence);
            ov102_021E7A4C(arg0, ov102_021E8D1C);
            *arg1 = 3;
            return;
        }
        break;
    case 2:
        if ((0xF3 & arg0->pressedKeys) || (System_GetTouchNew() != 0)) {
            ov102_021E940C(((Ov102App_021E937C *)arg0->unk_14), 0x14);
            *arg1 = 3;
            return;
        }
    default:
        return;
    case 3:
        if (ov102_021E9464(((Ov102App_021E937C *)arg0->unk_14)) != 0) {
            ov102_021E8D58(arg0);
        }
        break;
    }
}
