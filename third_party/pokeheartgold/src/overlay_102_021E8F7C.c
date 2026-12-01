#include "global.h"
#include "overlay_102_app_021e937c.h"
#include "mail_message.h"
#include "overlay_102_easy_chat_app.h"

enum EasyChatType {
    EASY_CHAT_TYPE_ONE_WORD = 0,
    EASY_CHAT_TYPE_TWO_WORDS,
    EASY_CHAT_TYPE_SENTENCE,
};

u8 ov102_021E8F7C(const EasyChatApp *easyChatApp) {
    return easyChatApp->mode;
}

u16 ov102_021E8F84(const EasyChatApp *easyChatApp) {
    return MailMsg_GetMsgBank(&easyChatApp->sentence);
}

u16 ov102_021E8F90(const EasyChatApp *easyChatApp, int slot) {
    if (easyChatApp->type == EASY_CHAT_TYPE_SENTENCE) {
        return MailMsg_GetFieldI(&easyChatApp->sentence, slot);
    } else {
        return easyChatApp->words[slot];
    }
}

String *ov102_021E8FA8(EasyChatApp *easyChatApp, enum HeapID heapID) {
    return MailMsg_GetRawString(&easyChatApp->sentence, heapID);
}

u32 ov102_021E8FB4(EasyChatApp *easyChatApp) {
    return ov102_021E7A0C(&easyChatApp->unk_64);
}

u16 ov102_021E8FC0(const EasyChatApp *easyChatApp) {
    return easyChatApp->currentWordSlot;
}

u16 ov102_021E8FC8(const EasyChatApp *easyChatApp) {
    return easyChatApp->unk_4C;
}

u16 ov102_021E8FD0(const EasyChatApp *easyChatApp) {
    return easyChatApp->categoryCursorPos;
}
