#include "easy_chat_word_list.h"

#include <nitro.h>

#include "generated/abilities.h"
#include "generated/moves.h"
#include "generated/species.h"
#include "generated/text_banks.h"

#include "applications/easy_chat/defs.h"

#include "easy_chat_args.h"
#include "easy_chat_words.h"
#include "heap.h"
#include "pokedex.h"
#include "string_gf.h"

#include "res/text/bank/feelings.h"
#include "res/text/bank/greetings.h"
#include "res/text/bank/lifestyle_words.h"
#include "res/text/bank/people_words.h"
#include "res/text/bank/tough_words.h"
#include "res/text/bank/trainer_words.h"
#include "res/text/bank/union_words.h"

#define DUPLICATE_WORDS 0xFFFE

// clang-format off
extern const u16 sPokemonWords[236];

extern const u16 sPokemon2Words[259];

extern const u16 sMoveWords[224];

extern const u16 sMove2Words[242];

extern const u16 sStatusWords[139];

extern const u16 sTrainerWords[39];

extern const u16 sPeopleWords[34];

extern const u16 sGreetingWords[103];

extern const u16 sLifestyleWords[105];

extern const u16 sFeelingWords[48];

extern const u16 sToughWords[33];

extern const u16 sUnionWords[24];

extern const u16 sAWords[72];

extern const u16 sBWords[77];

extern const u16 sCWords[106];

extern const u16 sDWords[77];

extern const u16 sEWords[42];

extern const u16 sFWords[70];

extern const u16 sGWords[72];

extern const u16 sHWords[84];

extern const u16 sIWords[36];

extern const u16 sJWords[8];

extern const u16 sKWords[23];

extern const u16 sLWords[60];

extern const u16 sMWords[117];

extern const u16 sNWords[41];

extern const u16 sOWords[25];

extern const u16 sPWords[94];

extern const u16 sQWords[6];

extern const u16 sRWords[68];

extern const u16 sSWords[224];

extern const u16 sTWords[80];

extern const u16 sUWords[17];

extern const u16 sVWords[26];

extern const u16 sWWords[58];

extern const u16 sXWords[3];

extern const u16 sYWords[14];

extern const u16 sZWords[7];

extern const u16 sOtherWords[2];
// clang-format on

extern const u16 *const sWordsByAlphabet[];

static void EasyChatWordList_InitGroups(EasyChatWordList *wordList);
static u32 EasyChatWordList_ProcessPokemon(EasyChatWordList *wordList, const u16 *words, u32 length, u16 *outList);
static u32 EasyChatWordList_ProcessMoves(EasyChatWordList *wordList, const u16 *words, u32 length, u16 *outList);
u32 EasyChatWordList_ProcessToughWords(EasyChatWordList *wordList, const u16 *words, u32 length, u16 *outList);
u32 EasyChatWordList_ProcessGreetings(EasyChatWordList *wordList, const u16 *words, u32 length, u16 *outList);
u32 EasyChatWordList_ProcessGeneric(EasyChatWordList *wordList, const u16 *words, u32 length, u16 *outList);
void EasyChatWordList_InitAlphabetical(EasyChatWordList *wordList);
u32 EasyChatWordList_ProcessAlphabetical(EasyChatWordList *wordList, const u16 *words, u16 *outList, u32 outListIndex);

EasyChatWordList *EasyChatWordList_New(enum HeapID heapID, const EasyChatArgs *easyChatArgs);

void EasyChatWordList_Free(EasyChatWordList *wordList);

typedef u32 (*ProcessWordsFunc)(EasyChatWordList *wordList, const u16 *words, u32 length, u16 *outList);

static const struct {
    ProcessWordsFunc processFunc;
    const u16 *words;
    u32 length;
} sGroupData[] = {
    [GROUP_POKEMON] = { EasyChatWordList_ProcessPokemon, sPokemonWords, NELEMS(sPokemonWords) - 1 },
    [GROUP_POKEMON_2] = { EasyChatWordList_ProcessPokemon, sPokemon2Words, NELEMS(sPokemon2Words) - 1 },
    [GROUP_MOVE] = { EasyChatWordList_ProcessMoves, sMoveWords, NELEMS(sMoveWords) - 1 },
    [GROUP_MOVE_2] = { EasyChatWordList_ProcessMoves, sMove2Words, NELEMS(sMove2Words) - 1 },
    [GROUP_STATUS] = { EasyChatWordList_ProcessGeneric, sStatusWords, NELEMS(sStatusWords) - 1 },
    [GROUP_TRAINER] = { EasyChatWordList_ProcessGeneric, sTrainerWords, NELEMS(sTrainerWords) - 1 },
    [GROUP_PEOPLE] = { EasyChatWordList_ProcessGeneric, sPeopleWords, NELEMS(sPeopleWords) - 1 },
    [GROUP_GREETINGS] = { EasyChatWordList_ProcessGreetings, sGreetingWords, NELEMS(sGreetingWords) - 1 },
    [GROUP_LIFESTYLE] = { EasyChatWordList_ProcessGeneric, sLifestyleWords, NELEMS(sLifestyleWords) - 1 },
    [GROUP_FEELINGS] = { EasyChatWordList_ProcessGeneric, sFeelingWords, NELEMS(sFeelingWords) - 1 },
    [GROUP_TOUGH_WORDS] = { EasyChatWordList_ProcessToughWords, sToughWords, NELEMS(sToughWords) - 1 },
    [GROUP_UNION] = { EasyChatWordList_ProcessGeneric, sUnionWords, NELEMS(sUnionWords) - 1 },
};

void EasyChatWordList_InitGroups(EasyChatWordList *wordList);

static inline void EasyChatWordList_FlagWordAsAdded(EasyChatWordList *wordList, u32 word)
{
    wordList->addedWordBits[word >> 3] |= (1 << (word & 7));
}

static inline BOOL EasyChatWordList_WasWordAddedToGroup(const EasyChatWordList *wordList, u32 word)
{
    return (wordList->addedWordBits[word >> 3] & (1 << (word & 7))) != 0;
}

u32 EasyChatWordList_ProcessPokemon(EasyChatWordList *wordList, const u16 *words, u32 length, u16 *outList);

u32 EasyChatWordList_ProcessMoves(EasyChatWordList *wordList, const u16 *words, u32 length, u16 *outList);

u32 EasyChatWordList_ProcessToughWords(EasyChatWordList *wordList, const u16 *words, u32 length, u16 *outList);

u32 EasyChatWordList_ProcessGreetings(EasyChatWordList *wordList, const u16 *words, u32 length, u16 *outList);

u32 EasyChatWordList_ProcessGeneric(EasyChatWordList *wordList, const u16 *words, u32 length, u16 *outList);

void EasyChatWordList_InitAlphabetical(EasyChatWordList *wordList);

u32 EasyChatWordList_ProcessAlphabetical(EasyChatWordList *wordList, const u16 *words, u16 *outList, u32 outListIndex)
{
    u32 total = 0;

    while (*words != WORD_NONE) {
        if (*words == DUPLICATE_WORDS) {
            words++;
            u32 duplicateCount = *words++;

            for (u32 i = 0; i < duplicateCount; i++) {
                if (EasyChatWordList_WasWordAddedToGroup(wordList, words[i])) {
                    outList[outListIndex++] = words[i];
                    total++;
                    break;
                }
            }

            words += duplicateCount;
        } else {
            if (EasyChatWordList_WasWordAddedToGroup(wordList, *words)) {
                outList[outListIndex++] = *words;
                total++;
            }

            words++;
        }
    }

    return total;
}

u32 EasyChatWordList_GetGroupWordCount(const EasyChatWordList *wordList, u32 group)
{
    return wordList->groupWordCounts[group];
}

void EasyChatWordList_GetStringByGroupIndex(const EasyChatWordList *wordList, u32 group, u32 index, String *out)
{
    u32 startIndex = wordList->groupStartIndices[group];
    EasyChatWordLoader_GetString(wordList->wordLoader, wordList->wordsByGroup[startIndex + index], out);
}

u16 EasyChatWordList_GetWordByGroupIndex(const EasyChatWordList *wordList, u32 group, u32 index)
{
    u32 startIndex = wordList->groupStartIndices[group];
    return wordList->wordsByGroup[startIndex + index];
}

u32 EasyChatWordList_GetLetterWordCount(const EasyChatWordList *wordList, u32 letter)
{
    return wordList->letterWordCounts[letter];
}

void EasyChatWordList_GetStringByLetterIndex(const EasyChatWordList *wordList, u32 letter, u32 index, String *out)
{
    if (wordList->letterWordCounts[letter]) {
        u16 word = EasyChatWordList_GetWordByLetterIndex(wordList, letter, index);
        EasyChatWordLoader_GetString(wordList->wordLoader, word, out);
    }
}

u16 EasyChatWordList_GetWordByLetterIndex(const EasyChatWordList *wordList, u32 letter, u32 index)
{
    if (wordList->letterWordCounts[letter]) {
        u32 wordIndex = wordList->letterStartIndices[letter] + index;
        return wordList->wordsByLetter[wordIndex];
    } else {
        return WORD_NONE;
    }
}
