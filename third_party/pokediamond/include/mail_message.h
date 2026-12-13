#ifndef POKEDIAMOND_MAIL_MESSAGE_H
#define POKEDIAMOND_MAIL_MESSAGE_H

#include "heap.h"

#include "../layer/easy_chat_sentence.h"

#define MAILMSG_BANK_NONE  (0xFFFF)
#define MAILMSG_FIELDS_MAX (2)

void MailMsg_Init(struct EasyChatSentence *mailMsg);
void MailMsg_Init_WithBank(struct EasyChatSentence *mailMsg, u16 bank);
void MailMsg_Init_Default(struct EasyChatSentence *mailMsg);
void MailMsg_Init_FromTemplate(struct EasyChatSentence *mailMsg, u32 a1);
struct String *MailMsg_GetExpandedString(struct EasyChatSentence *mailMsg, enum HeapID heapID);
struct String *MailMsg_GetRawString(struct EasyChatSentence *mailMsg, enum HeapID heapID);
BOOL MailMsg_IsInit(struct EasyChatSentence *mailMsg);
BOOL MailMsg_AllFieldsAreInit(struct EasyChatSentence *mailMsg);
u32 MailMsg_NumFields(u16 bank, u16 num);
u16 MailMsg_GetFieldI(struct EasyChatSentence *mailMsg, u32 a1);
u16 MailMsg_GetMsgBank(struct EasyChatSentence *mailMsg);
u16 MailMsg_GetMsgNo(struct EasyChatSentence *mailMsg);
BOOL MailMsg_Compare(const struct EasyChatSentence *mailMsg, const struct EasyChatSentence *a1);
void MailMsg_Copy(struct EasyChatSentence *mailMsg, const struct EasyChatSentence *a1);
u32 MailMsg_NumMsgsInBank(u16 bank);
void MailMsg_SetMsgBankAndNum(struct EasyChatSentence *mailMsg, u16 bank, u16 num);
void MailMsg_SetFieldI(struct EasyChatSentence *mailMsg, u32 idx, u16 word);
void MailMsg_SetTrailingFieldsEmpty(struct EasyChatSentence *mailMsg);

#endif // POKEDIAMOND_MAIL_MESSAGE_H
