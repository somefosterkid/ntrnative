#include "applications/mail.h"

#include <nitro.h>

#include "constants/items.h"
#include "generated/game_records.h"
#include "generated/trainer_score_events.h"

#include "applications/easy_chat/main.h"
#include "applications/mail_viewer.h"

#include "easy_chat_args.h"
#include "easy_chat_sentence.h"
#include "game_records.h"
#include "heap.h"
#include "item.h"
#include "mail.h"
#include "overlay_manager.h"
#include "pokemon.h"
#include "save_player.h"
#include "savedata.h"
#include "string_gf.h"

#include "res/text/bank/easy_chat.h"

FS_EXTERN_OVERLAY(easy_chat);
FS_EXTERN_OVERLAY(mail_viewer);

typedef struct MailApp {
    enum HeapID heapID;
    u8 padding[4];
    EasyChatArgs *easyChatArgs;
    ApplicationManager *appMan;
    MailViewerAppArgs *viewerArgs;
    EasyChatSentence selectedSentence;
} MailApp;

enum MailAppState {
    MAIL_STATE_OPEN_VIEWER = 0,
    MAIL_STATE_VIEWING,
    MAIL_STATE_EXIT,
    MAIL_STATE_EDIT_SENTENCE_START,
    MAIL_STATE_EDITING,
};

BOOL MailApp_Init(ApplicationManager *appMan, int *state);
BOOL MailApp_Main(ApplicationManager *appMan, int *state);
BOOL MailApp_Exit(ApplicationManager *appMan, int *state);

extern const ApplicationManagerTemplate gMailAppArgsTemplate;

extern const ApplicationManagerTemplate sMailViewerTemplate;
extern const ApplicationManagerTemplate sEasyChatTemplate;

BOOL MailApp_RunSubApplication(ApplicationManager **appManPtr);
void Mail_UpdateFromViewerArgs(Mail *mail, MailViewerAppArgs *args);

BOOL MailApp_Main(ApplicationManager *appMan, int *state)
{
    MailApp *mailApp = ApplicationManager_Data(appMan);
    MailAppArgs *args = ApplicationManager_Args(appMan);

    switch (*state) {
    case MAIL_STATE_OPEN_VIEWER:
        mailApp->viewerArgs->writeMode = args->writeMode;
        mailApp->appMan = ApplicationManager_New(&sMailViewerTemplate, mailApp->viewerArgs, mailApp->heapID);
        *state = MAIL_STATE_VIEWING;
        break;
    case MAIL_STATE_VIEWING:
        if (!MailApp_RunSubApplication(&mailApp->appMan)) {
            break;
        }

        switch (mailApp->viewerArgs->result) {
        case MAIL_VIEWER_RESULT_CANCEL:
            *state = MAIL_STATE_EXIT;
            break;
        case MAIL_VIEWER_RESULT_CONFIRM:
            *state = MAIL_STATE_EXIT;
            break;
        default:
            *state = MAIL_STATE_EDIT_SENTENCE_START;
            break;
        }

        break;
    case MAIL_STATE_EXIT:
        if (args->writeMode == TRUE) {
            if (mailApp->viewerArgs->result == MAIL_VIEWER_RESULT_CONFIRM) {
                Mail_UpdateFromViewerArgs(args->mail, mailApp->viewerArgs);

                GameRecords_IncrementTrainerScore(SaveData_GetGameRecords(args->saveData), TRAINER_SCORE_EVENT_MAIL_WRITTEN);
                args->mailWritten = TRUE;
            } else {
                args->mailWritten = FALSE;
            }
        }

        return TRUE;
    case MAIL_STATE_EDIT_SENTENCE_START:
        mailApp->easyChatArgs = EasyChatArgs_New(EASY_CHAT_TYPE_SENTENCE, EasyChat_Text_ChooseWordOrPhrase, args->saveData, mailApp->heapID);

        if (EasyChatSentence_IsValid(&mailApp->viewerArgs->sentences[mailApp->viewerArgs->sentenceIndex])) {
            EasyChatSentence_Copy(&mailApp->selectedSentence, &mailApp->viewerArgs->sentences[mailApp->viewerArgs->sentenceIndex]);
        } else {
            EasyChatSentence_InitWithType(&mailApp->selectedSentence, EASY_CHAT_SENTENCE_TYPE_GENERAL);
        }

        EasyChatArgs_SetSentence(mailApp->easyChatArgs, &mailApp->selectedSentence);
        mailApp->appMan = ApplicationManager_New(&sEasyChatTemplate, mailApp->easyChatArgs, mailApp->heapID);
        *state = MAIL_STATE_EDITING;
        break;
    case MAIL_STATE_EDITING:
        if (!MailApp_RunSubApplication(&mailApp->appMan)) {
            break;
        }

        if (!EasyChatArgs_IsUnmodified(mailApp->easyChatArgs)) {
            EasyChatArgs_CopySentenceTo(mailApp->easyChatArgs, &mailApp->viewerArgs->sentences[mailApp->viewerArgs->sentenceIndex]);
        }

        EasyChatArgs_Free(mailApp->easyChatArgs);
        *state = MAIL_STATE_OPEN_VIEWER;
        break;
    }

    return FALSE;
}
