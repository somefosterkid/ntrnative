#include "applications/easy_chat/abc_mode.h"

#include <nitro.h>

#include "constants/charcode.h"

#include "applications/easy_chat/defs.h"

#include "string_gf.h"

static const struct {
    charcode_t charcode;
    u8 x;
    u8 y;
    u8 up;
    u8 down;
    u8 left;
    u8 right;
    u8 top;
    u8 bottom;
} sABCModeChars[] = {
    { CHAR_A, 28, 12, EASY_CHAT_CANCEL, K, J, B, A, U },
    { CHAR_B, 44, 12, EASY_CHAT_CANCEL, L, A, C, B, V },
    { CHAR_C, 60, 12, EASY_CHAT_CANCEL, M, B, D, C, W },
    { CHAR_D, 76, 12, EASY_CHAT_CANCEL, N, C, E, D, X },
    { CHAR_E, 92, 12, EASY_CHAT_CANCEL, O, D, F, E, Y },
    { CHAR_F, 108, 12, EASY_CHAT_CANCEL, P, E, G, F, Z },
    { CHAR_G, 124, 12, EASY_CHAT_CANCEL, Q, F, H, G, Q },
    { CHAR_H, 140, 12, EASY_CHAT_CANCEL, R, G, I, H, R },
    { CHAR_I, 156, 12, EASY_CHAT_CANCEL, S, H, J, I, S },
    { CHAR_J, 172, 12, EASY_CHAT_CANCEL, T, I, A, J, EXCLAMATION },
    { CHAR_K, 28, 28, A, U, T, L, A, U },
    { CHAR_L, 44, 28, B, V, K, M, B, V },
    { CHAR_M, 60, 28, C, W, L, N, C, W },
    { CHAR_N, 76, 28, D, X, M, O, D, X },
    { CHAR_O, 92, 28, E, Y, N, P, E, Y },
    { CHAR_P, 108, 28, F, Z, O, Q, F, Z },
    { CHAR_Q, 124, 28, G, EASY_CHAT_CANCEL, P, R, G, Q },
    { CHAR_R, 140, 28, H, EASY_CHAT_CANCEL, Q, S, H, R },
    { CHAR_S, 156, 28, I, EASY_CHAT_CANCEL, R, T, I, S },
    { CHAR_T, 172, 28, J, EXCLAMATION, S, K, J, EXCLAMATION },
    { CHAR_U, 28, 44, K, EASY_CHAT_CANCEL, EXCLAMATION, V, A, U },
    { CHAR_V, 44, 44, L, EASY_CHAT_CANCEL, U, W, B, V },
    { CHAR_W, 60, 44, M, EASY_CHAT_CANCEL, V, X, C, W },
    { CHAR_X, 76, 44, N, EASY_CHAT_CANCEL, W, Y, D, X },
    { CHAR_Y, 92, 44, O, EASY_CHAT_CANCEL, X, Z, E, Y },
    { CHAR_Z, 108, 44, P, EASY_CHAT_CANCEL, Y, EXCLAMATION, F, Z },
    { CHAR_EXCLAMATION, 172, 44, T, EASY_CHAT_CANCEL, Z, U, J, EXCLAMATION }
};

u32 EasyChatABCMode_GetCharCount(void);

void EasyChatABCMode_GetCharCode(u32 index, String *out);

void EasyChatABCMode_GetCharPos(u32 index, u32 *outX, u32 *outY);

int EasyChatABCMode_GetCharAbove(u32 index);

int EasyChatABCMode_GetCharBelow(u32 index);

int EasyChatABCMode_GetCharToLeft(u32 index);

int EasyChatABCMode_GetCharToRight(u32 index);

int EasyChatABCMode_GetCharAtTopOfColumn(u32 index)
{
    GF_ASSERT(index < NELEMS(sABCModeChars));
    return sABCModeChars[index].top;
}

int EasyChatABCMode_GetCharAtBottomOfColumn(u32 index)
{
    GF_ASSERT(index < NELEMS(sABCModeChars));
    return sABCModeChars[index].bottom;
}
