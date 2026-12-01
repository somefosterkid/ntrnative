#include "global.h"

#include "pokemon_types_def.h"

/* HDR-OVERLAY {"MailMsg_SetMsgBankAndNum": {"file": "include/mail_message.h", "new": "void MailMsg_SetMsgBankAndNum(MailMessage *mailMessage, s16 msg_bank, u16 msg_no);", "old": "void MailMsg_SetMsgBankAndNum(MailMessage *mailMessage, u16 msg_bank, u16 msg_no);"}} */
#define MailMsg_SetMsgBankAndNum MailMsg_SetMsgBankAndNum__hdr

/* HDR-OVERLAY defines done */
#include "mail_message.h"

/* HDR-OVERLAY end */
#undef MailMsg_SetMsgBankAndNum

#if defined(SDK_PORT) || defined(NONMATCHING)
void MailMsg_SetMsgBankAndNum(MailMessage *mailMessage, u16 msg_bank, u16 msg_no);
#else
void MailMsg_SetMsgBankAndNum(MailMessage *mailMessage, s16 msg_bank, u16 msg_no);
#endif
#include "overlay_102_easy_chat_app.h"


void ov102_021E7968(UnkStruct_ov20_021D0F64 *arg0, MailMessage *arg1) {
    arg0->unk_02 = (s8)(arg0->unk_02 + 1);
    if ((s32) arg0->unk_02 >= (s32) arg0->unk_03) {
        arg0->unk_02 = 0;
        arg0->unk_00 = (s16)(arg0->unk_00 + 1);
        if ((s32) arg0->unk_00 >= 5) {
            arg0->unk_00 = 0;
        }
    }
    MailMsg_SetMsgBankAndNum(arg1, (s16) arg0->unk_00, (u16) arg0->unk_02);
}


void ov102_021E79A0(UnkStruct_ov20_021D0F64 *arg0, MailMessage *arg1) {
    arg0->unk_02 = (s8)(arg0->unk_02 - 1);
    if ((s32) arg0->unk_02 < 0) {
        arg0->unk_00 = (s16)(arg0->unk_00 - 1);
        if ((s32) arg0->unk_00 < 0) {
            arg0->unk_00 = 4;
        }
        arg0->unk_02 = (s8)(arg0->unk_03 - 1);
    }
    MailMsg_SetMsgBankAndNum(arg1, (s16) arg0->unk_00, (u16) arg0->unk_02);
}
