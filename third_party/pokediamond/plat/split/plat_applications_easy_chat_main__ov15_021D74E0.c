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
#include "dpcall/MailMsg_GetMsgNo.h"

enum EasyChatTouchButton {
    TOUCH_BUTTON_GROUP_MODE = 0,
    TOUCH_BUTTON_ABC_MODE,
    TOUCH_BUTTON_PAGE_UP,
    TOUCH_BUTTON_PAGE_DOWN,
    TOUCH_BUTTON_NONE,
};

#define EC_JOY_NEW(buttons)    (easyChatApp->pressedKeys & (buttons))
#define EC_JOY_REPEAT(buttons) (easyChatApp->pressedKeysRepeatable & (buttons))

EasyChatApp *EasyChatApp_New(ApplicationManager *appMan);
void ov20_021D0F64(UnkStruct_ov20_021D0F64 *param0, EasyChatSentence *param1);
void EasyChat_FreeAppData(EasyChatApp *easyChatApp, ApplicationManager *appMan);
int EasyChat_Main_Initial(EasyChatApp *easyChatApp, int *param1);
int EasyChat_Main_OneWord(EasyChatApp *easyChatApp, int *param1);
int EasyChat_Main_TwoWords(EasyChatApp *easyChatApp, int *param1);
int EasyChat_Main_Sentence(EasyChatApp *easyChatApp, int *param1);
int ov20_021D1468(EasyChatApp *easyChatApp, int *param1);
int EasyChat_Main_SelectCategory(EasyChatApp *easyChatApp, int *param1);
BOOL ov20_021D16E8(EasyChatApp *easyChatApp);
BOOL EasyChat_HandleCategoryCursorMovement(EasyChatApp *easyChatApp);
BOOL EasyChat_HandleGroupModeCursorMovement(EasyChatApp *easyChatApp);
BOOL EasyChat_HandleABCModeCursorMovement(EasyChatApp *easyChatApp);
void ov20_021D1884(UnkStruct_ov20_021D18BC *param0, EasyChatApp *easyChatApp);
int EasyChat_Main_SelectWord(EasyChatApp *easyChatApp, int *param1);
int EasyChat_HandleSelectWordInput(UnkStruct_ov20_021D18BC *param0, u16 param1);
int ov20_021D1B48(UnkStruct_ov20_021D18BC *param0);
int ov20_021D1B70(UnkStruct_ov20_021D18BC *param0);
BOOL ov20_021D1BB0(EasyChatApp *easyChatApp);
void EasyChat_SetTaskFunc(EasyChatApp *easyChatApp, EasyChatTaskFunc param1);
void ov20_021D1C5C(EasyChatApp *easyChatApp, int *param1);
void ov20_021D1C90(EasyChatApp *easyChatApp, int *param1);
void ov20_021D1DBC(EasyChatApp *easyChatApp, int *param1);
BOOL ov20_021D1E70(EasyChatApp *easyChatApp);
BOOL EasyChat_IsEntryComplete(EasyChatApp *easyChatApp);
void ov20_021D1ED4(UnkStruct_ov20_021D1F34 *param0, int param1, int param2);
int ov20_021D1EDC(UnkStruct_ov20_021D1F34 *param0, u16 param1);
void ov20_021D1F38(EasyChatApp *easyChatApp, int *param1);

BOOL EasyChat_Init(ApplicationManager *appMan, int *state)
{
    EasyChatApp *easyChatApp;

    switch (*state) {
    case 0:
        Sound_SetSceneAndPlayBGM(SOUND_SCENE_SUB_62, SEQ_NONE, 0);
        Heap_Create(HEAP_ID_APPLICATION, HEAP_ID_34, 32768);
        Heap_Create(HEAP_ID_APPLICATION, HEAP_ID_35, 163840);
        easyChatApp = EasyChatApp_New(appMan);
        ov20_021D21A0(easyChatApp->unk_14, EASY_CHAT_SYSTASK_00);
        (*state)++;
        break;
    case 1:
        easyChatApp = ApplicationManager_Data(appMan);

        if (ov20_021D21F8(easyChatApp->unk_14)) {
            if (easyChatApp->type == EASY_CHAT_TYPE_SENTENCE) {
                easyChatApp->unk_64 = ov20_021D2DF4(easyChatApp->unk_14);
            } else {
                easyChatApp->unk_64 = 0;
            }

            return 1;
        }

        break;
    }

    return 0;
}

BOOL EasyChat_Main(ApplicationManager *appMan, int *state)
{
    EasyChatApp *easyChatApp = ApplicationManager_Data(appMan);

    easyChatApp->pressedKeys = gSystem.pressedKeys;
    easyChatApp->heldKeysUnused = gSystem.heldKeys;
    easyChatApp->pressedKeysRepeatable = gSystem.pressedKeysRepeatable;

    TouchScreenActions_HandleAction(easyChatApp->buttonAction);

    if (easyChatApp->taskFunc != NULL) {
        easyChatApp->taskFunc(easyChatApp, &easyChatApp->taskFuncState);
        return FALSE;
    } else {
        return easyChatApp->mainFunc(easyChatApp, &easyChatApp->state);
    }
}

void EasyChat_TouchButtonCallback(u32 buttonIndex, enum TouchScreenButtonState buttonState, void *data)
{
    EasyChatApp *easyChatApp = data;

    switch (buttonState) {
    case TOUCH_BUTTON_PRESSED:
        easyChatApp->touchedButtonIndex = buttonIndex;

        switch (buttonIndex) {
        case TOUCH_BUTTON_PAGE_UP:
            ov20_021D21A0(easyChatApp->unk_14, EASY_CHAT_SYSTASK_25);
            break;
        case TOUCH_BUTTON_PAGE_DOWN:
            ov20_021D21A0(easyChatApp->unk_14, EASY_CHAT_SYSTASK_26);
            break;
        }

        break;
    case TOUCH_BUTTON_RELEASED:
    case TOUCH_BUTTON_HELD_OUT_OF_BOUNDS:
        switch (buttonIndex) {
        case TOUCH_BUTTON_PAGE_UP:
            ov20_021D21A0(easyChatApp->unk_14, EASY_CHAT_SYSTASK_27);
            break;
        case TOUCH_BUTTON_PAGE_DOWN:
            ov20_021D21A0(easyChatApp->unk_14, EASY_CHAT_SYSTASK_28);
            break;
        }

        easyChatApp->touchedButtonIndex = TOUCH_BUTTON_NONE;
        break;
    case TOUCH_BUTTON_HELD:
        if (buttonIndex == TOUCH_BUTTON_PAGE_UP || buttonIndex == TOUCH_BUTTON_PAGE_DOWN) {
            easyChatApp->touchedButtonIndex = buttonIndex;
        }
        break;
    default:
        easyChatApp->touchedButtonIndex = TOUCH_BUTTON_NONE;
        break;
    }
}

BOOL EasyChat_Exit(ApplicationManager *appMan, int *state)
{
    EasyChat_FreeAppData(ApplicationManager_Data(appMan), appMan);

    Heap_Destroy(HEAP_ID_34);
    Heap_Destroy(HEAP_ID_35);

    return TRUE;
}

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

BOOL EasyChat_HandleCategoryCursorMovement(EasyChatApp *easyChatApp);

BOOL EasyChat_HandleGroupModeCursorMovement(EasyChatApp *easyChatApp);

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
