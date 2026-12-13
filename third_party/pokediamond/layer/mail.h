#ifndef LAYER_MAIL_H
#define LAYER_MAIL_H

#include <nitro/types.h>
#include "charcode.h"
#include "mail_icon_data.h"
#include "easy_chat_sentence.h"

struct Mail {
    /* 0x00 */ u32 trainerID;
    /* 0x04 */ u8 trainerGender;
    /* 0x05 */ u8 language;
    /* 0x06 */ u8 gameVersion;
    /* 0x07 */ u8 mailType;
    /* 0x08 */ charcode_t trainerName[8];
    /* 0x18 */ union MailIconData iconData[3];
    /* 0x1E */ u8 padding_1E[2];   /* plat: u16 platExclusiveFormIcons; */
    /* 0x20 */ struct EasyChatSentence sentences[3];
};

#endif // LAYER_MAIL_H
