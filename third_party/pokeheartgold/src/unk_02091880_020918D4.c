#include "global.h"
#include "constants/heap.h"
#include "mail_misc.h"
#include "easy_chat.h"

struct EasyChatArgs;

struct EasyChatWordList;

struct EasyChatWordLoader;

enum EasyChatGroup {
    GROUP_POKEMON = 0,
    GROUP_POKEMON_2,
    GROUP_MOVE,
    GROUP_MOVE_2,
    GROUP_STATUS,
    GROUP_TRAINER,
    GROUP_PEOPLE,
    GROUP_GREETINGS,
    GROUP_LIFESTYLE,
    GROUP_FEELINGS,
    GROUP_TOUGH_WORDS,
    GROUP_UNION,
    EASY_CHAT_GROUP_COUNT,
    GROUP_MODE_CANCEL_INDEX = EASY_CHAT_GROUP_COUNT,
};

enum ABCModeChars {
    A = 0,
    B,
    C,
    D,
    E,
    F,
    G,
    H,
    I,
    J,
    K,
    L,
    M,
    N,
    O,
    P,
    Q,
    R,
    S,
    T,
    U,
    V,
    W,
    X,
    Y,
    Z,
    EXCLAMATION,
    ABC_MODE_CHAR_COUNT,
};

typedef struct EasyChatWordLoader EasyChatWordLoader;

typedef struct EasyChatWordList {
    const EasyChatArgs *easyChatArgs;
    EasyChatWordLoader *wordLoader;
    u32 groupWordCounts[EASY_CHAT_GROUP_COUNT];
    u32 groupStartIndices[EASY_CHAT_GROUP_COUNT];
    u16 wordsByGroup[((((((((((496 + 468) + 18) + 124) + 38) + 38) + 107) + 104) + 47) + 32) + 23)];
    u32 letterWordCounts[ABC_MODE_CHAR_COUNT];
    u32 letterStartIndices[ABC_MODE_CHAR_COUNT];
    u16 wordsByLetter[((((((((((496 + 468) + 18) + 124) + 38) + 38) + 107) + 104) + 47) + 32) + 23)];
    u8 addedWordBits[((((((((((((496 + 468) + 18) + 124) + 38) + 38) + 107) + 104) + 47) + 32) + 23) >> 3) + 1)];
} EasyChatWordList;

u32 ECMenuBuild_Pokemon(EasyChatWordList *wordList, const u16 *words, u32 length, u16 *outList);

u32 ECMenuBuild_Move(EasyChatWordList *wordList, const u16 *words, u32 length, u16 *outList);

u32 ECMenuBuild_TrendySayings(EasyChatWordList *wordList, const u16 *words, u32 length, u16 *outList);

u32 ECMenuBuild_Greetings(EasyChatWordList *wordList, const u16 *words, u32 length, u16 *outList);

u32 ECMenuBuild_Generic(EasyChatWordList *wordList, const u16 *words, u32 length, u16 *outList);

EasyChatWordList *sub_02091880(enum HeapID heapID, const EasyChatArgs *easyChatArgs);

extern const ECMenuSpec sECMenuSpecs[12];

#if defined(SDK_PORT) || defined(NONMATCHING)
extern const u16 sECMenu_Pokemon_AtoL[];
extern const u16 sECMenu_Pokemon_MtoZ[];
extern const u16 sECMenu_Move_AtoL[];
extern const u16 sECMenu_Move_MtoZ[];
extern const u16 sECMenu_TypesAndAbilities[];
extern const u16 sECMenu_People[];
extern const u16 sECMenu_Greetings[];
extern const u16 sECMenu_Lifestyle[];
extern const u16 sECMenu_Feelings[];
extern const u16 sECMenu_ToughWords[];
extern const u16 sECMenu_TrendySayings[];
extern const u16 sECMenu_Misc[];

const ECMenuSpec sECMenuSpecs[12] = {
    { ECMenuBuild_Pokemon, sECMenu_Pokemon_AtoL, 0xEB },
    { ECMenuBuild_Pokemon, sECMenu_Pokemon_MtoZ, 0x102 },
    { ECMenuBuild_Move, sECMenu_Move_AtoL, 0xDF },
    { ECMenuBuild_Move, sECMenu_Move_MtoZ, 0xF1 },
    { ECMenuBuild_Generic, sECMenu_TypesAndAbilities, 0x8A },
    { ECMenuBuild_Generic, sECMenu_People, 0x26 },
    { ECMenuBuild_Generic, sECMenu_Greetings, 0x21 },
    { ECMenuBuild_Greetings, sECMenu_Lifestyle, 0x66 },
    { ECMenuBuild_Generic, sECMenu_Feelings, 0x68 },
    { ECMenuBuild_Generic, sECMenu_ToughWords, 0x2F },
    { ECMenuBuild_TrendySayings, sECMenu_TrendySayings, 0x20 },
    { ECMenuBuild_Generic, sECMenu_Misc, 0x17 },
};
#endif

void sub_020918D4(EasyChatWordList *wordList);

void sub_020918D4(EasyChatWordList *wordList) {
    for (int i = 0, total = 0; i < EASY_CHAT_GROUP_COUNT; i++) {
        wordList->groupStartIndices[i] = total;
        wordList->groupWordCounts[i] = sECMenuSpecs[i].processFunc(wordList, sECMenuSpecs[i].words, sECMenuSpecs[i].length, &wordList->wordsByGroup[total]);
        total += wordList->groupWordCounts[i];
    }
}
