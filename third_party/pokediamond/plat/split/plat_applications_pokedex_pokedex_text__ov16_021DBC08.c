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

String *PokedexText_Category(int species, int language, enum HeapID heapID)
{
    int dexNum;
    int languageIndex_unguarded;
    int index;
    int bankID;

    GetLanguageIndex(species, language, &dexNum, &languageIndex_unguarded, &index);

    if (index == NUM_LANGUAGES) {
        index = species;
        bankID = 621; // D/P: species category, local language
    } else {
        index = index + dexNum * NUM_LANGUAGES;
        bankID = 623; // D/P: species category, Meister species x language
    }

    return LoadMessage(bankID, index, heapID);
}
