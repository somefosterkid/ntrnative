#include "global.h"

#include "constants/heap.h"

#include "bg_window.h"
#include "easy_chat.h"
#include "error_handling.h"
#include "filesystem.h"
#include "heap.h"
#include "mail_misc.h"
#include "msgdata.h"
#include "pm_string.h"
#include "pokemon_types_def.h"
#include "sprite.h"
#include "sys_task.h"
#include "sys_task_api.h"
#include "touch_hitbox_controller.h"
#include "touchscreen.h"
#include "unk_02009D48.h"
#include "overlay_102_easy_chat_app.h"
#include "overlay_102_easy_chat_categories_context.h"
#include "overlay_102_easy_chat_sentence_view.h"
#include "overlay_102_app_021e937c.h"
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



#if defined(SDK_PORT) || defined(NONMATCHING)
extern SysTaskFunc ov102_021EC788[];
#else
extern u32 ov102_021EC788;
#endif

void ov102_021E940C(Ov102App_021E937C *param0, s32 param1);

void ov102_021E940C(Ov102App_021E937C *param0, s32 param1) {
    UnkStruct_ov102_021E978C *data;
    SysTaskFunc func;
    SysTask *pSVar1;
#if defined(SDK_PORT) || defined(NONMATCHING)
    SysTask **pSlot;
#else
    Ov102App_021E937C *pSlot;
#endif
    s32 iVar3;

    if ((u32)param1 < 0x20) {
        data = Heap_Alloc(HEAP_ID_35, sizeof(UnkStruct_ov102_021E978C));
        if (data != NULL) {
            iVar3 = 0;
            data->unk_14 = 0;
            data->unk_C = param1;
            data->unk_0 = param0;
            data->unk_4 = param0->unk_18;
            data->unk_8 = param0->unk_1C;
#if defined(SDK_PORT) || defined(NONMATCHING)
            pSlot = param0->unk_8;
#else
            pSlot = param0;
#endif
            do {
#if defined(SDK_PORT) || defined(NONMATCHING)
                if (*pSlot == NULL) {
#else
                if (pSlot->unk_8[0] == NULL) {
#endif
#if defined(SDK_PORT) || defined(NONMATCHING)
                    func = ov102_021EC788[param1];
#else
                    func = *(SysTaskFunc *)(&ov102_021EC788 + param1);
#endif
                    data->unk_10 = iVar3;
                    pSVar1 = SysTask_CreateOnMainQueue(func, data, 1);
                    param0->unk_8[iVar3] = pSVar1;
                    return;
                }
                iVar3 = iVar3 + 1;
#if defined(SDK_PORT) || defined(NONMATCHING)
                pSlot++;
#else
                pSlot = (Ov102App_021E937C *)&pSlot->unk_4;
#endif
            } while (iVar3 < 4);
            return;
        }
    } else {
        GF_AssertFail();
    }
    return;
}
