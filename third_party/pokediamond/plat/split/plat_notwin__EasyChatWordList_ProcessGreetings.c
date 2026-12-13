/* EasyChatWordList_ProcessGreetings: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (Platinum EasyChatWordList_ProcessGreetings (twinpatch const-only), D/P greetings bank 0x186 / 5 language greetings), matched to the D/P asm by tools/dp/dpmatch.py */
#include "easy_chat_args.h"
#include "easy_chat_word_list.h"
#include "easy_chat_words.h"

#include "easy_chat_args.h"
#include "easy_chat_word_list.h"
#include "easy_chat_words.h"
const UnlockedEasyChatWords *sub_0208541C(const EasyChatArgs *args);
u16 GetECWordIndexByPair(u32 bankID, u32 bankEntry);
BOOL Save_EasyChat_GetGreetingsFlag(const UnlockedEasyChatWords *unlockedWords, int bankEntry);
static inline void EasyChatWordList_FlagWordAsAdded(EasyChatWordList *wordList, u32 word)
{
    wordList->addedWordBits[word >> 3] |= (1 << (word & 7));
}

u32 EasyChatWordList_ProcessGreetings(EasyChatWordList *wordList, const u16 *words, u32 length, u16 *outList)
{
    const UnlockedEasyChatWords *unlockedWords = sub_0208541C(wordList->easyChatArgs);

    u16 baseWord = GetECWordIndexByPair(0x186, 0);
    u16 maxLanguageGreeting = baseWord + 5;
    u32 total = 0;

    for (u32 i = 0; i < length; i++) {
        if (words[i] >= baseWord && words[i] <= maxLanguageGreeting) {
            if (!Save_EasyChat_GetGreetingsFlag(unlockedWords, words[i] - baseWord)) {
                continue;
            }
        }

        EasyChatWordList_FlagWordAsAdded(wordList, words[i]);

        *outList++ = words[i];
        total++;
    }

    return total;
}
