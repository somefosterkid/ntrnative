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

BOOL EasyChat_Init(ApplicationManager *appMan, int *state);

BOOL EasyChat_Main(ApplicationManager *appMan, int *state);

void EasyChat_TouchButtonCallback(u32 buttonIndex, enum TouchScreenButtonState buttonState, void *data);

BOOL EasyChat_Exit(ApplicationManager *appMan, int *state);

EasyChatApp *EasyChatApp_New(ApplicationManager *appMan);

void ov20_021D0F64(UnkStruct_ov20_021D0F64 *param0, EasyChatSentence *param1)
{
    param0->unk_00 = EasyChatSentence_GetType(param1);
    param0->unk_03 = EasyChatSentence_GetBankEntryCountForType(param0->unk_00);
    param0->unk_02 = MailMsg_GetMsgNo(param1);
}

void ov20_021D0F88(UnkStruct_ov20_021D0F64 *param0, EasyChatSentence *param1)
{
    param0->unk_02++;

    if (param0->unk_02 >= param0->unk_03) {
        param0->unk_02 = 0;
        param0->unk_00++;

        if (param0->unk_00 >= 5) {
            param0->unk_00 = 0;
        }

        param0->unk_03 = EasyChatSentence_GetBankEntryCountForType(param0->unk_00);
    }

    EasyChatSentence_SetTypeAndID(param1, param0->unk_00, param0->unk_02);
}

void ov20_021D0FCC(UnkStruct_ov20_021D0F64 *param0, EasyChatSentence *param1)
{
    param0->unk_02--;

    if (param0->unk_02 < 0) {
        param0->unk_00--;

        if (param0->unk_00 < 0) {
            param0->unk_00 = (5 - 1);
        }

        param0->unk_03 = EasyChatSentence_GetBankEntryCountForType(param0->unk_00);
        param0->unk_02 = (param0->unk_03 - 1);
    }

    EasyChatSentence_SetTypeAndID(param1, param0->unk_00, param0->unk_02);
}

void EasyChat_FreeAppData(EasyChatApp *easyChatApp, ApplicationManager *appMan)
{
    TouchScreenActions_Free(easyChatApp->buttonAction);
    ov20_021D2128(easyChatApp->unk_14);
    EasyChatWordList_Free(easyChatApp->unk_18);
    ApplicationManager_FreeData(appMan);
}

void EasyChat_SetMainFunc(EasyChatApp *easyChatApp, EasyChatMainFunc func)
{
    easyChatApp->mainFunc = func;
    easyChatApp->state = 0;
}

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
