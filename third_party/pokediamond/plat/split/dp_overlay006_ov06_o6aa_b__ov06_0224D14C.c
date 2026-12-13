#include <nitro.h>

#include "trainer_info.h"

s32 GetDuplicateWordNum(u16 word);
u16 RemapDuplicateWord(u16 word, s32 target);
s32 ov06_0224D03C(u16 trainerID, u16 word1, u16 word2, u16 word3, u16 word4);

s32 ov06_0224D14C(const TrainerInfo *trainerInfo, u16 word1, u16 word2, u16 word3, u16 word4)
{
    u8 i, j, k, l;
    u8 num1, num2, num3, num4;
    u16 trainerID;
    u16 w1, w2, w3;
    s32 result;

    num1 = GetDuplicateWordNum(word1) + 1;
    num2 = GetDuplicateWordNum(word2) + 1;
    num3 = GetDuplicateWordNum(word3) + 1;
    num4 = GetDuplicateWordNum(word4) + 1;
    trainerID = TrainerInfo_ID_LowHalf(trainerInfo);

    for (i = 0; i < num1; i++) {
        for (j = 0; j < num2; j++) {
            for (k = 0; k < num3; k++) {
                for (l = 0; l < num4; l++) {
                    w1 = RemapDuplicateWord(word1, i);
                    w2 = RemapDuplicateWord(word2, j);
                    w3 = RemapDuplicateWord(word3, k);
                    result = ov06_0224D03C(trainerID, w1, w2, w3, RemapDuplicateWord(word4, l));

                    if (result != -1) {
                        return result;
                    }
                }
            }
        }
    }

    return -1;
}
