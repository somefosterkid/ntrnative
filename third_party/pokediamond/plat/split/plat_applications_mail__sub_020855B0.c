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

MailAppArgs *MailAppArgs_New_Check(SaveData *saveData, u8 mailType, enum HeapID heapID)
{
    MailAppArgs *args = Heap_AllocAtEnd(heapID, sizeof(MailAppArgs));
    MI_CpuClear8(args, sizeof(MailAppArgs));

    args->writeMode = FALSE;
    args->saveData = saveData;
    args->mail = Mail_New(heapID);

    Mail_SetMailType(args->mail, mailType);
    return args;
}

BOOL MailApp_WasMailWritten(MailAppArgs *args)
{
    return args->mailWritten;
}

BOOL MailApp_CopyWrittenMailToMailboxSlot(MailAppArgs *args, enum MailContext context, u8 slot)
{
    if (!MailApp_WasMailWritten(args)) {
        return FALSE;
    }

    Mailbox_CopyMailToSlot(args->mailbox, context, slot, args->mail);
    return TRUE;
}

BOOL MailApp_AddWrittenMailToMon(MailAppArgs *args, Pokemon *mon);

void MailAppArgs_Free(MailAppArgs *args);

int Mail_TransferFromMonToMailbox(Mailbox *mailbox, Pokemon *mon, enum HeapID heapID);

int Mail_TransferFromMailboxToMon(Mailbox *mailbox, u16 slot, Pokemon *mon, enum HeapID heapID);

MailViewerAppArgs *MailViewerAppArgs_New(Mail *mail, enum HeapID heapID);

void MailViewerAppArgs_Free(MailViewerAppArgs *args);

void Mail_UpdateFromViewerArgs(Mail *mail, MailViewerAppArgs *args);

BOOL MailApp_RunSubApplication(ApplicationManager **appManPtr);

BOOL MailApp_Init(ApplicationManager *appMan, int *state);

BOOL MailApp_Main(ApplicationManager *appMan, int *state);

BOOL MailApp_Exit(ApplicationManager *appMan, int *state);
