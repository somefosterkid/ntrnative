#ifndef POKEDIAMOND_SEALS_H
#define POKEDIAMOND_SEALS_H

#include "heap.h"
#include "mail_message.h"
#include "save.h"

#include "../layer/mail_icon_data.h"

#include "../layer/mail.h"
typedef struct Mail Mail;

struct Mail *Mail_New(enum HeapID heapID);

void Mail_Init(struct Mail *mail);
BOOL Mail_TypeIsValid(struct Mail *mail);
struct Mail *Mail_New(enum HeapID heapID);
void Mail_Copy(const struct Mail *src, struct Mail *dest);
void Mail_SetNewMessageDetails(struct Mail *mail, u8 type, u8 monIdx, struct SaveData *save);
u32 Mail_GetOTID(struct Mail *mail);
u16 *Mail_GetAuthorNamePtr(struct Mail *mail);
u8 Mail_GetAuthorGender(struct Mail *mail);
u8 Mail_GetType(struct Mail *mail);
void Mail_SetType(struct Mail *mail, u8 type);
u8 Mail_GetLanguage(struct Mail *mail);
u8 Mail_GetVersion(struct Mail *mail);
u16 Mail_GetAttrFromUnk18Array(struct Mail *mail, u32 idx, u32 attr);
struct EasyChatSentence *Mail_GetUnk20Array(struct Mail *mail, u32 idx);
void Mail_CopyToUnk20Array(struct Mail *mail, const struct EasyChatSentence *src, u32 idx);
struct Mail *Save_Mailbox_Get(struct SaveData *save);
u32 Save_Mailbox_sizeof(void);
void Save_Mailbox_Init(struct Mail *mail);
s32 Mailbox_GetFirstEmptySlotIdx(struct Mail *mail, BOOL r1);
void Mailbox_DeleteSlotI(struct Mail *mail, BOOL r1, s32 idx);
void Mailbox_CopyMailToSlotI(struct Mail *mail, BOOL r1, s32 idx, const struct Mail *src);
s32 Mailbox_CountMessages(struct Mail *mail, BOOL r1);
struct Mail *Mailbox_AllocAndFetchMailI(struct Mail *mail, BOOL r1, s32 idx, enum HeapID heapID);
void Mailbox_FetchMailIToBuffer(struct Mail *mail, BOOL r1, s32 idx, struct Mail *dest);
s32 MailArray_GetFirstEmptySlotIdx(struct Mail *mail, s32 count);
s32 MailArray_CountMessages(struct Mail *mail, s32 count);
struct Mail *Mailbox_GetPtrToSlotI(struct Mail *mail, BOOL r1, s32 idx);

#endif // POKEDIAMOND_SEALS_H
