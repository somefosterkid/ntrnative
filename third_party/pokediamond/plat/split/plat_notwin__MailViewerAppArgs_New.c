/* MailViewerAppArgs_New: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (Platinum MailViewerAppArgs_New with the D/P 3-argument icon getter (no Platinum form icons)), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/easy_chat/defs.h"
#include "applications/mail.h"
#include "constants/heap.h"
#include "constants/string.h"
#include "easy_chat_sentence.h"
#include "heap.h"
#include "inlines.h"
#include "mail.h"
#include "string_gf.h"

#include "applications/mail.h"
#include "mail.h"
#include "heap.h"
#include "string_gf.h"
#include "easy_chat_sentence.h"
#include "constants/string.h"
/* D/P Mail_GetIconData: no Platinum form-icon argument */
u16 Mail_GetAttrFromUnk18Array(const Mail *mail, u8 index, enum MailIconDataType type);

MailViewerAppArgs *MailViewerAppArgs_New(Mail *mail, enum HeapID heapID)
{
    MailViewerAppArgs *args = Heap_Alloc(heapID, sizeof(MailViewerAppArgs));
    MI_CpuClear8(args, sizeof(MailViewerAppArgs));

    args->writeMode = FALSE;
    args->trainerID = Mail_GetTrainerID(mail);
    args->trainerName = String_Init(TRAINER_NAME_LEN + 1, heapID);

    String_CopyChars(args->trainerName, Mail_GetTrainerName(mail));

    args->mailType = Mail_GetMailType(mail);
    args->language = Mail_GetLanguage(mail);
    args->gameVersion = Mail_GetGameVersion(mail);

    for (u16 i = 0; i < MAIL_MAX_ICONS; i++) {
        args->iconData[i].asValue = Mail_GetAttrFromUnk18Array(mail, i, ICON_DATA_VALUE);
    }

    for (u16 i = 0; i < MAIL_MAX_SENTENCES; i++) {
        EasyChatSentence_Copy(&args->sentences[i], Mail_GetSentence(mail, i));
    }

    return args;
}
