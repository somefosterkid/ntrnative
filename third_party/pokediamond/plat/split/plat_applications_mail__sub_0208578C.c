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

MailAppArgs *MailAppArgs_New_Write(SaveData *saveData, enum MailContext context, u8 partySlot, u8 mailType, enum HeapID heapID);

MailAppArgs *MailAppArgs_New_ReadFromMailbox(SaveData *saveData, enum MailContext context, u16 mailboxSlot, enum HeapID heapID);

MailAppArgs *MailAppArgs_New_ReadHeld(SaveData *saveData, Pokemon *mon, enum HeapID heapID);

MailAppArgs *MailAppArgs_New_Check(SaveData *saveData, u8 mailType, enum HeapID heapID);

BOOL MailApp_WasMailWritten(MailAppArgs *args);

BOOL MailApp_CopyWrittenMailToMailboxSlot(MailAppArgs *args, enum MailContext context, u8 slot);

BOOL MailApp_AddWrittenMailToMon(MailAppArgs *args, Pokemon *mon);

void MailAppArgs_Free(MailAppArgs *args);

int Mail_TransferFromMonToMailbox(Mailbox *mailbox, Pokemon *mon, enum HeapID heapID);

int Mail_TransferFromMailboxToMon(Mailbox *mailbox, u16 slot, Pokemon *mon, enum HeapID heapID);

MailViewerAppArgs *MailViewerAppArgs_New(Mail *mail, enum HeapID heapID);

void MailViewerAppArgs_Free(MailViewerAppArgs *args)
{
    if (args->trainerName != NULL) {
        String_Free(args->trainerName);
    }

    Heap_Free(args);
}

void Mail_UpdateFromViewerArgs(Mail *mail, MailViewerAppArgs *args)
{
    for (u16 i = 0; i < MAIL_MAX_SENTENCES; i++) {
        Mail_SetSentence(mail, &args->sentences[i], i);
    }

    Mail_SetMailType(mail, args->mailType);
}

BOOL MailApp_RunSubApplication(ApplicationManager **appManPtr)
{
    if (*appManPtr && ApplicationManager_Exec(*appManPtr)) {
        ApplicationManager_Free(*appManPtr);
        *appManPtr = NULL;
        return TRUE;
    }

    return FALSE;
}

BOOL MailApp_Init(ApplicationManager *appMan, int *state)
{
    MailApp *mailApp = NULL;
    MailAppArgs *args = ApplicationManager_Args(appMan);

    Heap_Create(HEAP_ID_APPLICATION, HEAP_ID_MAIL, HEAP_SIZE_MAIL);
    mailApp = ApplicationManager_NewData(appMan, sizeof(MailApp), HEAP_ID_MAIL);
    MI_CpuClear8(mailApp, sizeof(MailApp));

    mailApp->heapID = HEAP_ID_MAIL;
    mailApp->viewerArgs = MailViewerAppArgs_New(args->mail, mailApp->heapID);
    mailApp->viewerArgs->options = SaveData_GetOptions(args->saveData);

    if (args->writeMode == TRUE) {
        mailApp->viewerArgs->mailType = args->mailType;
    }

    if (mailApp->viewerArgs->mailType >= NUM_MAIL_TYPES) {
        mailApp->viewerArgs->mailType = 0;
    }

    mailApp->viewerArgs->writeMode = args->writeMode;

    return TRUE;
}

BOOL MailApp_Main(ApplicationManager *appMan, int *state);

BOOL MailApp_Exit(ApplicationManager *appMan, int *state);
