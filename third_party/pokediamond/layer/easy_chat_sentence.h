#ifndef LAYER_EASY_CHAT_SENTENCE_H
#define LAYER_EASY_CHAT_SENTENCE_H

#include <nitro/types.h>

struct EasyChatSentence {
    /* 0x00 */ u16 type;
    /* 0x02 */ u16 id;
    /* 0x04 */ u16 words[2];
};

#endif // LAYER_EASY_CHAT_SENTENCE_H
