/* sub_02089368: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/easy_chat_word_list_dp.h"

u32 sub_02089368(void)
{
    u32 i, total;

    for (i = 0, total = 0; i < EASY_CHAT_DP_TRADE_GROUPS; i++) {
        total += sGroupData[UNK_020FF2FC[i]].length;
    }

    return total;
}
