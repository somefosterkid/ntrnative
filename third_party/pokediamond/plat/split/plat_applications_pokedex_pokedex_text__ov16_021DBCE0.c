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

#define MEISTER_SPECIES_COUNT 14 // D/P: GetMeisterSpeciesIdx() of a species without foreign entries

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

s32 GetMeisterSpeciesIdx(u32 species);

static inline BOOL ValidLanguage(int species, int languageIndex)
{
    if ((species == MEISTER_SPECIES_COUNT) && (languageIndex != NUM_LANGUAGES)) {
        return FALSE;
    }

    return TRUE;
}

static inline int LanguageIndex_Guarded(int languageIndex)
{
    GF_ASSERT(languageIndex < NUM_LANGUAGES);
    return (languageIndex == LI_ENGLISH) ? NUM_LANGUAGES : languageIndex;
}

void GetLanguageIndex(int species, int language, int *dexNum, int *languageIndexUnguarded, int *languageIndex)
{
    *languageIndexUnguarded = PokedexLanguage_LanguageToIndex(language);

    GF_ASSERT(*languageIndexUnguarded < NUM_LANGUAGES);

    *dexNum = GetMeisterSpeciesIdx(species);
    *languageIndex = LanguageIndex_Guarded(*languageIndexUnguarded);

    GF_ASSERT(ValidLanguage(*dexNum, *languageIndex));
}
