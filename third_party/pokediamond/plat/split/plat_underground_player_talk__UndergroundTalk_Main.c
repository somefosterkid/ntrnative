#include "pch/global_pch.h"
#include "underground/player_talk.h"

#include <nitro.h>
#include <string.h>

#include "constants/field_base_tiles.h"
#include "generated/trainer_score_events.h"

#include "field/field_system.h"
#include "underground/manager.h"
#include "underground/menus.h"
#include "underground/records.h"
#include "underground/text_printer.h"

#include "bg_window.h"
#include "comm_player_manager.h"
#include "communication_information.h"
#include "communication_system.h"
#include "field_system.h"
#include "game_records.h"
#include "goods.h"
#include "heap.h"
#include "list_menu.h"
#include "math_util.h"
#include "menu.h"
#include "message.h"
#include "render_window.h"
#include "sound_playback.h"
#include "string_list.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "system.h"
#include "system_vars.h"
#include "trainer_info.h"
#include "underground.h"
#include "vars_flags.h"

#include "res/text/bank/underground_answers.h"
#include "res/text/bank/underground_common.h"
#include "res/text/bank/underground_questions.h"

#define MALE_DIALOGUE_START   UndergroundCommon_Text_YouWantedToAskSomething_Male
#define FEMALE_DIALOGUE_START UndergroundCommon_Text_YouWantedToAskSomething_Female

#define MAX_QUESTION (UndergroundQuestions_Text_HolidayActivity + 1)

#define NUM_QUESTION_OPTIONS 4

#define ANSWERS_PER_QUESTION 4

#define ANSWER_INDEX_CANCEL 51

enum TalkMenuState {
    TALK_MENU_STATE_INIT = 1,
    TALK_MENU_STATE_MAIN,
    TALK_MENU_STATE_COMM_ERROR,
    TALK_MENU_STATE_EXIT,
    TALK_MENU_STATE_CASE_EXCHANGE_OFFERED,
    TALK_MENU_STATE_CASE_EXCHANGE_DECLINED,
    TALK_MENU_STATE_EXIT_AFTER_TEXT,
    TALK_MENU_STATE_LINK_EXITED,
    TALK_MENU_STATE_START_CASE_EXCHANGE,
    TALK_MENU_STATE_VIEW_LINK_CASE,
    TALK_MENU_STATE_END_CASE_EXCHANGE,
    TALK_MENU_STATE_NOTIFY_LINK_CASE_EXCHANGE_ENDED,
    TALK_MENU_STATE_WAIT_FOR_LINK_CASE_EXCHANGE_END,
    TALK_MENU_STATE_DO_SOMETHING_ELSE_PROMPT,
    TALK_MENU_STATE_DO_SOMETHING_ELSE_PROMPT_AFTER_TEXT,
    TALK_MENU_STATE_OPEN_GIFT_MENU,
    TALK_MENU_STATE_SELECT_GIFT,
    TALK_MENU_STATE_GIFT_SELECTED,
    TALK_MENU_STATE_OPEN_CONFIRM_GIFT_MENU,
    TALK_MENU_STATE_CONFIRM_GIFT,
    TALK_MENU_STATE_GIFT_OFFERED,
    TALK_MENU_STATE_GIFT_ACCEPTED,
    TALK_MENU_STATE_LINK_BAG_FULL,
    TALK_MENU_STATE_GIFT_REJECTED,
    TALK_MENU_STATE_GIFT_ACCEPTED_FRAME_DELAY,
    TALK_MENU_STATE_WAIT_FOR_LINK_CONFIRM,
    TALK_MENU_STATE_START_QUESTIONS,
    TALK_MENU_STATE_INIT_QUESTIONS_MENU,
    TALK_MENU_STATE_SELECT_QUESTION,
    TALK_MENU_STATE_PRINT_SELECTED_QUESTION,
    TALK_MENU_STATE_WAIT_FOR_LINK_ANSWER,
    TALK_MENU_STATE_LINK_ANSWERED,
    TALK_MENU_STATE_WAIT_FOR_LINK_TEXT,
    TALK_MENU_STATE_INIT_ANSWERS_MENU,
    TALK_MENU_STATE_SELECT_ANSWER,
    TALK_MENU_STATE_ANSWER_SELECTED,
    TALK_MENU_STATE_WAIT_FOR_CONFIRM,
    TALK_MENU_STATE_WAIT_FOR_LINK_RECEIVE_ANSWER,
    TALK_MENU_STATE_WAIT_FOR_LINK_END_QUESTIONS,
    TALK_MENU_STATE_REQUEST_RETURN_TO_MAIN,
    TALK_MENU_STATE_WAIT_FOR_LINK_RETURN_TO_MAIN,
};

enum ResponseMenuState {
    RESPONSE_MENU_STATE_MAIN = 2,
    RESPONSE_MENU_STATE_EXIT = 4,
    RESPONSE_MENU_STATE_PRINT_EXCHANGE_CASE_PROMPT,
    RESPONSE_MENU_STATE_OPEN_CONFIRM_EXCHANGE_MENU,
    RESPONSE_MENU_STATE_CONFIRM_EXCHANGE,
    RESPONSE_MENU_STATE_PRINT_EXIT_TEXT,
    RESPONSE_MENU_STATE_EXIT_AFTER_TEXT,
    RESPONSE_MENU_STATE_START_CASE_EXCHANGE,
    RESPONSE_MENU_STATE_VIEW_LINK_CASE,
    RESPONSE_MENU_STATE_END_CASE_EXCHANGE,
    RESPONSE_MENU_STATE_NOTIFY_LINK_CASE_EXCHANGE_ENDED,
    RESPONSE_MENU_STATE_WAIT_FOR_LINK_CASE_EXCHANGE_END,
    RESPONSE_MENU_STATE_RETURN_TO_MAIN,
    RESPONSE_MENU_STATE_REFUSE_TO_ANSWER,
    RESPONSE_MENU_STATE_RECEIVE_GIFT_OFFER,
    RESPONSE_MENU_STATE_GIFT_OFFERED,
    RESPONSE_MENU_STATE_GIFT_ACCEPTED,
    RESPONSE_MENU_STATE_GIFT_ACCEPTED_FRAME_DELAY,
    RESPONSE_MENU_STATE_END_GIFT,
    RESPONSE_MENU_STATE_START_QUESTIONS,
    RESPONSE_MENU_STATE_WAIT_FOR_LINK_QUESTION,
    RESPONSE_MENU_STATE_INIT_ANSWERS_MENU,
    RESPONSE_MENU_STATE_SELECT_ANSWER,
    RESPONSE_MENU_STATE_WAIT_FOR_LINK_ANSWER,
    RESPONSE_MENU_STATE_LINK_ANSWERED,
    RESPONSE_MENU_STATE_PRINT_I_SEE,
    RESPONSE_MENU_STATE_WAIT_FOR_PRINT,
    RESPONSE_MENU_STATE_WAIT_FOR_LINK_END_QUESTIONS,
    RESPONSE_MENU_STATE_WAIT_FOR_PRINT_2,
    RESPONSE_MENU_STATE_WAIT_FOR_LINK_RETURN_TO_MAIN,
};

enum StateRequest {
    TALK_RETURN_TO_MAIN_AFTER_CASE_EXCHANGE = 13,
    RESPONSE_RETURN_TO_MAIN_AFTER_CASE_EXCHANGE,
    TALK_RETURN_TO_MAIN_AFTER_GIFT,
    TALK_ANSWER_RECEIVED = 37,
    TALK_RETURN_TO_MAIN_AFTER_REJECTED_QUESTION = 42,
    END_QUESTIONS = 100,
    RETURN_TO_MAIN_AFTER_QUESTIONS,
};

enum TalkMessageType {
    MESSAGE_TYPE_QUESTION = 0,
    MESSAGE_TYPE_RESPONSE_ANSWER,
    MESSAGE_TYPE_TALK_ANSWER,
};

typedef struct TalkStateChangeRequest {
    u8 targetNetID;
    u8 newState;
} TalkStateChangeRequest;

typedef struct TalkMessage {
    u8 index;
    u8 recipientNetID;
    u8 type;
} TalkMessage;

typedef struct Gift {
    u8 recipientNetID;
    u8 dummy;
    u8 goodID;
} Gift;

typedef struct TalkMenu {
    SysTask *sysTask;
    UndergroundMenu *giftMenu;
    FieldSystem *fieldSystem;
    Window window;
    StringList *menuOptions;
    ListMenu *listMenu;
    Menu *menu;
    Gift sentGift;
    ExitCallback exitCallback;
    u16 linkNetID;
    u8 questionIndex;
    u8 linkAnswerIndex;
    u8 unused[3];
    u8 state;
    u8 linkRequestedState;
    u16 cursorPos;
} TalkMenu;

typedef void (*SelectedOptionCallback)(TalkMenu *menu);

typedef struct ResponseMenu {
    SysTask *sysTask;
    FieldSystem *fieldSystem;
    Window window;
    StringList *menuOptions;
    ListMenu *listMenu;
    Menu *menu;
    Gift receivedGift;
    ExitCallback exitCallback;
    u16 linkNetID;
    u8 linkQuestionIndex;
    u8 answerIndex;
    u8 linkAnswerIndex;
    u8 unused[3];
    u8 state;
    u8 linkRequestedState;
    u16 cursorPos;
} ResponseMenu;

void UndergroundTalk_Main(SysTask *sysTask, void *data);
void UndergroundTalk_CloseTalkMenu(SysTask *sysTask, TalkMenu *menu);
void UndergroundTalk_OfferExchangeTrainerCases(TalkMenu *menu);
void UndergroundTalk_StartAskingQuestions(TalkMenu *menu);
void UndergroundTalk_OpenGiveGiftMenu(TalkMenu *menu);
void UndergroundTalk_CancelTalk(TalkMenu *menu);
void UndergroundTalkResponse_CloseTalkMenu(SysTask *sysTask, ResponseMenu *menu);
void UndergroundTalk_UpdateCursorPos(TalkMenu *menu);

/* dp81: D/P keeps this TU's statics in one .bss block at ov18_022513F0 */
extern struct DPStatics_ov18_022513F0 {
    ResponseMenu *sCurrentResponseMenu;
    TalkMenu *sCurrentTalkMenu;
} ov18_022513F0;

static const struct {
    u32 bankEntry;
    void (*callback)(TalkMenu *menu);
} sTalkOptions[] = {
    { UndergroundCommon_Text_Greet, UndergroundTalk_OfferExchangeTrainerCases },
    { UndergroundCommon_Text_Question, UndergroundTalk_StartAskingQuestions },
    { UndergroundCommon_Text_GiveGoods, UndergroundTalk_OpenGiveGiftMenu },
    { UndergroundCommon_Text_Exit, UndergroundTalk_CancelTalk }
};

extern const ListMenuTemplate sListMenuTemplate;

extern const WindowTemplate sYesNoWindowTemplate;


void UndergroundTalk_ExitCaseExchangeCallback(void *data);
void UndergroundTalk_GiftSelectedCallback(int goodID);

void UndergroundTalk_Main(SysTask *sysTask, void *data)
{
    TalkMenu *menu = data;

    if (menu->state != TALK_MENU_STATE_SELECT_GIFT) {
        if (!CommSys_IsPlayerConnected(menu->linkNetID)) {
            menu->giftMenu = NULL;
            UndergroundRecords_ForceExitTrainerCase();
            menu->state = TALK_MENU_STATE_EXIT;
        }
    }

    switch (menu->state) {
    case TALK_MENU_STATE_INIT:
        if (!UndergroundTextPrinter_IsPrinterActive(UndergroundMan_GetCommonTextPrinter())) {
            UndergroundTalk_InitTalkMenu(menu);
            menu->state++;
        }
        break;
    case TALK_MENU_STATE_MAIN:
        UndergroundTalk_HandleTalkMenu(sysTask, menu);
        break;
    case TALK_MENU_STATE_COMM_ERROR:
    case TALK_MENU_STATE_EXIT:
        UndergroundTextPrinter_EraseMessageBoxWindow(UndergroundMan_GetCommonTextPrinter());
        UndergroundTalk_Exit(sysTask, menu);
        break;
    case TALK_MENU_STATE_CASE_EXCHANGE_OFFERED:
        if (!UndergroundTextPrinter_IsPrinterActive(UndergroundMan_GetCommonTextPrinter())) {
            if (menu->linkRequestedState == TALK_MENU_STATE_START_CASE_EXCHANGE) {
                menu->state = TALK_MENU_STATE_START_CASE_EXCHANGE;
                UndergroundRecords_SendRecord(menu->linkNetID);
            }

            if (menu->linkRequestedState == TALK_MENU_STATE_CASE_EXCHANGE_DECLINED) {
                menu->state = TALK_MENU_STATE_CASE_EXCHANGE_DECLINED;
            }
        }
        break;
    case TALK_MENU_STATE_LINK_EXITED:
        UndergroundTalk_PrintMessage(menu, UndergroundCommon_Text_OkSeeYou);
        menu->state = TALK_MENU_STATE_EXIT_AFTER_TEXT;
        break;
    case TALK_MENU_STATE_CASE_EXCHANGE_DECLINED:
        UndergroundTalk_PrintMessage(menu, UndergroundCommon_Text_CantFindMyTrainerCase);
        menu->state = TALK_MENU_STATE_EXIT_AFTER_TEXT;
        break;
    case TALK_MENU_STATE_EXIT_AFTER_TEXT:
        if (!UndergroundTextPrinter_IsPrinterActive(UndergroundMan_GetCommonTextPrinter())) {
            if (JOY_NEW(PAD_BUTTON_A)) {
                menu->state = TALK_MENU_STATE_EXIT;
            }
        }
        break;
    case TALK_MENU_STATE_START_CASE_EXCHANGE:
        if (UndergroundRecords_IsLinkRecordReceived()) {
            UndergroundTextPrinter_EraseMessageBoxWindow(UndergroundMan_GetCommonTextPrinter());
            UndergroundRecords_ShowTrainerCase(menu->fieldSystem->bgConfig, CommInfo_TrainerInfo(menu->linkNetID), UndergroundTalk_ExitCaseExchangeCallback, menu, FALSE);
            menu->state = TALK_MENU_STATE_VIEW_LINK_CASE;
        }
        break;
    case TALK_MENU_STATE_VIEW_LINK_CASE:
        break;
    case TALK_MENU_STATE_END_CASE_EXCHANGE:
        GameRecords_IncrementTrainerScore(SaveData_GetGameRecords(menu->fieldSystem->saveData), TRAINER_SCORE_EVENT_UNDERGROUND_GREET_PLAYER);
        UndergroundRecords_ClearLinkRecordReceived();
        UndergroundTalk_PrintMessage(menu, UndergroundCommon_Text_DontBeAStranger);
        menu->state = TALK_MENU_STATE_NOTIFY_LINK_CASE_EXCHANGE_ENDED;
        break;
    case TALK_MENU_STATE_NOTIFY_LINK_CASE_EXCHANGE_ENDED:
        if (!UndergroundTextPrinter_IsPrinterActive(UndergroundMan_GetCommonTextPrinter())) {
            UndergroundTalk_RequestLinkTalkStateUpdate(menu, RESPONSE_RETURN_TO_MAIN_AFTER_CASE_EXCHANGE);
            menu->state = TALK_MENU_STATE_WAIT_FOR_LINK_CASE_EXCHANGE_END;
        }
        break;
    case TALK_MENU_STATE_WAIT_FOR_LINK_CASE_EXCHANGE_END:
        if (menu->linkRequestedState == TALK_RETURN_TO_MAIN_AFTER_CASE_EXCHANGE) {
            menu->state = TALK_MENU_STATE_DO_SOMETHING_ELSE_PROMPT;
        }
        break;
    case TALK_MENU_STATE_DO_SOMETHING_ELSE_PROMPT:
        UndergroundTalk_PrintMessage(menu, UndergroundCommon_Text_DoSomethingElsePrompt);
        menu->state = TALK_MENU_STATE_INIT;
        break;
    case TALK_MENU_STATE_DO_SOMETHING_ELSE_PROMPT_AFTER_TEXT:
        if (!UndergroundTextPrinter_IsPrinterActive(UndergroundMan_GetCommonTextPrinter())) {
            if (JOY_NEW(PAD_BUTTON_A)) {
                menu->state = TALK_MENU_STATE_DO_SOMETHING_ELSE_PROMPT;
            }
        }
        break;
    case TALK_MENU_STATE_OPEN_GIFT_MENU:
        menu->giftMenu = UndergroundMenu_StartGiftMenu(UndergroundTalk_GiftSelectedCallback, menu->fieldSystem);
        menu->state = TALK_MENU_STATE_SELECT_GIFT;
        break;
    case TALK_MENU_STATE_SELECT_GIFT:
        break;
    case TALK_MENU_STATE_GIFT_SELECTED:
        menu->giftMenu = NULL;

        if (ov18_022513F0.sCurrentTalkMenu->sentGift.goodID == UG_GOOD_NONE) {
            UndergroundTalk_PrintMessage(menu, UndergroundCommon_Text_NextTimeWillBeFine);
            menu->state = TALK_MENU_STATE_DO_SOMETHING_ELSE_PROMPT_AFTER_TEXT;
        } else if (CommInfo_PlayerHasGiftPenalty(menu->linkNetID)) {
            UndergroundTalk_PrintMessage(menu, UndergroundCommon_Text_IllPass);
            menu->state = TALK_MENU_STATE_DO_SOMETHING_ELSE_PROMPT_AFTER_TEXT;
        } else if (!Underground_CanExchangeGifts(menu->fieldSystem->saveData)) {
            UndergroundTalk_PrintMessage(menu, UndergroundCommon_Text_IllPass);
            menu->state = TALK_MENU_STATE_DO_SOMETHING_ELSE_PROMPT_AFTER_TEXT;
        } else if (Good_IsUngiftable(ov18_022513F0.sCurrentTalkMenu->sentGift.goodID)) {
            UndergroundTalk_PrintMessage(menu, UndergroundCommon_Text_CantAcceptImportant);
            menu->state = TALK_MENU_STATE_DO_SOMETHING_ELSE_PROMPT_AFTER_TEXT;
        } else {
            UndergroundTalk_PrintGiftConfirmPrompt(menu, ov18_022513F0.sCurrentTalkMenu->sentGift.goodID);
            menu->state = TALK_MENU_STATE_OPEN_CONFIRM_GIFT_MENU;
        }
        break;
    case TALK_MENU_STATE_OPEN_CONFIRM_GIFT_MENU:
        if (!UndergroundTextPrinter_IsPrinterActive(UndergroundMan_GetCommonTextPrinter())) {
            menu->menu = Menu_MakeYesNoChoice(menu->fieldSystem->bgConfig, &sYesNoWindowTemplate, BASE_TILE_STANDARD_WINDOW_FRAME, 11, HEAP_ID_FIELD1);
            menu->state = TALK_MENU_STATE_CONFIRM_GIFT;

            if (menu->linkRequestedState != TALK_MENU_STATE_LINK_EXITED) {
                menu->linkRequestedState = TALK_MENU_STATE_INIT;
            }
        }
        break;
    case TALK_MENU_STATE_CONFIRM_GIFT:
        UndergroundTalk_HandleGiftConfirmMenu(sysTask, menu);
        break;
    case TALK_MENU_STATE_GIFT_OFFERED:
        if (!UndergroundTextPrinter_IsPrinterActive(UndergroundMan_GetCommonTextPrinter())) {
            if (menu->linkRequestedState == TALK_MENU_STATE_GIFT_ACCEPTED) {
                menu->state = TALK_MENU_STATE_GIFT_ACCEPTED;
            }

            if (menu->linkRequestedState == TALK_MENU_STATE_GIFT_REJECTED) {
                menu->state = TALK_MENU_STATE_GIFT_REJECTED;
            }

            if (menu->linkRequestedState == TALK_MENU_STATE_LINK_BAG_FULL) {
                menu->state = TALK_MENU_STATE_LINK_BAG_FULL;
            }
        }
        break;
    case TALK_MENU_STATE_LINK_BAG_FULL:
        UndergroundTalk_PrintMessage(menu, UndergroundCommon_Text_LinkDoesntHaveRoom);
        menu->state = TALK_MENU_STATE_WAIT_FOR_LINK_CONFIRM;
        break;
    case TALK_MENU_STATE_GIFT_REJECTED:
        UndergroundTalk_PrintMessage(menu, UndergroundCommon_Text_ICantTakeThatFromYou);
        menu->state = TALK_MENU_STATE_WAIT_FOR_LINK_CONFIRM;
        break;
    case TALK_MENU_STATE_GIFT_ACCEPTED:
        UndergroundTalk_RemoveGiftedGood(menu);
        VarsFlags *varsFlags = SaveData_GetVarsFlags(menu->fieldSystem->saveData);
        SystemVars_SetUndergroundItemsGivenAway(varsFlags, SystemVars_GetUndergroundItemsGivenAway(varsFlags) + 1);

        GameRecords_IncrementTrainerScore(SaveData_GetGameRecords(menu->fieldSystem->saveData), TRAINER_SCORE_EVENT_UNDERGROUND_GIVE_PLAYER_GOODS);
        menu->state = TALK_MENU_STATE_GIFT_ACCEPTED_FRAME_DELAY;
        break;
    case TALK_MENU_STATE_GIFT_ACCEPTED_FRAME_DELAY:
        menu->state = TALK_MENU_STATE_WAIT_FOR_LINK_CONFIRM;
        break;
    case TALK_MENU_STATE_WAIT_FOR_LINK_CONFIRM:
        if (!UndergroundTextPrinter_IsPrinterActive(UndergroundMan_GetCommonTextPrinter())) {
            if (menu->linkRequestedState == TALK_RETURN_TO_MAIN_AFTER_GIFT) {
                menu->state = TALK_MENU_STATE_DO_SOMETHING_ELSE_PROMPT;
            }
        }
        break;
    case TALK_MENU_STATE_START_QUESTIONS:
        UndergroundTalk_PrintMessage(menu, UndergroundCommon_Text_YouWantedToAskSomething_Male);
        menu->state = TALK_MENU_STATE_INIT_QUESTIONS_MENU;
        break;
    case TALK_MENU_STATE_INIT_QUESTIONS_MENU:
        if (!UndergroundTextPrinter_IsPrinterActive(UndergroundMan_GetCommonTextPrinter())) {
            UndergroundTalk_InitQuestionsMenu(menu);
            menu->state = TALK_MENU_STATE_SELECT_QUESTION;
        }
        break;
    case TALK_MENU_STATE_SELECT_QUESTION:
        UndergroundTalk_HandleQuestionsMenu(sysTask, menu);
        break;
    case TALK_MENU_STATE_PRINT_SELECTED_QUESTION:
        UndergroundTextPrinter_SetUndergroundQuestion(UndergroundMan_GetCommonTextPrinter(), menu->questionIndex);
        UndergroundTalk_PrintMessage(menu, UndergroundCommon_Text_LetMeThink_Male);
        menu->state = TALK_MENU_STATE_WAIT_FOR_LINK_ANSWER;
        break;
    case TALK_MENU_STATE_WAIT_FOR_LINK_ANSWER:
        if (!UndergroundTextPrinter_IsPrinterActive(UndergroundMan_GetCommonTextPrinter())) {
            if (menu->linkRequestedState == TALK_MENU_STATE_LINK_ANSWERED) {
                menu->state = TALK_MENU_STATE_LINK_ANSWERED;
            }
        }
        break;
    case TALK_MENU_STATE_LINK_ANSWERED:
        if (menu->linkAnswerIndex == ANSWER_INDEX_CANCEL) {
            UndergroundTalk_PrintMessage(menu, UndergroundCommon_Text_ICantDecide_Male);
            menu->linkRequestedState = 0;
            menu->state = TALK_MENU_STATE_WAIT_FOR_LINK_TEXT;
        } else {
            UndergroundTextPrinter_SetUndergroundAnswer(UndergroundMan_GetCommonTextPrinter(), menu->linkAnswerIndex);
            UndergroundTalk_PrintMessage(menu, UndergroundCommon_Text_IHaveAnswerWhatsYours_Male);
            menu->state = TALK_MENU_STATE_INIT_ANSWERS_MENU;
        }
        break;
    case TALK_MENU_STATE_WAIT_FOR_LINK_TEXT:
        if (!UndergroundTextPrinter_IsPrinterActive(UndergroundMan_GetCommonTextPrinter())) {
            if (menu->linkRequestedState == TALK_RETURN_TO_MAIN_AFTER_REJECTED_QUESTION) {
                menu->linkRequestedState = 0;
                menu->state = TALK_MENU_STATE_DO_SOMETHING_ELSE_PROMPT;
            }
        }
        break;
    case TALK_MENU_STATE_INIT_ANSWERS_MENU:
        if (!UndergroundTextPrinter_IsPrinterActive(UndergroundMan_GetCommonTextPrinter())) {
            UndergroundTalk_InitAnswersMenu(menu);
            menu->state = TALK_MENU_STATE_SELECT_ANSWER;
        }
        break;
    case TALK_MENU_STATE_SELECT_ANSWER:
        UndergroundTalk_HandleAnswersMenu(sysTask, menu);
        break;
    case TALK_MENU_STATE_ANSWER_SELECTED:
        if (!UndergroundTextPrinter_IsPrinterActive(UndergroundMan_GetCommonTextPrinter())) {
            GameRecords_IncrementTrainerScore(SaveData_GetGameRecords(menu->fieldSystem->saveData), TRAINER_SCORE_EVENT_UNDERGROUND_ASK_PLAYER_QUESTION);
            UndergroundTalk_PrintMessage(menu, UndergroundCommon_Text_ISee_Male);
            menu->state = TALK_MENU_STATE_WAIT_FOR_CONFIRM;
        }
        break;
    case TALK_MENU_STATE_WAIT_FOR_CONFIRM:
        if (!UndergroundTextPrinter_IsPrinterActive(UndergroundMan_GetCommonTextPrinter())) {
            if (JOY_NEW(PAD_BUTTON_A)) {
                menu->state = TALK_MENU_STATE_WAIT_FOR_LINK_RECEIVE_ANSWER;
            }
        }
        break;
    case TALK_MENU_STATE_WAIT_FOR_LINK_RECEIVE_ANSWER:
        if (menu->linkRequestedState == TALK_ANSWER_RECEIVED) {
            UndergroundTalk_RequestLinkTalkStateUpdate(menu, END_QUESTIONS);
            menu->state = TALK_MENU_STATE_WAIT_FOR_LINK_END_QUESTIONS;
        }
        break;
    case TALK_MENU_STATE_WAIT_FOR_LINK_END_QUESTIONS:
        if (menu->linkRequestedState == END_QUESTIONS) {
            UndergroundTalk_PrintMessage(menu, UndergroundCommon_Text_ThanksForAnswering_Male);
            menu->state = TALK_MENU_STATE_REQUEST_RETURN_TO_MAIN;
        }
        break;
    case TALK_MENU_STATE_REQUEST_RETURN_TO_MAIN:
        if (!UndergroundTextPrinter_IsPrinterActive(UndergroundMan_GetCommonTextPrinter())) {
            UndergroundTalk_RequestLinkTalkStateUpdate(menu, RETURN_TO_MAIN_AFTER_QUESTIONS);
            menu->state = TALK_MENU_STATE_WAIT_FOR_LINK_RETURN_TO_MAIN;
        }
        break;
    case TALK_MENU_STATE_WAIT_FOR_LINK_RETURN_TO_MAIN:
        if (menu->linkRequestedState == RETURN_TO_MAIN_AFTER_QUESTIONS) {
            menu->state = TALK_MENU_STATE_DO_SOMETHING_ELSE_PROMPT;
        }
        break;
    }

    if (menu->linkRequestedState == TALK_MENU_STATE_LINK_EXITED) {
        if (menu->state == TALK_MENU_STATE_EXIT || menu->state == TALK_MENU_STATE_EXIT_AFTER_TEXT) {
            return;
        }

        if (menu->menu) {
            Menu_DestroyForExit(menu->menu, HEAP_ID_FIELD1);
            menu->menu = NULL;
        }

        if (menu->giftMenu) {
            UndergroundMenu_Exit(menu->giftMenu, MENU_CANCEL);
            UndergroundMan_ClearCurrentSysTaskInfo();
            UndergroundTextPrinter_EraseMessageBoxWindow(UndergroundMan_GetItemNameTextPrinter());
            menu->giftMenu = NULL;
        }

        UndergroundTalk_CloseTalkMenu(sysTask, menu);

        menu->state = TALK_MENU_STATE_LINK_EXITED;
        menu->linkRequestedState = 0;
    }
}
