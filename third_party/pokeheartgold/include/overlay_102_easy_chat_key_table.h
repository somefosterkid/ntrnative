#ifndef POKEHEARTGOLD_OVERLAY_102_EASY_CHAT_KEY_TABLE_H
#define POKEHEARTGOLD_OVERLAY_102_EASY_CHAT_KEY_TABLE_H

#include "global.h"

// ov102_021EC820: the 27 keyboard keys, 10 bytes each (asm/overlay_102_021E9090_021E9198_021EC6A8.s).
typedef struct EasyChatKey {
    u16 charcode;
    u8 x;
    u8 y;
    u8 up;
    u8 down;
    u8 left;
    u8 right;
    u8 top;
    u8 bottom;
} EasyChatKey;

#define EASY_CHAT_KEY_COUNT 27

extern const EasyChatKey ov102_021EC820[EASY_CHAT_KEY_COUNT];

#endif // POKEHEARTGOLD_OVERLAY_102_EASY_CHAT_KEY_TABLE_H
