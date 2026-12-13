#include "applications/easy_chat/main.h"

#include <nitro.h>

#include "applications/easy_chat/abc_mode.h"
#include "applications/easy_chat/defs.h"
#include "applications/easy_chat/ov20_021D2098.h"
#include "applications/easy_chat/struct_ov20_021D2128_decl.h"

#include "easy_chat_args.h"
#include "easy_chat_sentence.h"
#include "easy_chat_word_list.h"
#include "easy_chat_words.h"
#include "heap.h"
#include "overlay_manager.h"
#include "sound.h"
#include "sound_playback.h"
#include "string_gf.h"
#include "system.h"
#include "touch_screen.h"
#include "touch_screen_actions.h"

enum EasyChatTouchButton {
    TOUCH_BUTTON_GROUP_MODE = 0,
    TOUCH_BUTTON_ABC_MODE,
    TOUCH_BUTTON_PAGE_UP,
    TOUCH_BUTTON_PAGE_DOWN,
    TOUCH_BUTTON_NONE,
};

#define EC_JOY_NEW(buttons)    (easyChatApp->pressedKeys & (buttons))
#define EC_JOY_REPEAT(buttons) (easyChatApp->pressedKeysRepeatable & (buttons))

static EasyChatApp *EasyChatApp_New(ApplicationManager *appMan);
static void ov20_021D0F64(UnkStruct_ov20_021D0F64 *param0, EasyChatSentence *param1);
static void EasyChat_FreeAppData(EasyChatApp *easyChatApp, ApplicationManager *appMan);
static int EasyChat_Main_Initial(EasyChatApp *easyChatApp, int *param1);
static int EasyChat_Main_OneWord(EasyChatApp *easyChatApp, int *param1);
static int EasyChat_Main_TwoWords(EasyChatApp *easyChatApp, int *param1);
static int EasyChat_Main_Sentence(EasyChatApp *easyChatApp, int *param1);
static int ov20_021D1468(EasyChatApp *easyChatApp, int *param1);
static int EasyChat_Main_SelectCategory(EasyChatApp *easyChatApp, int *param1);
static BOOL ov20_021D16E8(EasyChatApp *easyChatApp);
BOOL EasyChat_HandleCategoryCursorMovement(EasyChatApp *easyChatApp);
BOOL EasyChat_HandleGroupModeCursorMovement(EasyChatApp *easyChatApp);
static BOOL EasyChat_HandleABCModeCursorMovement(EasyChatApp *easyChatApp);
static void ov20_021D1884(UnkStruct_ov20_021D18BC *param0, EasyChatApp *easyChatApp);
static int EasyChat_Main_SelectWord(EasyChatApp *easyChatApp, int *param1);
static int EasyChat_HandleSelectWordInput(UnkStruct_ov20_021D18BC *param0, u16 param1);
static int ov20_021D1B48(UnkStruct_ov20_021D18BC *param0);
static int ov20_021D1B70(UnkStruct_ov20_021D18BC *param0);
static BOOL ov20_021D1BB0(EasyChatApp *easyChatApp);
static void EasyChat_SetTaskFunc(EasyChatApp *easyChatApp, EasyChatTaskFunc param1);
static void ov20_021D1C5C(EasyChatApp *easyChatApp, int *param1);
static void ov20_021D1C90(EasyChatApp *easyChatApp, int *param1);
static void ov20_021D1DBC(EasyChatApp *easyChatApp, int *param1);
static BOOL ov20_021D1E70(EasyChatApp *easyChatApp);
static BOOL EasyChat_IsEntryComplete(EasyChatApp *easyChatApp);
static void ov20_021D1ED4(UnkStruct_ov20_021D1F34 *param0, int param1, int param2);
static int ov20_021D1EDC(UnkStruct_ov20_021D1F34 *param0, u16 param1);
static void ov20_021D1F38(EasyChatApp *easyChatApp, int *param1);

BOOL EasyChat_Init(ApplicationManager *appMan, int *state);

BOOL EasyChat_Main(ApplicationManager *appMan, int *state);

void EasyChat_TouchButtonCallback(u32 buttonIndex, enum TouchScreenButtonState buttonState, void *data);

BOOL EasyChat_Exit(ApplicationManager *appMan, int *state);

EasyChatApp *EasyChatApp_New(ApplicationManager *appMan);

void ov20_021D0F64(UnkStruct_ov20_021D0F64 *param0, EasyChatSentence *param1);

void ov20_021D0F88(UnkStruct_ov20_021D0F64 *param0, EasyChatSentence *param1);

void ov20_021D0FCC(UnkStruct_ov20_021D0F64 *param0, EasyChatSentence *param1);

void EasyChat_FreeAppData(EasyChatApp *easyChatApp, ApplicationManager *appMan);

void EasyChat_SetMainFunc(EasyChatApp *easyChatApp, EasyChatMainFunc func);

int EasyChat_Main_Initial(EasyChatApp *easyChatApp, int *param1);

int EasyChat_Main_OneWord(EasyChatApp *easyChatApp, int *param1);

int EasyChat_Main_TwoWords(EasyChatApp *easyChatApp, int *param1);

int EasyChat_Main_Sentence(EasyChatApp *easyChatApp, int *param1);

int ov20_021D1468(EasyChatApp *easyChatApp, int *param1);

int EasyChat_Main_SelectCategory(EasyChatApp *easyChatApp, int *param1);

BOOL ov20_021D16E8(EasyChatApp *easyChatApp);

BOOL EasyChat_HandleCategoryCursorMovement(EasyChatApp *easyChatApp)
{
    static BOOL (*const funcs[])(EasyChatApp *easyChatApp) = {
        [GROUP_MODE] = EasyChat_HandleGroupModeCursorMovement,
        [ABC_MODE] = EasyChat_HandleABCModeCursorMovement,
    };

    return funcs[easyChatApp->mode](easyChatApp);
}

BOOL EasyChat_HandleGroupModeCursorMovement(EasyChatApp *easyChatApp)
{
    static const struct {
        u8 up;
        u8 down;
        u8 left;
        u8 right;
    } adjacentGroups[] = {
        [GROUP_POKEMON] = { .up = EASY_CHAT_CANCEL, .down = GROUP_MOVE_2, .left = GROUP_MOVE, .right = GROUP_POKEMON_2 },
        [GROUP_POKEMON_2] = { .up = EASY_CHAT_CANCEL, .down = GROUP_STATUS, .left = GROUP_POKEMON, .right = GROUP_MOVE },
        [GROUP_MOVE] = { .up = EASY_CHAT_CANCEL, .down = GROUP_TRAINER, .left = GROUP_POKEMON_2, .right = GROUP_POKEMON },
        [GROUP_MOVE_2] = { .up = GROUP_POKEMON, .down = GROUP_PEOPLE, .left = GROUP_TRAINER, .right = GROUP_STATUS },
        [GROUP_STATUS] = { .up = GROUP_POKEMON_2, .down = GROUP_GREETINGS, .left = GROUP_MOVE_2, .right = GROUP_TRAINER },
        [GROUP_TRAINER] = { .up = GROUP_MOVE, .down = GROUP_LIFESTYLE, .left = GROUP_STATUS, .right = GROUP_MOVE_2 },
        [GROUP_PEOPLE] = { .up = GROUP_MOVE_2, .down = GROUP_FEELINGS, .left = GROUP_LIFESTYLE, .right = GROUP_GREETINGS },
        [GROUP_GREETINGS] = { .up = GROUP_STATUS, .down = GROUP_TOUGH_WORDS, .left = GROUP_PEOPLE, .right = GROUP_LIFESTYLE },
        [GROUP_LIFESTYLE] = { .up = GROUP_TRAINER, .down = GROUP_UNION, .left = GROUP_GREETINGS, .right = GROUP_PEOPLE },
        [GROUP_FEELINGS] = { .up = GROUP_PEOPLE, .down = EASY_CHAT_CANCEL, .left = GROUP_UNION, .right = GROUP_TOUGH_WORDS },
        [GROUP_TOUGH_WORDS] = { .up = GROUP_GREETINGS, .down = EASY_CHAT_CANCEL, .left = GROUP_FEELINGS, .right = GROUP_UNION },
        [GROUP_UNION] = { .up = GROUP_LIFESTYLE, .down = EASY_CHAT_CANCEL, .left = GROUP_TOUGH_WORDS, .right = GROUP_FEELINGS },
        [GROUP_MODE_CANCEL_INDEX] = { .up = GROUP_FEELINGS, .down = GROUP_POKEMON, .left = EASY_CHAT_CANCEL, .right = EASY_CHAT_CANCEL },
    };
    u32 cursorPos = easyChatApp->categoryCursorPos;

    // useless because the index is hardcoded below for this case anyway
    if (cursorPos == EASY_CHAT_CANCEL) {
        cursorPos = GROUP_MODE_CANCEL_INDEX;
    }

    if (easyChatApp->categoryCursorPos != EASY_CHAT_CANCEL) {
        easyChatApp->prevCategoryCursorPos = easyChatApp->categoryCursorPos;

        if (EC_JOY_REPEAT(PAD_KEY_UP)) {
            easyChatApp->categoryCursorPos = adjacentGroups[cursorPos].up;
            return TRUE;
        }

        if (EC_JOY_REPEAT(PAD_KEY_DOWN)) {
            easyChatApp->categoryCursorPos = adjacentGroups[cursorPos].down;
            return TRUE;
        }

        if (EC_JOY_REPEAT(PAD_KEY_LEFT)) {
            easyChatApp->categoryCursorPos = adjacentGroups[cursorPos].left;
            return TRUE;
        }

        if (EC_JOY_REPEAT(PAD_KEY_RIGHT)) {
            easyChatApp->categoryCursorPos = adjacentGroups[cursorPos].right;
            return TRUE;
        }
    } else {
        if (EC_JOY_REPEAT(PAD_KEY_UP)) {
            easyChatApp->categoryCursorPos = adjacentGroups[GROUP_MODE_CANCEL_INDEX].up + (easyChatApp->prevCategoryCursorPos % 3);
            return TRUE;
        }

        if (EC_JOY_REPEAT(PAD_KEY_DOWN)) {
            easyChatApp->categoryCursorPos = adjacentGroups[GROUP_MODE_CANCEL_INDEX].down + (easyChatApp->prevCategoryCursorPos % 3);
            return TRUE;
        }
    }

    return FALSE;
}

BOOL EasyChat_HandleABCModeCursorMovement(EasyChatApp *easyChatApp);

void ov20_021D1884(UnkStruct_ov20_021D18BC *param0, EasyChatApp *easyChatApp);

u32 ov20_021D18BC(const UnkStruct_ov20_021D18BC *param0);

u32 ov20_021D18C8(const UnkStruct_ov20_021D18BC *param0);

int ov20_021D18D8(const UnkStruct_ov20_021D18BC *param0);

int ov20_021D18DC(const UnkStruct_ov20_021D18BC *param0);

int ov20_021D18E0(const UnkStruct_ov20_021D18BC *param0);

int EasyChat_Main_SelectWord(EasyChatApp *easyChatApp, int *param1);

int EasyChat_HandleSelectWordInput(UnkStruct_ov20_021D18BC *param0, u16 pressedKeysRepeatable);

int ov20_021D1B48(UnkStruct_ov20_021D18BC *param0);

int ov20_021D1B70(UnkStruct_ov20_021D18BC *param0);

BOOL ov20_021D1BB0(EasyChatApp *easyChatApp);

int ov20_021D1C18(EasyChatApp *easyChatApp, int *param1);

void EasyChat_SetTaskFunc(EasyChatApp *easyChatApp, EasyChatTaskFunc func);

void EasyChat_ClearTaskFunc(EasyChatApp *easyChatApp);

void ov20_021D1C5C(EasyChatApp *easyChatApp, int *param1);

void ov20_021D1C90(EasyChatApp *easyChatApp, int *param1);

void ov20_021D1DBC(EasyChatApp *easyChatApp, int *param1);

BOOL ov20_021D1E70(EasyChatApp *easyChatApp);

BOOL EasyChat_IsEntryComplete(EasyChatApp *easyChatApp);

void ov20_021D1ED4(UnkStruct_ov20_021D1F34 *param0, int param1, int param2);

int ov20_021D1EDC(UnkStruct_ov20_021D1F34 *param0, u16 param1);

u32 ov20_021D1F34(const UnkStruct_ov20_021D1F34 *param0);

void ov20_021D1F38(EasyChatApp *easyChatApp, int *param1);

u32 EasyChat_GetType(const EasyChatApp *easyChatApp);

u32 EasyChat_GetInstructionBankEntry(const EasyChatApp *easyChatApp);

u32 EasyChat_GetMode(const EasyChatApp *easyChatApp);

u32 ov20_021D1F9C(const EasyChatApp *easyChatApp);

u16 EasyChat_GetWordAtSlot(const EasyChatApp *easyChatApp, int slot);

String *ov20_021D1FC0(const EasyChatApp *easyChatApp, u32 param1);

u32 EasyChat_GetCurrentWordSlot(const EasyChatApp *easyChatApp);

u32 ov20_021D1FD4(const EasyChatApp *easyChatApp);

u32 EasyChat_GetCategoryCursorPos(const EasyChatApp *easyChatApp);

u32 ov20_021D1FE4(const EasyChatApp *easyChatApp);

void ov20_021D2008(const EasyChatApp *easyChatApp, u32 param1, String *param2);

u32 ov20_021D2034(const EasyChatApp *easyChatApp);

int ov20_021D2040(const EasyChatApp *easyChatApp);

BOOL ov20_021D204C(const EasyChatApp *easyChatApp);

BOOL ov20_021D2060(const EasyChatApp *easyChatApp);

int EasyChat_GetFrame(const EasyChatApp *easyChatApp);

u32 ov20_021D208C(const EasyChatApp *easyChatApp);
