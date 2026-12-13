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

extern TalkMenu *sCurrentTalkMenu;
extern ResponseMenu *sCurrentResponseMenu;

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

void UndergroundTalkResponse_RequestLinkTalkStateUpdate(ResponseMenu *menu, int newState);

void UndergroundTalk_RequestLinkTalkStateUpdate(TalkMenu *menu, int newState);

void UndergroundTalk_PrintMessage(TalkMenu *menu, int bankEntry);

void UndergroundTalkResponse_PrintMessage(ResponseMenu *menu, int bankEntry);

void UndergroundTalk_Start(int linkNetID, ExitCallback exitCallback, FieldSystem *fieldSystem);

void UndergroundTalk_InitTalkMenu(TalkMenu *menu);

void UndergroundTalk_Exit(SysTask *sysTask, TalkMenu *menu);

void UndergroundTalk_InitQuestionsMenu(TalkMenu *menu);

BOOL UndergroundTalk_HandleQuestionsMenu(SysTask *sysTask, void *data);

void UndergroundTalk_InitAnswersMenu(TalkMenu *menu);

BOOL UndergroundTalk_HandleAnswersMenu(SysTask *sysTask, void *data);

void UndergroundTalk_RemoveGiftedGood(TalkMenu *menu);

void UndergroundTalk_PrintGiftConfirmPrompt(TalkMenu *unused, enum Good goodID);

void UndergroundTalk_HandleGiftConfirmMenu(SysTask *unused, TalkMenu *menu);

BOOL UndergroundTalk_HandleTalkMenu(SysTask *sysTask, void *data);

void UndergroundTalk_CloseTalkMenu(SysTask *unused, TalkMenu *menu);

void UndergroundTalk_OfferExchangeTrainerCases(TalkMenu *menu);

void UndergroundTalk_StartAskingQuestions(TalkMenu *menu);

void UndergroundTalk_OpenGiveGiftMenu(TalkMenu *menu);

void UndergroundTalk_GiftSelectedCallback(int goodID);

void UndergroundTalk_ExitCaseExchangeCallback(void *data);

void UndergroundTalk_Main(SysTask *sysTask, void *data);

void UndergroundTalk_CancelTalk(TalkMenu *menu)
{
    UndergroundTalk_PrintMessage(menu, UndergroundCommon_Text_OkSeeYou);
    UndergroundTalk_RequestLinkTalkStateUpdate(menu, RESPONSE_MENU_STATE_PRINT_EXIT_TEXT);

    menu->state = TALK_MENU_STATE_EXIT_AFTER_TEXT;
}

void UndergroundTalkResponse_HandleConfirmTrainerCaseMenu(SysTask *unused, ResponseMenu *menu)
{
    u32 input = Menu_ProcessInputAndHandleExit(menu->menu, HEAP_ID_FIELD1);

    if (input == MENU_NOTHING_CHOSEN) {
        return;
    }

    if (input == MENU_YES) {
        UndergroundTalkResponse_RequestLinkTalkStateUpdate(menu, TALK_MENU_STATE_START_CASE_EXCHANGE);
        UndergroundRecords_SendRecord(menu->linkNetID);
        menu->state = RESPONSE_MENU_STATE_START_CASE_EXCHANGE;
    } else {
        UndergroundTalkResponse_RequestLinkTalkStateUpdate(menu, TALK_MENU_STATE_CASE_EXCHANGE_DECLINED);
        menu->state = RESPONSE_MENU_STATE_PRINT_EXIT_TEXT;
    }

    menu->menu = NULL;
}

void UndergroundTalkResponse_HandleAcceptGiftMenu(SysTask *unused, ResponseMenu *menu)
{
    u32 input = Menu_ProcessInputAndHandleExit(menu->menu, HEAP_ID_FIELD1);

    if (input == MENU_NOTHING_CHOSEN) {
        return;
    }

    if (input == MENU_YES) {
        if (UndergroundInventory_TryAddGoodBag(menu->receivedGift.goodID)) {
            UndergroundRecord_IncrementGiftsReceived(SaveData_GetUndergroundRecord(FieldSystem_GetSaveData(menu->fieldSystem)));
            Sound_PlayEffect(SEQ_SE_DP_PIRORIRO2_sseq);
            UndergroundTalkResponse_RequestLinkTalkStateUpdate(menu, TALK_MENU_STATE_GIFT_ACCEPTED);

            menu->state = RESPONSE_MENU_STATE_GIFT_ACCEPTED;
        } else {
            UndergroundTalkResponse_RequestLinkTalkStateUpdate(menu, TALK_MENU_STATE_LINK_BAG_FULL);
            UndergroundTalkResponse_PrintMessage(menu, UndergroundCommon_Text_TooBadBagIsFull2);

            menu->state = RESPONSE_MENU_STATE_END_GIFT;
        }
    } else {
        UndergroundTalkResponse_RequestLinkTalkStateUpdate(menu, TALK_MENU_STATE_GIFT_REJECTED);
        UndergroundTalkResponse_PrintMessage(menu, UndergroundCommon_Text_DoYouHaveOneAlready);

        menu->state = RESPONSE_MENU_STATE_END_GIFT;
    }

    menu->menu = NULL;
}

void UndergroundTalkResponse_Exit(SysTask *sysTask, ResponseMenu *menu)
{
    if (menu->menu) {
        Menu_DestroyForExit(menu->menu, HEAP_ID_FIELD1);
        menu->menu = NULL;
    }

    if (menu->exitCallback) {
        menu->exitCallback(0);
    }

    UndergroundTalkResponse_CloseTalkMenu(sysTask, menu);

    Heap_Free(menu);
    CommPlayerMan_ResumeFieldSystem();
    SysTask_Done(sysTask);

    sCurrentResponseMenu = NULL;
}

void UndergroundTalkResponse_CloseTalkMenu(SysTask *unused, ResponseMenu *menu);

void UndergroundTalkResponse_PrintTextWithLinkName(ResponseMenu *menu, int linkNetID, int bankEntry);

void UndergroundTalkResponse_PrintReceivedGift(ResponseMenu *menu);

void UndergroundTalkResponse_InitAnswersMenu(ResponseMenu *menu);

BOOL UndergroundTalkResponse_HandleAnswersMenu(SysTask *sysTask, void *data);

void UndergroundTalkResponse_ExitCaseExchangeCallback(void *data);

void UndergroundTalkResponse_Main(SysTask *sysTask, void *data);

void UndergroundTalkResponse_Start(int unused, int linkNetID, FieldSystem *fieldSystem);

void UndergroundTalk_RequestLinkTalkStateUpdateServer(int unused0, int unused1, void *data, void *unused3);

void UndergroundTalkResponse_RequestLinkTalkStateUpdateServer(int unused0, int unused1, void *data, void *unused3);

void UndergroundTalkResponse_HandleLinkTalkStateUpdateServer(int unused0, int size, void *data, void *unused3);

void UndergroundTalk_HandleLinkTalkStateUpdateServer(int unused0, int size, void *data, void *unused3);

int CommPacketSizeOf_TalkStateChangeRequest(void);

void UndergroundTalk_SendGiftServer(int unused0, int unused1, void *data, void *unused3);

void UndergroundTalkResponse_ReceiveGiftOffer(int unused0, int unused1, void *data, void *unused3);

int CommPacketSizeOf_Gift(void);

void UndergroundTalk_SendTalkMessageServer(int unused0, int unused1, void *data, void *unused3);

void UndergroundTalk_ReceiveTalkMessage(int unused0, int unused1, void *data, void *unused3);

int CommPacketSizeOf_TalkMessage(void);

void UndergroundTalk_ExitConversation(void);

void UndergroundTalk_UpdateCursorPos(TalkMenu *menu);
