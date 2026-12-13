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

void EasyChatWordList_InitGroups(EasyChatWordList *wordList);
u32 EasyChatWordList_ProcessPokemon(EasyChatWordList *wordList, const u16 *words, u32 length, u16 *outList);
u32 EasyChatWordList_ProcessMoves(EasyChatWordList *wordList, const u16 *words, u32 length, u16 *outList);
u32 EasyChatWordList_ProcessToughWords(EasyChatWordList *wordList, const u16 *words, u32 length, u16 *outList);
u32 EasyChatWordList_ProcessGreetings(EasyChatWordList *wordList, const u16 *words, u32 length, u16 *outList);
u32 EasyChatWordList_ProcessGeneric(EasyChatWordList *wordList, const u16 *words, u32 length, u16 *outList);
void EasyChatWordList_InitAlphabetical(EasyChatWordList *wordList);
u32 EasyChatWordList_ProcessAlphabetical(EasyChatWordList *wordList, const u16 *words, u16 *outList, u32 outListIndex);

EasyChatWordList *EasyChatWordList_New(enum HeapID heapID, const EasyChatArgs *easyChatArgs)
{
    EasyChatWordList *wordList = Heap_Alloc(heapID, sizeof(EasyChatWordList));
    wordList->easyChatArgs = easyChatArgs;
    wordList->wordLoader = EasyChatWordLoader_New(heapID);

    for (int i = 0; i < ADDED_WORD_BITS_SIZE; i++) {
        wordList->addedWordBits[i] = 0;
    }

    EasyChatWordList_InitGroups(wordList);
    EasyChatWordList_InitAlphabetical(wordList);

    return wordList;
}

void EasyChatWordList_Free(EasyChatWordList *wordList)
{
    if (wordList) {
        EasyChatWordLoader_Free(wordList->wordLoader);
        Heap_Free(wordList);
    }
}

typedef u32 (*ProcessWordsFunc)(EasyChatWordList *wordList, const u16 *words, u32 length, u16 *outList);

extern const struct {
    ProcessWordsFunc processFunc;
    const u16 *words;
    u32 length;
} sGroupData[];

void EasyChatWordList_InitGroups(EasyChatWordList *wordList)
{
    for (int i = 0, total = 0; i < EASY_CHAT_GROUP_COUNT; i++) {
        wordList->groupStartIndices[i] = total;
        wordList->groupWordCounts[i] = sGroupData[i].processFunc(wordList, sGroupData[i].words, sGroupData[i].length, &wordList->wordsByGroup[total]);
        total += wordList->groupWordCounts[i];
    }
}

static inline void EasyChatWordList_FlagWordAsAdded(EasyChatWordList *wordList, u32 word)
{
    wordList->addedWordBits[word >> 3] |= (1 << (word & 7));
}

static inline BOOL EasyChatWordList_WasWordAddedToGroup(const EasyChatWordList *wordList, u32 word)
{
    return (wordList->addedWordBits[word >> 3] & (1 << (word & 7))) != 0;
}

u32 EasyChatWordList_ProcessPokemon(EasyChatWordList *wordList, const u16 *words, u32 length, u16 *outList)
{
    u32 total = 0;
    const Pokedex *pokedex = EasyChatArgs_GetPokedex(wordList->easyChatArgs);

    for (u32 i = 0; i < length; i++) {
        if (Pokedex_HasSeenSpecies(pokedex, words[i])) {
            EasyChatWordList_FlagWordAsAdded(wordList, words[i]);
            *outList++ = words[i];
            total++;
        }
    }

    return total;
}

u32 EasyChatWordList_ProcessMoves(EasyChatWordList *wordList, const u16 *words, u32 length, u16 *outList)
{
    if (EasyChatArgs_IsGameCompleted(wordList->easyChatArgs)) {
        for (u32 i = 0; i < length; i++) {
            EasyChatWordList_FlagWordAsAdded(wordList, *words);
            *outList++ = *words++;
        }

        return length;
    } else {
        return 0;
    }
}

u32 EasyChatWordList_ProcessToughWords(EasyChatWordList *wordList, const u16 *words, u32 length, u16 *outList);

u32 EasyChatWordList_ProcessGreetings(EasyChatWordList *wordList, const u16 *words, u32 length, u16 *outList);

u32 EasyChatWordList_ProcessGeneric(EasyChatWordList *wordList, const u16 *words, u32 length, u16 *outList);

void EasyChatWordList_InitAlphabetical(EasyChatWordList *wordList);

u32 EasyChatWordList_ProcessAlphabetical(EasyChatWordList *wordList, const u16 *words, u16 *outList, u32 outListIndex);

u32 EasyChatWordList_GetGroupWordCount(const EasyChatWordList *wordList, u32 group);

void EasyChatWordList_GetStringByGroupIndex(const EasyChatWordList *wordList, u32 group, u32 index, String *out);

u16 EasyChatWordList_GetWordByGroupIndex(const EasyChatWordList *wordList, u32 group, u32 index);

u32 EasyChatWordList_GetLetterWordCount(const EasyChatWordList *wordList, u32 letter);

void EasyChatWordList_GetStringByLetterIndex(const EasyChatWordList *wordList, u32 letter, u32 index, String *out);

u16 EasyChatWordList_GetWordByLetterIndex(const EasyChatWordList *wordList, u32 letter, u32 index);
