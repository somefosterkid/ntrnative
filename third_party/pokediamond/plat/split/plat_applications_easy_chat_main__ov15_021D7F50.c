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

int EasyChat_Main_OneWord(EasyChatApp *easyChatApp, int *param1);

int EasyChat_Main_TwoWords(EasyChatApp *easyChatApp, int *param1);

int EasyChat_Main_Sentence(EasyChatApp *easyChatApp, int *param1);

int ov20_021D1468(EasyChatApp *easyChatApp, int *param1);

int EasyChat_Main_SelectCategory(EasyChatApp *easyChatApp, int *param1);

BOOL ov20_021D16E8(EasyChatApp *easyChatApp);

BOOL EasyChat_HandleCategoryCursorMovement(EasyChatApp *easyChatApp);

BOOL EasyChat_HandleGroupModeCursorMovement(EasyChatApp *easyChatApp);

BOOL EasyChat_HandleABCModeCursorMovement(EasyChatApp *easyChatApp)
{
    if (easyChatApp->categoryCursorPos != EASY_CHAT_CANCEL) {
        int cursorPos = EASY_CHAT_NOTHING_CHOSEN;

        if (EC_JOY_REPEAT(PAD_KEY_UP)) {
            cursorPos = EasyChatABCMode_GetCharAbove(easyChatApp->categoryCursorPos);
        } else if (EC_JOY_REPEAT(PAD_KEY_DOWN)) {
            cursorPos = EasyChatABCMode_GetCharBelow(easyChatApp->categoryCursorPos);
        } else if (EC_JOY_REPEAT(PAD_KEY_RIGHT)) {
            cursorPos = EasyChatABCMode_GetCharToRight(easyChatApp->categoryCursorPos);
        } else if (EC_JOY_REPEAT(PAD_KEY_LEFT)) {
            cursorPos = EasyChatABCMode_GetCharToLeft(easyChatApp->categoryCursorPos);
        }

        if (cursorPos != EASY_CHAT_NOTHING_CHOSEN) {
            easyChatApp->prevCategoryCursorPos = easyChatApp->categoryCursorPos;
            easyChatApp->categoryCursorPos = cursorPos;
            return TRUE;
        }
    } else {
        if (EC_JOY_REPEAT(PAD_KEY_UP)) {
            easyChatApp->categoryCursorPos = EasyChatABCMode_GetCharAtBottomOfColumn(easyChatApp->prevCategoryCursorPos);
            return TRUE;
        }

        if (EC_JOY_REPEAT(PAD_KEY_DOWN)) {
            easyChatApp->categoryCursorPos = EasyChatABCMode_GetCharAtTopOfColumn(easyChatApp->prevCategoryCursorPos);
            return TRUE;
        }
    }

    return FALSE;
}

void ov20_021D1884(UnkStruct_ov20_021D18BC *param0, EasyChatApp *easyChatApp)
{
    param0->unk_00 = 0;
    param0->unk_06 = 0;
    param0->unk_07 = 0;
    param0->unk_04 = ov20_021D1FE4(easyChatApp);
    param0->unk_08 = 0;

    if (param0->unk_04 > 10) {
        param0->unk_02 = ((param0->unk_04 - 10) / 2) + (param0->unk_04 & 1);
    } else {
        param0->unk_02 = 0;
    }
}

u32 ov20_021D18BC(const UnkStruct_ov20_021D18BC *param0)
{
    return (param0->unk_07 * 2) + param0->unk_06;
}

u32 ov20_021D18C8(const UnkStruct_ov20_021D18BC *param0)
{
    return (param0->unk_00 * 2) + ov20_021D18BC(param0);
}

int ov20_021D18D8(const UnkStruct_ov20_021D18BC *param0)
{
    return param0->unk_08;
}

int ov20_021D18DC(const UnkStruct_ov20_021D18BC *param0)
{
    return param0->unk_00;
}

int ov20_021D18E0(const UnkStruct_ov20_021D18BC *param0)
{
    return param0->unk_02;
}

int EasyChat_Main_SelectWord(EasyChatApp *easyChatApp, int *param1)
{
    switch (*param1) {
    case 0:
        if (easyChatApp->touchedButtonIndex == TOUCH_BUTTON_GROUP_MODE && easyChatApp->mode != GROUP_MODE
            || easyChatApp->touchedButtonIndex == TOUCH_BUTTON_ABC_MODE && easyChatApp->mode != ABC_MODE
            || EC_JOY_NEW(PAD_BUTTON_SELECT)) {
            Sound_PlayEffect(SEQ_SE_DP_BUTTON9_sseq);
            easyChatApp->categoryCursorPos = 0;
            easyChatApp->mode ^= 1;
            ov20_021D21A0(easyChatApp->unk_14, EASY_CHAT_SYSTASK_09);
            easyChatApp->nextMainFunc = EasyChat_Main_SelectCategory;
            *param1 = 3;
            break;
        }

        int v0;

        if (easyChatApp->touchedButtonIndex == TOUCH_BUTTON_PAGE_UP) {
            v0 = ov20_021D1B48(&easyChatApp->unk_54);
        } else if (easyChatApp->touchedButtonIndex == TOUCH_BUTTON_PAGE_DOWN) {
            v0 = ov20_021D1B70(&easyChatApp->unk_54);
        } else {
            v0 = EasyChat_HandleSelectWordInput(&easyChatApp->unk_54, easyChatApp->pressedKeysRepeatable);
        }

        switch (v0) {
        case 1:
            Sound_PlayEffect(SE_CONFIRM_sseq_3);
            ov20_021D21A0(easyChatApp->unk_14, EASY_CHAT_SYSTASK_15);
            return 0;
        case 2:
            Sound_PlayEffect(SE_CONFIRM_sseq_3);
            ov20_021D21A0(easyChatApp->unk_14, EASY_CHAT_SYSTASK_16);
            *param1 = 1;
            return 0;
        case 3:
            Sound_PlayEffect(SE_CONFIRM_sseq_3);
            ov20_021D21A0(easyChatApp->unk_14, EASY_CHAT_SYSTASK_16);
            *param1 = 2;
            return 0;
        }

        if (EC_JOY_NEW(PAD_BUTTON_B)) {
            Sound_PlayEffect(SE_CONFIRM_sseq_3);
            ov20_021D21A0(easyChatApp->unk_14, EASY_CHAT_SYSTASK_09);
            easyChatApp->nextMainFunc = EasyChat_Main_SelectCategory;
            *param1 = 3;
            break;
        }

        if (EC_JOY_NEW(PAD_BUTTON_A)) {
            Sound_PlayEffect(SE_CONFIRM_sseq_3);
            ov20_021D1BB0(easyChatApp);
            easyChatApp->nextMainFunc = EasyChat_Main_Initial;
            ov20_021D21A0(easyChatApp->unk_14, EASY_CHAT_SYSTASK_10);
            *param1 = 3;
            break;
        }
        break;
    case 1:
        if (ov20_021D2210(easyChatApp->unk_14, EASY_CHAT_SYSTASK_16)) {
            *param1 = 0;
        }
        break;
    case 2:
        if (ov20_021D2210(easyChatApp->unk_14, EASY_CHAT_SYSTASK_16)) {
            ov20_021D21A0(easyChatApp->unk_14, EASY_CHAT_SYSTASK_15);
            *param1 = 0;
        }
        break;
    case 3:
        if (ov20_021D21F8(easyChatApp->unk_14)) {
            EasyChat_SetMainFunc(easyChatApp, easyChatApp->nextMainFunc);
            *param1 = 0;
        }
        break;
    }

    return 0;
}

int EasyChat_HandleSelectWordInput(UnkStruct_ov20_021D18BC *param0, u16 pressedKeysRepeatable)
{
    if (pressedKeysRepeatable & PAD_KEY_DOWN) {
        if (param0->unk_07 < 4) {
            param0->unk_07++;
            u32 v0 = ov20_021D18C8(param0);

            if (v0 < param0->unk_04) {
                return 1;
            }

            if (v0 == param0->unk_04) {
                if (v0 & 1) {
                    param0->unk_06 = 0;
                    return 1;
                }
            }

            param0->unk_07--;
            return 4;
        } else if (param0->unk_00 < param0->unk_02) {
            param0->unk_08 = 1;
            param0->unk_00++;

            if (ov20_021D18C8(param0) < param0->unk_04) {
                return 2;
            } else {
                param0->unk_06 = 0;
                return 3;
            }
        }

        return 4;
    }

    if (pressedKeysRepeatable & PAD_KEY_UP) {
        if (param0->unk_07) {
            param0->unk_07--;
            return 1;
        } else if (param0->unk_00) {
            param0->unk_08 = -1;
            param0->unk_00--;
            return 2;
        }

        return 4;
    }

    if (pressedKeysRepeatable & (PAD_KEY_LEFT | PAD_KEY_RIGHT)) {
        param0->unk_06 ^= 1;

        if (ov20_021D18C8(param0) < param0->unk_04) {
            return 1;
        }

        param0->unk_06 ^= 1;
        return 4;
    }

    if (pressedKeysRepeatable & PAD_BUTTON_L) {
        return ov20_021D1B48(param0);
    }

    if (pressedKeysRepeatable & PAD_BUTTON_R) {
        return ov20_021D1B70(param0);
    }

    return 0;
}

int ov20_021D1B48(UnkStruct_ov20_021D18BC *param0)
{
    if (param0->unk_00) {
        if (param0->unk_00 >= 5) {
            param0->unk_00 -= 5;
            param0->unk_08 = -5;
        } else {
            param0->unk_08 = -(param0->unk_00);
            param0->unk_00 = 0;
        }

        return 2;
    }

    return 4;
}

int ov20_021D1B70(UnkStruct_ov20_021D18BC *param0)
{
    if (param0->unk_00 < param0->unk_02) {
        if ((param0->unk_00 + 5) <= param0->unk_02) {
            param0->unk_08 = 5;
            param0->unk_00 += 5;
        } else {
            param0->unk_08 = param0->unk_02 - param0->unk_00;
            param0->unk_00 = param0->unk_02;
        }

        if (ov20_021D18C8(param0) < param0->unk_04) {
            return 2;
        } else {
            param0->unk_06 = 0;
            return 3;
        }
    }

    return 4;
}

BOOL ov20_021D1BB0(EasyChatApp *easyChatApp)
{
    u32 v0 = ov20_021D18C8(&easyChatApp->unk_54);
    u16 v1;

    if (easyChatApp->mode == GROUP_MODE) {
        v1 = EasyChatWordList_GetWordByGroupIndex(easyChatApp->unk_18, easyChatApp->categoryCursorPos, v0);
    } else {
        v1 = EasyChatWordList_GetWordByLetterIndex(easyChatApp->unk_18, easyChatApp->categoryCursorPos, v0);
    }

    switch (easyChatApp->type) {
    case EASY_CHAT_TYPE_ONE_WORD:
        easyChatApp->words[0] = v1;
        break;
    case EASY_CHAT_TYPE_TWO_WORDS:
        easyChatApp->words[easyChatApp->currentWordSlot] = v1;
        break;
    case EASY_CHAT_TYPE_SENTENCE:
        EasyChatSentence_SetWord(&easyChatApp->sentence, easyChatApp->currentWordSlot, v1);
        break;
    }

    return EasyChat_IsEntryComplete(easyChatApp);
}

int ov20_021D1C18(EasyChatApp *easyChatApp, int *param1)
{
    switch (*param1) {
    case 0:
        ov20_021D21A0(easyChatApp->unk_14, EASY_CHAT_SYSTASK_01);
        (*param1)++;
        break;
    case 1:
        if (ov20_021D21F8(easyChatApp->unk_14)) {
            return 1;
        }
        break;
    }

    return 0;
}

void EasyChat_SetTaskFunc(EasyChatApp *easyChatApp, EasyChatTaskFunc func)
{
    easyChatApp->taskFunc = func;
    easyChatApp->taskFuncState = 0;
}

void EasyChat_ClearTaskFunc(EasyChatApp *easyChatApp)
{
    easyChatApp->taskFunc = NULL;
}

void ov20_021D1C5C(EasyChatApp *easyChatApp, int *param1)
{
    switch (*param1) {
    case 0:
        ov20_021D21A0(easyChatApp->unk_14, EASY_CHAT_SYSTASK_02);
        (*param1)++;
        break;
    case 1:
        if (ov20_021D21F8(easyChatApp->unk_14)) {
            EasyChat_ClearTaskFunc(easyChatApp);
        }
        break;
    }
}

void ov20_021D1C90(EasyChatApp *easyChatApp, int *param1)
{
    switch (*param1) {
    case 0:
        if (ov20_021D1E70(easyChatApp) || sub_02097568(easyChatApp->args)) {
            if (EasyChat_IsEntryComplete(easyChatApp)) {
                ov20_021D1ED4(&easyChatApp->unk_66, 1, 0);
                ov20_021D21A0(easyChatApp->unk_14, EASY_CHAT_SYSTASK_18);
                *param1 = 1;
            } else {
                ov20_021D21A0(easyChatApp->unk_14, EASY_CHAT_SYSTASK_20);
                *param1 = 2;
            }
        } else {
            EasyChat_SetTaskFunc(easyChatApp, ov20_021D1DBC);
        }
        break;
    case 1:
        if (ov20_021D2210(easyChatApp->unk_14, 21)) {
            switch (ov20_021D1EDC(&(easyChatApp->unk_66), easyChatApp->pressedKeys)) {
            case -3:
                Sound_PlayEffect(SE_CONFIRM_sseq_3);
                ov20_021D21A0(easyChatApp->unk_14, EASY_CHAT_SYSTASK_21);
                break;
            case 1:
            case -2:
                Sound_PlayEffect(SE_CONFIRM_sseq_3);
                ov20_021D21A0(easyChatApp->unk_14, EASY_CHAT_SYSTASK_22);
                *param1 = 3;
                break;
            case 0:
                Sound_PlayEffect(SE_CONFIRM_sseq_3);

                if (easyChatApp->type == EASY_CHAT_TYPE_SENTENCE) {
                    EasyChatSentence_ClearUnusedWords(&easyChatApp->sentence);
                }

                EasyChatArgs_UpdateContent(easyChatApp->args, easyChatApp->words, &easyChatApp->sentence);
                EasyChat_SetMainFunc(easyChatApp, ov20_021D1C18);
                *param1 = 3;
                break;
            }
        }
        break;
    case 2:
        if (EC_JOY_NEW(PAD_BUTTON_A | PAD_BUTTON_B | PAD_PLUS_KEY_MASK)) {
            ov20_021D21A0(easyChatApp->unk_14, EASY_CHAT_SYSTASK_17);
            *param1 = 3;
        }
        break;
    case 3:
        if (ov20_021D21F8(easyChatApp->unk_14)) {
            EasyChat_ClearTaskFunc(easyChatApp);
        }
        break;
    }
}

void ov20_021D1DBC(EasyChatApp *easyChatApp, int *param1)
{
    switch (*param1) {
    case 0:
        ov20_021D1ED4(&easyChatApp->unk_66, 1, 1);
        ov20_021D21A0(easyChatApp->unk_14, EASY_CHAT_SYSTASK_19);
        *param1 = 1;
        break;
    case 1:
        if (ov20_021D2210(easyChatApp->unk_14, 21)) {
            switch (ov20_021D1EDC(&(easyChatApp->unk_66), easyChatApp->pressedKeys)) {
            case -3:
                Sound_PlayEffect(SE_CONFIRM_sseq_3);
                ov20_021D21A0(easyChatApp->unk_14, EASY_CHAT_SYSTASK_21);
                break;
            case 1:
            case -2:
                Sound_PlayEffect(SE_CONFIRM_sseq_3);
                ov20_021D21A0(easyChatApp->unk_14, EASY_CHAT_SYSTASK_22);
                *param1 = 2;
                break;
            case 0:
                Sound_PlayEffect(SE_CONFIRM_sseq_3);
                EasyChat_SetMainFunc(easyChatApp, ov20_021D1C18);
                *param1 = 2;
                break;
            }
        }
        break;
    case 2:
        if (ov20_021D21F8(easyChatApp->unk_14)) {
            EasyChat_ClearTaskFunc(easyChatApp);
        }
        break;
    }
}

BOOL ov20_021D1E70(EasyChatApp *easyChatApp)
{
    return !EasyChatArgs_Compare(easyChatApp->args, easyChatApp->words, &easyChatApp->sentence);
}

BOOL EasyChat_IsEntryComplete(EasyChatApp *easyChatApp)
{
    switch (easyChatApp->type) {
    case EASY_CHAT_TYPE_ONE_WORD:
        return easyChatApp->words[0] != WORD_NONE;
    case EASY_CHAT_TYPE_TWO_WORDS:
        return easyChatApp->words[0] != WORD_NONE && easyChatApp->words[1] != WORD_NONE;
    case EASY_CHAT_TYPE_SENTENCE:
        return EasyChatSentence_IsComplete(&easyChatApp->sentence);
    }

    return FALSE;
}

void ov20_021D1ED4(UnkStruct_ov20_021D1F34 *param0, int param1, int param2)
{
    param0->unk_00 = param2;
    param0->unk_01 = param1;
}

int ov20_021D1EDC(UnkStruct_ov20_021D1F34 *param0, u16 param1)
{
    if (param1 & PAD_KEY_UP) {
        if (param0->unk_00 == 0) {
            return -4;
        } else {
            param0->unk_00--;
            return -3;
        }
    }

    if (param1 & PAD_KEY_DOWN) {
        if (param0->unk_00 == param0->unk_01) {
            return -4;
        } else {
            param0->unk_00++;
            return -3;
        }
    }

    if (param1 & PAD_BUTTON_A) {
        return param0->unk_00;
    }

    if (param1 & PAD_BUTTON_B) {
        return -2;
    }

    return -1;
}

u32 ov20_021D1F34(const UnkStruct_ov20_021D1F34 *param0)
{
    return param0->unk_00;
}

void ov20_021D1F38(EasyChatApp *easyChatApp, int *param1)
{
    switch (*param1) {
    case 0:
        Sound_PlayEffect(SEQ_SE_DP_BUTTON9_sseq);
        easyChatApp->mode ^= 1;
        ov20_021D21A0(easyChatApp->unk_14, EASY_CHAT_SYSTASK_23);
        *param1 = 1;
        break;
    case 1:
        if (ov20_021D21F8(easyChatApp->unk_14)) {
            EasyChat_ClearTaskFunc(easyChatApp);
        }

        break;
    }
}

u32 EasyChat_GetType(const EasyChatApp *easyChatApp)
{
    return easyChatApp->type;
}

u32 EasyChat_GetInstructionBankEntry(const EasyChatApp *easyChatApp)
{
    return EasyChatArgs_GetInstructionBankEntry(easyChatApp->args);
}

u32 EasyChat_GetMode(const EasyChatApp *easyChatApp)
{
    return easyChatApp->mode;
}

u32 ov20_021D1F9C(const EasyChatApp *easyChatApp)
{
    return EasyChatSentence_GetType(&easyChatApp->sentence);
}

u16 EasyChat_GetWordAtSlot(const EasyChatApp *easyChatApp, int slot)
{
    if (easyChatApp->type == EASY_CHAT_TYPE_SENTENCE) {
        return EasyChatSentence_GetWord(&easyChatApp->sentence, slot);
    } else {
        return easyChatApp->words[slot];
    }
}

String *ov20_021D1FC0(const EasyChatApp *easyChatApp, u32 param1)
{
    return EasyChatSentence_GetTemplateString(&easyChatApp->sentence, param1);
}

u32 EasyChat_GetCurrentWordSlot(const EasyChatApp *easyChatApp)
{
    return easyChatApp->currentWordSlot;
}

u32 ov20_021D1FD4(const EasyChatApp *easyChatApp)
{
    return easyChatApp->unk_4C;
}

u32 EasyChat_GetCategoryCursorPos(const EasyChatApp *easyChatApp)
{
    return easyChatApp->categoryCursorPos;
}

u32 ov20_021D1FE4(const EasyChatApp *easyChatApp)
{
    if (easyChatApp->mode == GROUP_MODE) {
        return EasyChatWordList_GetGroupWordCount(easyChatApp->unk_18, easyChatApp->categoryCursorPos);
    } else {
        return EasyChatWordList_GetLetterWordCount(easyChatApp->unk_18, easyChatApp->categoryCursorPos);
    }
}

void ov20_021D2008(const EasyChatApp *easyChatApp, u32 param1, String *param2)
{
    if (easyChatApp->mode == GROUP_MODE) {
        EasyChatWordList_GetStringByGroupIndex(easyChatApp->unk_18, easyChatApp->categoryCursorPos, param1, param2);
    } else {
        EasyChatWordList_GetStringByLetterIndex(easyChatApp->unk_18, easyChatApp->categoryCursorPos, param1, param2);
    }
}

u32 ov20_021D2034(const EasyChatApp *easyChatApp)
{
    return ov20_021D18BC(&(easyChatApp->unk_54));
}

int ov20_021D2040(const EasyChatApp *easyChatApp)
{
    return ov20_021D18D8(&(easyChatApp->unk_54));
}

BOOL ov20_021D204C(const EasyChatApp *easyChatApp)
{
    return ov20_021D18DC(&(easyChatApp->unk_54)) != 0;
}

BOOL ov20_021D2060(const EasyChatApp *easyChatApp)
{
    int v0 = ov20_021D18DC(&(easyChatApp->unk_54));
    int v1 = ov20_021D18E0(&(easyChatApp->unk_54));

    return v0 < v1;
}

int EasyChat_GetFrame(const EasyChatApp *easyChatApp)
{
    return EasyChatArgs_GetFrame(easyChatApp->args);
}

u32 ov20_021D208C(const EasyChatApp *easyChatApp)
{
    return ov20_021D1F34(&easyChatApp->unk_66);
}
