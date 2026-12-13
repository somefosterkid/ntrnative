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

static BOOL MailApp_Init(ApplicationManager *appMan, int *state);
static BOOL MailApp_Main(ApplicationManager *appMan, int *state);
static BOOL MailApp_Exit(ApplicationManager *appMan, int *state);

extern const ApplicationManagerTemplate gMailAppArgsTemplate;

MailAppArgs *MailAppArgs_New_Write(SaveData *saveData, enum MailContext context, u8 partySlot, u8 mailType, enum HeapID heapID);

MailAppArgs *MailAppArgs_New_ReadFromMailbox(SaveData *saveData, enum MailContext context, u16 mailboxSlot, enum HeapID heapID);

MailAppArgs *MailAppArgs_New_ReadHeld(SaveData *saveData, Pokemon *mon, enum HeapID heapID);

MailAppArgs *MailAppArgs_New_Check(SaveData *saveData, u8 mailType, enum HeapID heapID);

BOOL MailApp_WasMailWritten(MailAppArgs *args);

BOOL MailApp_CopyWrittenMailToMailboxSlot(MailAppArgs *args, enum MailContext context, u8 slot);

BOOL MailApp_AddWrittenMailToMon(MailAppArgs *args, Pokemon *mon);

void MailAppArgs_Free(MailAppArgs *args);

int Mail_TransferFromMonToMailbox(Mailbox *mailbox, Pokemon *mon, enum HeapID heapID)
{
    int item = ITEM_NONE;
    int slot = Mail_GetEmptyMailSlot(mailbox, MAIL_CONTEXT_MAILBOX);

    if (slot == -1) {
        return -1;
    }

    Mail *mail = Mail_New(heapID);

    Pokemon_GetValue(mon, 0xa9, mail);
    Mailbox_CopyMailToSlot(mailbox, MAIL_CONTEXT_MAILBOX, slot, mail);
    Mail_Reset(mail);
    Pokemon_SetValue(mon, 0xa9, mail);
    Pokemon_SetValue(mon, MON_DATA_HELD_ITEM, &item);
    Heap_Free(mail);

    return slot;
}

int Mail_TransferFromMailboxToMon(Mailbox *mailbox, u16 slot, Pokemon *mon, enum HeapID heapID)
{
    int item = ITEM_NONE;
    Mail *mail = Mailbox_CopyMailAtSlot(mailbox, MAIL_CONTEXT_MAILBOX, slot, heapID);

    if (mail == NULL) {
        return -1;
    }

    item = Item_ForMailType(Mail_GetMailType(mail));

    Pokemon_SetValue(mon, 0xa9, mail);
    Pokemon_SetValue(mon, MON_DATA_HELD_ITEM, &item);
    AllocFail(mailbox, MAIL_CONTEXT_MAILBOX, slot);
    Heap_Free(mail);

    return slot;
}

MailViewerAppArgs *MailViewerAppArgs_New(Mail *mail, enum HeapID heapID);

void MailViewerAppArgs_Free(MailViewerAppArgs *args);

void Mail_UpdateFromViewerArgs(Mail *mail, MailViewerAppArgs *args);

BOOL MailApp_RunSubApplication(ApplicationManager **appManPtr);

BOOL MailApp_Init(ApplicationManager *appMan, int *state);

BOOL MailApp_Main(ApplicationManager *appMan, int *state);

BOOL MailApp_Exit(ApplicationManager *appMan, int *state);
