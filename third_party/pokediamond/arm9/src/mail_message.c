#include "mail_message.h"

#include "global.h"

#include "constants/easy_chat.h"

#include "msgdata/msg.naix"

#include "message_format.h"
#include "msgdata.h"
#include "string_control_code.h"

struct UnkStruct_020ED556 {
    u8 unk_0;
    u8 unk_1;
    s16 unk_2;
    u16 unk_4;
    s16 unk_6;
    u16 unk_8;
};

extern u16 GetECWordIndexByPair(s16 bank, u16 num);

static const u16 sMessageBanks[] = {
    NARC_msg_narc_0397_bin,
    NARC_msg_narc_0399_bin,
    NARC_msg_narc_0395_bin,
    NARC_msg_narc_0396_bin,
    NARC_msg_narc_0398_bin
};

const struct UnkStruct_020ED556 UNK_020ED556[] = {
    { 0, 0, 0x184, 7,  -1, 0 },
    { 1, 0, 0x184, 33, -1, 0 },
    { 2, 0, 0x188, 10, -1, 0 },
    { 1, 4, 0x184, 1,  -1, 0 }
};

void MailMsg_Init(struct EasyChatSentence *mailMsg) {
    s32 i;
    mailMsg->type = MAILMSG_BANK_NONE;
    for (i = 0; i < 2; i++) {
        mailMsg->words[i] = EC_WORD_NULL;
    }
}

void MailMsg_Init_WithBank(struct EasyChatSentence *mailMsg, u16 bank) {
    s32 i;
    mailMsg->type = bank;
    mailMsg->id = 0;
    for (i = 0; i < MAILMSG_FIELDS_MAX; i++) {
        mailMsg->words[i] = EC_WORD_NULL;
    }
}

void MailMsg_Init_Default(struct EasyChatSentence *mailMsg) {
    MailMsg_Init_WithBank(mailMsg, 4);
    mailMsg->id = 5;
}

void MailMsg_Init_FromTemplate(struct EasyChatSentence *mailMsg, u32 a1) {
    GF_ASSERT(a1 < 4);
    if (a1 < 4) {
        MailMsg_Init_WithBank(mailMsg, UNK_020ED556[a1].unk_0);
        mailMsg->id = UNK_020ED556[a1].unk_1;
        if (UNK_020ED556[a1].unk_2 != -1) {
            mailMsg->words[0] = GetECWordIndexByPair(UNK_020ED556[a1].unk_2, UNK_020ED556[a1].unk_4);
        }
        if (UNK_020ED556[a1].unk_6 != -1) {
            mailMsg->words[1] = GetECWordIndexByPair(UNK_020ED556[a1].unk_6, UNK_020ED556[a1].unk_8);
        }
    }
}

struct String *MailMsg_GetExpandedString(struct EasyChatSentence *mailMsg, enum HeapID heapID) {
    s32 i;
    MessageFormat *messageFormat = MessageFormat_New(heapID);
    struct MsgData *msgData;
    struct String *ret;
    for (i = 0; i < MAILMSG_FIELDS_MAX; i++) {
        if (mailMsg->words[i] == EC_WORD_NULL) {
            break;
        }
        BufferECWord(messageFormat, (u32)i, mailMsg->words[i]);
    }
    msgData = NewMsgDataFromNarc(MSGDATA_LOAD_LAZY, NARC_MSGDATA_MSG, sMessageBanks[mailMsg->type], heapID);
    ret = ReadMsgData_ExpandPlaceholders(messageFormat, msgData, mailMsg->id, heapID);
    DestroyMsgData(msgData);
    MessageFormat_Delete(messageFormat);
    return ret;
}

struct String *MailMsg_GetRawString(struct EasyChatSentence *mailMsg, enum HeapID heapID) {
    return ReadMsgData_NewNarc_NewString(NARC_MSGDATA_MSG, sMessageBanks[mailMsg->type], mailMsg->id, heapID);
}

BOOL MailMsg_IsInit(struct EasyChatSentence *mailMsg) {
    return mailMsg->type != MAILMSG_BANK_NONE;
}

BOOL MailMsg_AllFieldsAreInit(struct EasyChatSentence *mailMsg) {
    s32 i;
    u32 n = MailMsg_NumFields(mailMsg->type, mailMsg->id);
    for (i = 0; i < n; i++) {
        if (mailMsg->words[i] == EC_WORD_NULL) {
            return FALSE;
        }
    }
    return TRUE;
}

u32 MailMsg_NumFields(u16 bank, u16 num) {
    struct String *str;
    const u16 *cstr;
    u32 count;
    GF_ASSERT(bank < NELEMS(sMessageBanks));
    GF_ASSERT(num < MailMsg_NumMsgsInBank(bank));
    str = ReadMsgData_NewNarc_NewString(NARC_MSGDATA_MSG, sMessageBanks[bank], num, HEAP_ID_DEFAULT);
    cstr = String_c_str(str);
    count = 0;
    while (*cstr != EOS) {
        if (*cstr == EXT_CTRL_CODE_BEGIN) {
            if (MsgArray_ControlCodeIsStrVar(cstr)) {
                count++;
            }
            cstr = MsgArray_SkipControlCode(cstr);
        } else {
            cstr++;
        }
    }
    String_Delete(str);
    return count;
}

u16 MailMsg_GetFieldI(struct EasyChatSentence *mailMsg, u32 a1) {
    return mailMsg->words[a1];
}

u16 MailMsg_GetMsgBank(struct EasyChatSentence *mailMsg) {
    return mailMsg->type;
}

u16 MailMsg_GetMsgNo(struct EasyChatSentence *mailMsg) {
    return mailMsg->id;
}

BOOL MailMsg_Compare(const struct EasyChatSentence *mailMsg, const struct EasyChatSentence *a1) {
    s32 i;
    if (mailMsg->type != a1->type || mailMsg->id != a1->id) {
        return FALSE;
    }
    for (i = 0; i < MAILMSG_FIELDS_MAX; i++) {
        if (mailMsg->words[i] != a1->words[i]) {
            return FALSE;
        }
    }
    return TRUE;
}

void MailMsg_Copy(struct EasyChatSentence *mailMsg, const struct EasyChatSentence *a1) {
    *mailMsg = *a1;
}

u32 MailMsg_NumMsgsInBank(u16 bank) {
    return (u32)((bank < NELEMS(sMessageBanks)) ? 20 : 0);
}

void MailMsg_SetMsgBankAndNum(struct EasyChatSentence *mailMsg, u16 bank, u16 num) {
    GF_ASSERT(bank < NELEMS(sMessageBanks));
    mailMsg->type = bank;
    mailMsg->id = num;
}

void MailMsg_SetFieldI(struct EasyChatSentence *mailMsg, u32 idx, u16 word) {
    GF_ASSERT(idx < MAILMSG_FIELDS_MAX);
    mailMsg->words[idx] = word;
}

void MailMsg_SetTrailingFieldsEmpty(struct EasyChatSentence *mailMsg) {
    u32 n;
    for (n = MailMsg_NumFields(mailMsg->type, mailMsg->id); n < MAILMSG_FIELDS_MAX; n++) {
        mailMsg->words[n] = EC_WORD_NULL;
    }
}
