#include "global.h"

#include "overlay_102_app_021e937c.h"
#include "overlay_102_app_021eb1e0.h"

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






void ov102_021EB530(UnkStruct_ov20_021D3980 *param0, int param1);



#if defined(SDK_PORT) || defined(NONMATCHING)
void ov102_021EB524(void *cursor, BOOL draw);
#else
void ov102_021EB524();
#endif

void ov102_021E9F38(u32 param_1, UnkStruct_ov102_021E978C *param_2);

void ov102_021E9F38(u32 param_1, UnkStruct_ov102_021E978C *param_2) {
    u16 uVar1;
    Ov102App_021E937C *iVar2;

    iVar2 = param_2->unk_0;
    uVar1 = ov102_021E8FC8(iVar2->unk_18);
    if ((uVar1 & 0xff) == 0) {
        iVar2->unk_1F4 = 0;
#if defined(SDK_PORT) || defined(NONMATCHING)
        ov102_021EB524(&iVar2->unk_1E4->unk_0, FALSE);
#else
        ov102_021EB524(&iVar2->unk_1E4->unk_0);
#endif
        ov102_021EAF5C(iVar2->unk_1E0, 1);
        uVar1 = ov102_021E8FC0(iVar2->unk_18);
        ov102_021EAFF0(iVar2->unk_1E0, uVar1);
    } else {
        iVar2->unk_1F4 = 1;
        ov102_021EAF5C(iVar2->unk_1E0, 0);
#if defined(SDK_PORT) || defined(NONMATCHING)
        ov102_021EB524(&iVar2->unk_1E4->unk_0, TRUE);
#else
        ov102_021EB524(&iVar2->unk_1E4->unk_0, 1);
#endif
        ov102_021EB530(&iVar2->unk_1E4->unk_0, uVar1 & 0xff);
    }
    ov102_021E94A4(param_2);
    return;
}
