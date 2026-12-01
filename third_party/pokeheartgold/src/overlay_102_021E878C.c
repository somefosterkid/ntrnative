#include "global.h"
#include "overlay_102_app_021e937c.h"
#include "constants/heap.h"
#include "overlay_42.h"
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
#include "overlay_49_unk_struct_ov70_02263344_t.h"
#include "overlay_102_easy_chat_categories_context.h"
#include "overlay_102_easy_chat_sentence_view.h"
#include "overlay_102_unk_struct_ov20_021d4210.h"

s32 ov102_021E878C(const UnkStruct_ov20_021D18BC *arg0);

struct UnkStruct_ov70_0225DEE8_t;
struct UnkStruct_ov70_02263344_t;
typedef struct UnkStruct_ov70_0225DEE8_t UnkStruct_ov70_0225DEE8;
typedef struct UnkStruct_ov70_02263344_t UnkStruct_ov70_02263344;
typedef BOOL (*UnkFuncPtr_ov70_0226DA18)(UnkStruct_ov70_02263344 *, UnkStruct_ov70_0225DEE8 *, u32);
typedef struct {
    UnkFuncPtr_ov70_0226DA18 unk_00;
    UnkFuncPtr_ov70_0226DA18 unk_04;
} UnkStruct_ov70_0226DA18;
typedef struct {
    const UnkStruct_ov70_0226DA18 *unk_00;
    void *unk_04;
    void *unk_08;
    u32 unk_0C;
} UnkStruct_ov70_0226308C;
u32 ov102_021E87A8(const UnkStruct_ov20_021D18BC *param0);
u16 ov102_021E87AC(const UnkStruct_ov20_021D18BC *param0);
u16 ov102_021E87B0(const UnkStruct_ov20_021D18BC *param0);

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
void ov102_021E8B18(EasyChatApp *, int *);
s32 ov102_021E9464(Ov102App_021E937C *);
s32 ov102_021E947C(Ov102App_021E937C *, s32);
int ov102_021E87B4(EasyChatApp *arg0, int *arg1);

s32 ov102_021E878C(const UnkStruct_ov20_021D18BC *arg0) {
    return arg0->unk_06 + (arg0->unk_07 * 2);
}

s32 ov102_021E8798(const UnkStruct_ov20_021D18BC *arg0);

s32 ov102_021E8798(const UnkStruct_ov20_021D18BC *arg0) {
    return (arg0->unk_00 * 2) + ov102_021E878C(arg0);
}

u32 ov102_021E87A8(const UnkStruct_ov20_021D18BC *param0) {
    return param0->unk_08;
}

u16 ov102_021E87AC(const UnkStruct_ov20_021D18BC *param0) {
    return param0->unk_00;
}

u16 ov102_021E87B0(const UnkStruct_ov20_021D18BC *param0) {
    return param0->unk_02;
}

int ov102_021E87B4(EasyChatApp *arg0, int *arg1) {
    u32 v0;

    v0 = *arg1;
    switch (v0) {
    case 0:
        ov102_021E8B18(arg0, arg1);
        break;
    case 1:
        if (ov102_021E947C(arg0->unk_14, 0x13) != 0) {
            *arg1 = 0;
        }
        break;
    case 2:
        if (ov102_021E947C(arg0->unk_14, 0x13) != 0) {
            ov102_021E940C(arg0->unk_14, 0x12);
            *arg1 = 0;
        }
        break;
    case 3:
        if (ov102_021E9464(arg0->unk_14) != 0) {
            ov102_021E7A4C(arg0, arg0->nextMainFunc);
            *arg1 = 0;
        }
        break;
    }
    return 0;
}
