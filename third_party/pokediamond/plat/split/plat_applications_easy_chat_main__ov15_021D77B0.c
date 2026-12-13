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

void ov20_021D0F64(UnkStruct_ov20_021D0F64 *param0, EasyChatSentence *param1);

void ov20_021D0F88(UnkStruct_ov20_021D0F64 *param0, EasyChatSentence *param1);

void ov20_021D0FCC(UnkStruct_ov20_021D0F64 *param0, EasyChatSentence *param1);

void EasyChat_FreeAppData(EasyChatApp *easyChatApp, ApplicationManager *appMan);

void EasyChat_SetMainFunc(EasyChatApp *easyChatApp, EasyChatMainFunc func);

int EasyChat_Main_Initial(EasyChatApp *easyChatApp, int *param1);

int EasyChat_Main_OneWord(EasyChatApp *easyChatApp, int *param1)
{
    switch (*param1) {
    case 0:
        if (easyChatApp->touchedButtonIndex == TOUCH_BUTTON_GROUP_MODE && easyChatApp->mode != GROUP_MODE
            || easyChatApp->touchedButtonIndex == TOUCH_BUTTON_ABC_MODE && easyChatApp->mode != ABC_MODE
            || EC_JOY_NEW(PAD_BUTTON_SELECT)) {
            EasyChat_SetTaskFunc(easyChatApp, ov20_021D1F38);
            break;
        }

        if (EC_JOY_NEW(PAD_KEY_DOWN | PAD_BUTTON_START)) {
            Sound_PlayEffect(SE_CONFIRM_sseq_3);
            easyChatApp->unk_4C = 0;
            ov20_021D21A0(easyChatApp->unk_14, EASY_CHAT_SYSTASK_04);
            *param1 = 1;
            break;
        }

        if (EC_JOY_NEW(PAD_BUTTON_B)) {
            Sound_PlayEffect(SE_CONFIRM_sseq_3);
            EasyChat_SetTaskFunc(easyChatApp, ov20_021D1DBC);
            break;
        }

        if (EC_JOY_NEW(PAD_BUTTON_A)) {
            Sound_PlayEffect(SE_CONFIRM_sseq_3);
            easyChatApp->categoryCursorPos = 0;
            ov20_021D21A0(easyChatApp->unk_14, EASY_CHAT_SYSTASK_06);
            *param1 = 2;
            break;
        }
        break;
    case 1:
        if (ov20_021D21F8(easyChatApp->unk_14)) {
            EasyChat_SetMainFunc(easyChatApp, ov20_021D1468);
        }
        break;
    case 2:
        if (ov20_021D21F8(easyChatApp->unk_14)) {
            EasyChat_SetMainFunc(easyChatApp, EasyChat_Main_SelectCategory);
        }
        break;
    }

    return 0;
}

int EasyChat_Main_TwoWords(EasyChatApp *easyChatApp, int *param1)
{
    switch (*param1) {
    case 0:
        if (easyChatApp->touchedButtonIndex == TOUCH_BUTTON_GROUP_MODE && easyChatApp->mode != GROUP_MODE
            || easyChatApp->touchedButtonIndex == TOUCH_BUTTON_ABC_MODE && easyChatApp->mode != ABC_MODE
            || EC_JOY_NEW(PAD_BUTTON_SELECT)) {
            EasyChat_SetTaskFunc(easyChatApp, ov20_021D1F38);
            break;
        }

        if (EC_JOY_NEW(PAD_KEY_DOWN | PAD_BUTTON_START)) {
            Sound_PlayEffect(SE_CONFIRM_sseq_3);
            easyChatApp->unk_4C = 0;
            ov20_021D21A0(easyChatApp->unk_14, EASY_CHAT_SYSTASK_04);
            *param1 = 1;
            break;
        }

        if (EC_JOY_NEW(PAD_KEY_LEFT)) {
            if (easyChatApp->currentWordSlot != 0) {
                Sound_PlayEffect(SE_CONFIRM_sseq_3);
                easyChatApp->currentWordSlot = 0;
                ov20_021D21A0(easyChatApp->unk_14, EASY_CHAT_SYSTASK_12);
            }
            break;
        }

        if (EC_JOY_NEW(PAD_KEY_RIGHT)) {
            if (easyChatApp->currentWordSlot == 0) {
                Sound_PlayEffect(SE_CONFIRM_sseq_3);
                easyChatApp->currentWordSlot = 1;
                ov20_021D21A0(easyChatApp->unk_14, EASY_CHAT_SYSTASK_12);
            }
            break;
        }

        if (EC_JOY_NEW(PAD_BUTTON_B)) {
            Sound_PlayEffect(SE_CONFIRM_sseq_3);
            EasyChat_SetTaskFunc(easyChatApp, ov20_021D1DBC);
            break;
        }

        if (EC_JOY_NEW(PAD_BUTTON_A)) {
            Sound_PlayEffect(SE_CONFIRM_sseq_3);
            easyChatApp->categoryCursorPos = 0;
            ov20_021D21A0(easyChatApp->unk_14, EASY_CHAT_SYSTASK_06);
            *param1 = 2;
            break;
        }
        break;
    case 1:
        if (ov20_021D21F8(easyChatApp->unk_14)) {
            EasyChat_SetMainFunc(easyChatApp, ov20_021D1468);
        }
        break;
    case 2:
        if (ov20_021D21F8(easyChatApp->unk_14)) {
            EasyChat_SetMainFunc(easyChatApp, EasyChat_Main_SelectCategory);
        }
        break;
    }

    return 0;
}

int EasyChat_Main_Sentence(EasyChatApp *easyChatApp, int *param1)
{
    switch (*param1) {
    case 0:
        easyChatApp->unk_64 = ov20_021D2DF4(easyChatApp->unk_14);
        *param1 = 1;
    case 1:
        if (easyChatApp->touchedButtonIndex == TOUCH_BUTTON_GROUP_MODE && easyChatApp->mode != GROUP_MODE
            || easyChatApp->touchedButtonIndex == TOUCH_BUTTON_ABC_MODE && easyChatApp->mode != ABC_MODE
            || EC_JOY_NEW(PAD_BUTTON_SELECT)) {
            EasyChat_SetTaskFunc(easyChatApp, ov20_021D1F38);
            break;
        }

        if (EC_JOY_NEW(PAD_KEY_UP)) {
            if ((easyChatApp->unk_64) && (easyChatApp->currentWordSlot != 0)) {
                Sound_PlayEffect(SE_CONFIRM_sseq_3);
                easyChatApp->currentWordSlot--;
                ov20_021D21A0(easyChatApp->unk_14, EASY_CHAT_SYSTASK_12);
            }
            break;
        }

        if (EC_JOY_NEW(PAD_KEY_DOWN)) {
            Sound_PlayEffect(SE_CONFIRM_sseq_3);

            if ((easyChatApp->unk_64) && (easyChatApp->currentWordSlot < (easyChatApp->unk_64 - 1))) {
                easyChatApp->currentWordSlot++;
                ov20_021D21A0(easyChatApp->unk_14, EASY_CHAT_SYSTASK_12);
            } else {
                easyChatApp->unk_4C = 0;
                ov20_021D21A0(easyChatApp->unk_14, EASY_CHAT_SYSTASK_04);
                *param1 = 3;
                break;
            }
        }

        if (EC_JOY_NEW(PAD_BUTTON_START) || (EC_JOY_NEW(PAD_BUTTON_A) && (easyChatApp->unk_64 == 0))) {
            Sound_PlayEffect(SE_CONFIRM_sseq_3);
            easyChatApp->unk_4C = 0;
            ov20_021D21A0(easyChatApp->unk_14, EASY_CHAT_SYSTASK_04);
            *param1 = 3;
            break;
        }

        if (EC_JOY_REPEAT(PAD_KEY_LEFT)) {
            Sound_PlayEffect(SE_CONFIRM_sseq_3);
            easyChatApp->currentWordSlot = 0;
            ov20_021D0FCC(&easyChatApp->unk_60, &easyChatApp->sentence);
            ov20_021D21A0(easyChatApp->unk_14, EASY_CHAT_SYSTASK_03);
            *param1 = 2;
            break;
        }

        if (EC_JOY_REPEAT(PAD_KEY_RIGHT)) {
            Sound_PlayEffect(SE_CONFIRM_sseq_3);
            easyChatApp->currentWordSlot = 0;
            ov20_021D0F88(&easyChatApp->unk_60, &easyChatApp->sentence);
            ov20_021D21A0(easyChatApp->unk_14, EASY_CHAT_SYSTASK_03);
            *param1 = 2;
            break;
        }

        if (EC_JOY_NEW(PAD_BUTTON_B)) {
            Sound_PlayEffect(SE_CONFIRM_sseq_3);
            EasyChat_SetTaskFunc(easyChatApp, ov20_021D1DBC);
            break;
        }

        if (EC_JOY_NEW(PAD_BUTTON_A)) {
            Sound_PlayEffect(SE_CONFIRM_sseq_3);
            easyChatApp->categoryCursorPos = 0;
            ov20_021D21A0(easyChatApp->unk_14, EASY_CHAT_SYSTASK_06);
            *param1 = 4;
            break;
        }
        break;
    case 2:
        if (ov20_021D2210(easyChatApp->unk_14, 3)) {
            *param1 = 0;
        }
        break;
    case 3:
        if (ov20_021D21F8(easyChatApp->unk_14)) {
            EasyChat_SetMainFunc(easyChatApp, ov20_021D1468);
        }
        break;
    case 4:
        if (ov20_021D21F8(easyChatApp->unk_14)) {
            EasyChat_SetMainFunc(easyChatApp, EasyChat_Main_SelectCategory);
        }
        break;
    }

    return 0;
}

int ov20_021D1468(EasyChatApp *easyChatApp, int *param1)
{
    switch (*param1) {
    case 0:
        if (ov20_021D21F8(easyChatApp->unk_14)) {
            if (easyChatApp->touchedButtonIndex == TOUCH_BUTTON_GROUP_MODE && easyChatApp->mode != GROUP_MODE
                || easyChatApp->touchedButtonIndex == TOUCH_BUTTON_ABC_MODE && easyChatApp->mode != ABC_MODE
                || EC_JOY_NEW(PAD_BUTTON_SELECT)) {
                EasyChat_SetTaskFunc(easyChatApp, ov20_021D1F38);
                break;
            }

            if (EC_JOY_NEW(PAD_KEY_LEFT | PAD_KEY_RIGHT)) {
                Sound_PlayEffect(SE_CONFIRM_sseq_3);
                easyChatApp->unk_4C ^= 1;
                ov20_021D21A0(easyChatApp->unk_14, EASY_CHAT_SYSTASK_13);
                break;
            }

            if (EC_JOY_NEW(PAD_BUTTON_START)) {
                Sound_PlayEffect(SE_CONFIRM_sseq_3);
                easyChatApp->unk_4C = 0;
                ov20_021D21A0(easyChatApp->unk_14, EASY_CHAT_SYSTASK_13);
                break;
            }

            if (EC_JOY_NEW(PAD_KEY_UP)) {
                Sound_PlayEffect(SE_CONFIRM_sseq_3);
                ov20_021D21A0(easyChatApp->unk_14, EASY_CHAT_SYSTASK_05);
                *param1 = 5;
                break;
            }

            if (EC_JOY_NEW(PAD_BUTTON_A)) {
                Sound_PlayEffect(SE_CONFIRM_sseq_3);

                if (easyChatApp->unk_4C == 0) {
                    *param1 = 1;
                    break;
                } else {
                    *param1 = 2;
                    break;
                }
            }

            if (EC_JOY_NEW(PAD_BUTTON_B)) {
                Sound_PlayEffect(SE_CONFIRM_sseq_3);
                *param1 = 2;
                break;
            }
        }
        break;
    case 1:
        *param1 = 3;
        EasyChat_SetTaskFunc(easyChatApp, ov20_021D1C90);
        break;
    case 2:
        *param1 = 4;
        EasyChat_SetTaskFunc(easyChatApp, ov20_021D1DBC);
        break;
    case 3:
    case 4:
        *param1 = 0;
        break;
    case 5:
        if (ov20_021D21F8(easyChatApp->unk_14)) {
            EasyChat_SetMainFunc(easyChatApp, EasyChat_Main_Initial);
        }
        break;
    }

    return 0;
}

int EasyChat_Main_SelectCategory(EasyChatApp *easyChatApp, int *param1)
{
    switch (*param1) {
    case 0:
        if (ov20_021D2210(easyChatApp->unk_14, 15) == 0) {
            break;
        }

        if (easyChatApp->touchedButtonIndex == TOUCH_BUTTON_GROUP_MODE && easyChatApp->mode != GROUP_MODE
            || easyChatApp->touchedButtonIndex == TOUCH_BUTTON_ABC_MODE && easyChatApp->mode != ABC_MODE
            || EC_JOY_NEW(PAD_BUTTON_SELECT)) {
            Sound_PlayEffect(SEQ_SE_DP_BUTTON9_sseq);
            easyChatApp->mode ^= 1;
            easyChatApp->categoryCursorPos = 0;
            ov20_021D21A0(easyChatApp->unk_14, EASY_CHAT_SYSTASK_24);
            *param1 = 2;
            break;
        }

        if (EC_JOY_NEW(PAD_BUTTON_B)) {
            Sound_PlayEffect(SE_CONFIRM_sseq_3);
            ov20_021D21A0(easyChatApp->unk_14, EASY_CHAT_SYSTASK_07);
            easyChatApp->nextMainFunc = EasyChat_Main_Initial;
            *param1 = 1;
            break;
        }

        if (EC_JOY_NEW(PAD_BUTTON_A)) {
            if (easyChatApp->categoryCursorPos == EASY_CHAT_CANCEL) {
                Sound_PlayEffect(SE_CONFIRM_sseq_3);
                ov20_021D21A0(easyChatApp->unk_14, EASY_CHAT_SYSTASK_07);
                easyChatApp->nextMainFunc = EasyChat_Main_Initial;
                *param1 = 1;
            } else if (ov20_021D16E8(easyChatApp)) {
                Sound_PlayEffect(SE_CONFIRM_sseq_3);
                ov20_021D1884(&easyChatApp->unk_54, easyChatApp);
                easyChatApp->nextMainFunc = EasyChat_Main_SelectWord;
                ov20_021D21A0(easyChatApp->unk_14, EASY_CHAT_SYSTASK_08);
                *param1 = 1;
            } else {
                Sound_PlayEffect(SEQ_SE_DP_CUSTOM06_sseq);
            }
            break;
        }

        if (EasyChat_HandleCategoryCursorMovement(easyChatApp)) {
            Sound_PlayEffect(SE_CONFIRM_sseq_3);
            ov20_021D21A0(easyChatApp->unk_14, EASY_CHAT_SYSTASK_14);
            break;
        }
        break;
    case 1:
        if (ov20_021D21F8(easyChatApp->unk_14)) {
            EasyChat_SetMainFunc(easyChatApp, easyChatApp->nextMainFunc);
        }
        break;
    case 2:
        if (ov20_021D2210(easyChatApp->unk_14, 24)) {
            *param1 = 0;
        }
        break;
    }

    return 0;
}

BOOL ov20_021D16E8(EasyChatApp *easyChatApp)
{
    if (easyChatApp->mode == GROUP_MODE) {
        return EasyChatWordList_GetGroupWordCount(easyChatApp->unk_18, easyChatApp->categoryCursorPos) != 0;
    } else {
        return EasyChatWordList_GetLetterWordCount(easyChatApp->unk_18, easyChatApp->categoryCursorPos) != 0;
    }
}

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
