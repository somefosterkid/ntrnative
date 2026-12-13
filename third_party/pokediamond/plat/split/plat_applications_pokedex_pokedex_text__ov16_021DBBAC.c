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

void PokedexText_Free(String *string)
{
    String_Free(string);
}
