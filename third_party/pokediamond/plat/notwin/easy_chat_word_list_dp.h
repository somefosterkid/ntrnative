#ifndef DP_NOTWIN_EASY_CHAT_WORD_LIST_DP_H
#define DP_NOTWIN_EASY_CHAT_WORD_LIST_DP_H

/* n4e: D/P easy chat word-group table (Platinum easy_chat_word_list.c sGroupData, static there; D/P data in arm9/asm/unk_02088F0C.s).
 * length is signed in D/P (its readers compare it with signed branches). */
#include "easy_chat_word_list.h"

#define EASY_CHAT_DP_TRADE_GROUPS 5

typedef u32 (*EasyChatProcessWordsFuncDP)(EasyChatWordList *wordList, const u16 *words, u32 length, u16 *outList);

typedef struct EasyChatWordGroupDP {
    EasyChatProcessWordsFuncDP processFunc;
    const u16 *words;
    int length;
} EasyChatWordGroupDP;

extern const EasyChatWordGroupDP sGroupData[];
/* the EASY_CHAT_DP_TRADE_GROUPS group IDs sub_02089368 / sub_02089394 walk */
extern const u8 UNK_020FF2FC[EASY_CHAT_DP_TRADE_GROUPS];

#endif /* DP_NOTWIN_EASY_CHAT_WORD_LIST_DP_H */
