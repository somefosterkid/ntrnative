#include "global.h"

#include "mail_message.h"
#include "overlay_102_easy_chat_app.h"


void ov102_021E7934(UnkStruct_ov20_021D0F64 *arg0, MailMessage *mailMessage) {
    s8 *new_var;
    s32 v0;
    arg0->unk_00 = MailMsg_GetMsgBank(mailMessage);
    arg0->unk_03 = 0x14;
    arg0->unk_02 = (s8)MailMsg_GetMsgNo(mailMessage);
    v0 = 0;
    do {
        new_var = &arg0->unk_04;
        v0 += 1;
        *new_var = (s8)(*new_var + arg0->unk_03);
    } while (v0 < 5);
}
