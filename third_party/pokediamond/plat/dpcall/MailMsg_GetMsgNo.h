/* aliasfix (rn1): D/P `MailMsg_GetMsgNo` is NOT Platinum `EasyChatSentence_GetID` (pair audit: none). Platinum's prototype of EasyChatSentence_GetID under the D/P name; ONE copy for every piece. */
#ifndef DPCALL_MAILMSG_GETMSGNO_H
#define DPCALL_MAILMSG_GETMSGNO_H

#include "easy_chat_sentence.h"

u32 MailMsg_GetMsgNo(const EasyChatSentence *sentence);

#endif
