#include "global.h"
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



Sprite *ov102_021EA2B4(Ov102App_021E937C *param0, SpriteResourcesHeader *param1, u32 param2, u32 param3, u32 param4, int param5);

s32 ov102_021EA270(Ov102App_021E937C *, SpriteResourcesHeader *, s32, s32);


void ov102_021EBD68(UnkStruct_ov20_021D4210 *param0) {
    SpriteResourcesHeader v0;
    Sprite *sprite;
    Sprite *v1;
    Sprite *v2;

    ov102_021EA270(param0->unk_00, &v0, 0, 0);
    sprite = ov102_021EA2B4(param0->unk_00, &v0, 0x48U, 0x38U, 3U, 1);
    param0->unk_30 = sprite;
    Sprite_SetAnimCtrlSeq(sprite, 8);
    Sprite_SetDrawFlag(param0->unk_30, 0);
    v1 = ov102_021EA2B4(param0->unk_00, &v0, 0xF0U, 0x50U, 4U, 1);
    param0->unk_34 = v1;
    Sprite_SetAnimCtrlSeq(v1, 0x18);
    Sprite_SetDrawFlag(param0->unk_34, 0);
    v2 = ov102_021EA2B4(param0->unk_00, &v0, 0xF0U, 0x80U, 4U, 1);
    param0->unk_38 = v2;
    Sprite_SetAnimCtrlSeq(v2, 0x1A);
    Sprite_SetDrawFlag(param0->unk_38, 0);
}
