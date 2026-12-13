/* EasyChatWordList_ProcessToughWords: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (Platinum EasyChatWordList_ProcessToughWords, D/P tough-words bank 0x189), matched to the D/P asm by tools/dp/dpmatch.py */
#include "easy_chat_args.h"
#include "easy_chat_word_list.h"
#include "easy_chat_words.h"

#include "easy_chat_args.h"
#include "easy_chat_word_list.h"
#include "easy_chat_words.h"
const UnlockedEasyChatWords *sub_0208541C(const EasyChatArgs *args);
u16 GetECWordIndexByPair(u32 bankID, u32 bankEntry);
BOOL Save_EasyChat_GetTrendySayingFlag(const UnlockedEasyChatWords *unlockedWords, int bankEntry);

u32 EasyChatWordList_ProcessToughWords(EasyChatWordList *wordList, const u16 *words, u32 length, u16 *outList)
{
    const UnlockedEasyChatWords *unlockedWords = sub_0208541C(wordList->easyChatArgs);
    u32 i, total;
    u16 baseWord = GetECWordIndexByPair(0x189, 0);

    for (i = 0, total = 0; i < length; i++) {
        if (Save_EasyChat_GetTrendySayingFlag(unlockedWords, words[i] - baseWord)) {
            wordList->addedWordBits[(u32)words[i] >> 3] |= (1 << (words[i] & 7));
            *outList++ = words[i];
            total++;
        }
    }

    return total;
}
