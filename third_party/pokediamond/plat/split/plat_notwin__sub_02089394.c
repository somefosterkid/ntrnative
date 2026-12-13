/* sub_02089394: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/easy_chat_word_list_dp.h"

int sub_02089394(u32 word)
{
    u32 i;
    int j, index;

    index = 0;
    for (i = 0; i < EASY_CHAT_DP_TRADE_GROUPS; i++) {
        const EasyChatWordGroupDP *group = &sGroupData[UNK_020FF2FC[i]];
        const u16 *words = group->words;
        int length = group->length;

        for (j = 0; j < length; j++) {
            if (word == words[j]) {
                return index;
            }
            index++;
        }
    }

    return -1;
}
