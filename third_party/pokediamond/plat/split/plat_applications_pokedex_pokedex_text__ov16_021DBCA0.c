#include "applications/pokedex/pokedex_text.h"

#include "constants/heap.h"
#include "constants/narc.h"
#include "constants/species.h"

#include "message.h"
#include "message_util.h"
#include "pokedex_language.h"
#include "string_gf.h"

enum LangIndex {
    LI_JAPANESE,
    LI_ENGLISH,
    LI_FRENCH,
    LI_GERMAN,
    LI_ITALIAN,
    LI_SPANISH
};

extern const u8 messageBankLanguageOrder[NUM_LANGUAGES];

static inline int LanguageIndex_Guarded(int languageIndex);
static inline BOOL ValidLanguage(int species, int languageIndex);
String *LoadMessage(int bankID, int entryID, enum HeapID heapID);
void GetLanguageIndex(int species, int language, int *dexNum, int *languageIndexUnguarded, int *languageIndex);

void PokedexText_Free(String *string);

int PokedexText_ForeignLanguage(int languageIndex);

String *PokedexText_NameNumber(int species, int language, enum HeapID heapID);

String *PokedexText_Category(int species, int language, enum HeapID heapID);

String *PokedexText_DexEntry(int species, int language, int entryOffset, enum HeapID heapID);

static inline BOOL ValidLanguage(int species, int languageIndex)
{
    if ((species > NATIONAL_DEX_COUNT) && (languageIndex != NUM_LANGUAGES)) {
        return FALSE;
    }

    return TRUE;
}

String *LoadMessage(int bankID, int entryID, enum HeapID heapID)
{
    MessageLoader *messageLoader = MessageLoader_Init(MSG_LOADER_LOAD_ON_DEMAND, NARC_INDEX_MSGDATA__PL_MSG, bankID, heapID);

    if (messageLoader) {
        String *string = String_Init(256, heapID);

        if (string) {
            MessageLoader_GetString(messageLoader, entryID, string);
        }

        MessageLoader_Free(messageLoader);
        return string;
    }

    return NULL;
}

void GetLanguageIndex(int species, int language, int *dexNum, int *languageIndexUnguarded, int *languageIndex);

static inline int LanguageIndex_Guarded(int languageIndex)
{
    GF_ASSERT(languageIndex < NUM_LANGUAGES);
    return (languageIndex == LI_ENGLISH) ? NUM_LANGUAGES : languageIndex;
}
