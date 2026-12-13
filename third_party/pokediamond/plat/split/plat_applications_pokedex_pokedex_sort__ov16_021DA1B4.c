#include "applications/pokedex/pokedex_sort.h"

#include <string.h>

#include "constants/heap.h"

#include "applications/pokedex/pokedex_sort_data.h"
#include "applications/pokedex/sorted_pokedex.h"
#include "applications/pokedex/species_caught_status.h"

#include "graphics.h"
#include "heap.h"
#include "pokedex.h"
#include "pokedex_data_index.h"
#include "pokedex_heightweight.h"
#include "pokedex_memory.h"
#include "string_gf.h"
#include "system.h"
#include "trainer_info.h"
#include "dpcall/Pokedex_GetGenderEntriesFlag.h"

#define NUMSTATFILES 11
#define BLANKSPACE   (NATIONAL_DEX_COUNT + 1)

enum PokedexDataSortIndex {
    PDSI_NATIONAL,
    PDSI_SINNOH,
    PDSI_ALPHABETICAL,
    PDSI_HEAVIEST,
    PDSI_LIGHTEST,
    PDSI_TALLEST,
    PDSI_SMALLEST,
    PDSI_ABC,
    PDSI_DEF,
    PDSI_GHI,
    PDSI_JKL,
    PDSI_MNO,
    PDSI_PQR,
    PDSI_STU,
    PDSI_VWX,
    PDSI_YZ,
    PDSI_NORMAL,
    PDSI_FIGHTING,
    PDSI_FLYING,
    PDSI_POISON,
    PDSI_GROUND,
    PDSI_ROCK,
    PDSI_BUG,
    PDSI_GHOST,
    PDSI_STEEL,
    PDSI_FIRE,
    PDSI_WATER,
    PDSI_GRASS,
    PDSI_ELECTRIC,
    PDSI_PSYCHIC,
    PDSI_ICE,
    PDSI_DRAGON,
    PDSI_DARK,
    PDSI_QUADRUPED,
    PDSI_BIPEDALTAILLESS,
    PDSI_BIPEDALTAILED,
    PDSI_SERPENTINE,
    PDSI_MULTIWINGED,
    PDSI_WINGED,
    PDSI_INSECTOID,
    PDSI_HEADBASE,
    PDSI_HEADARMS,
    PDSI_HEADLEGS,
    PDSI_TENTACLES,
    PDSI_FINS,
    PDSI_HEAD,
    PDSI_MULTIBODY,
    PDSI_NUMSORTS
};

void FilterUnencountered(u16 *encounteredDex, int *caughtStatusLength, const Pokedex *pokedex, const u16 *fullDex, int pokedexLength);
void IntersectPokedexes(u16 *resultingPokedex, int *numResulting, const u16 *pokedex1, int dexLen1, const u16 *pokedex2, int dexLen2, BOOL keepUncaught, const Pokedex *pokedex);
void UpdateCaughtStatus(SortedPokedex *sortedPokedex, const Pokedex *pokedex, const u16 *encounteredPokedex, int caughtStatusLength);
void PopulateDisplayPokedex_Blanks(SortedPokedex *sortedPokedex, const u16 *fullDex, int pokedexLength);
void PopulateDisplayPokedex(SortedPokedex *sortedPokedex);
void NumEncounteredAndCaught(SortedPokedex *sortedPokedex, int *caughtStatusLength, int *numCaught);
u16 *PokedexFromNARC(enum HeapID heapID, int pokedexSort, int *pokedexLength);
void DexSortOrder(int sortOrder, u16 *resultingPokedex, int *numResulting, const u16 *encounteredPokedex, int caughtStatusLength, enum HeapID heapID, const Pokedex *pokedex);
void FilterByName(int filterName, u16 *resultingPokedex, int *numResulting, const u16 *encounteredPokedex, int caughtStatusLength, enum HeapID heapID, const Pokedex *pokedex);
void FilterByType(int typeFilter, u16 *resultingPokedex, int *numResulting, const u16 *encounteredPokedex, int caughtStatusLength, enum HeapID heapID, const Pokedex *pokedex);
void FilterByForm(int filterForm, u16 *resultingPokedex, int *numResulting, const u16 *encounteredPokedex, int caughtStatusLength, enum HeapID heapID, const Pokedex *pokedex);

void PokedexSort_DefaultPokedexSort(PokedexSortData *param0, PokedexDefaultSortParams *param1, enum HeapID heapID);

void PokedexSort_PokedexStatusFreeHWData(PokedexSortData *param0);

u32 PokedexSort_Gender(const PokedexSortData *param0, int species, int formIndex);

u32 PokedexSort_UnownForm(const PokedexSortData *param0, int formIndex);

u32 PokedexSort_ShellosForm(const PokedexSortData *param0, int formIndex);

u32 PokedexSort_GastrodonForm(const PokedexSortData *param0, int formIndex);

u32 PokedexSort_BurmyForm(const PokedexSortData *param0, int formIndex);

u32 PokedexSort_WormadamForm(const PokedexSortData *param0, int formIndex);

u32 PokedexSort_DefaultForm(const PokedexSortData *param0, u32 species);

u32 PokedexSort_NumGendersVisible(const PokedexSortData *param0, int species);

u32 PokedexSort_SpindaForm(const PokedexSortData *param0);

u32 PokedexSort_DeoxysForm(const PokedexSortData *param0, int formIndex);

u32 PokedexSort_Form(const PokedexSortData *param0, u32 species, int formIndex);

u32 PokedexSort_NumFormsSeen(const PokedexSortData *param0, u32 species);

BOOL PokedexSort_IsNationalUnlocked(const PokedexSortData *param0);

void PokedexSort_SetCurrentSpecies(PokedexSortData *param0, u32 species);

u32 PokedexSort_GetCurrentSpecies(const PokedexSortData *param0);

void PokedexSort_SetBootMode(PokedexSortData *param0, u32 bootMode);

u32 PokedexSort_GetBootMode(const PokedexSortData *param0);

BOOL PokedexSort_Sort(PokedexSortData *param0, enum SortOrder sortOrder, enum FilterName filterName, enum FilterType filterType1, enum FilterType filterType2, enum FilterForm filterForm, int isNationalDex, enum HeapID heapID, BOOL isFiltered);

BOOL PokedexSort_SortUnfiltered(PokedexSortData *param0, enum SortOrder sortOrder, enum FilterName filterName, enum FilterType filterType1, enum FilterType filterType2, enum FilterForm filterForm, int isNationalDex, enum HeapID heapID);

BOOL ov21_021D36A4(const PokedexSortData *param0, int param1);

BOOL ov21_021D36C0(PokedexSortData *param0, int param1);

int PokedexSort_IsNationalDex(const PokedexSortData *param0);

BOOL PokedexSort_IsValidStatusIndex(const PokedexSortData *param0, int dexIndex);

BOOL PokedexSort_SetCurrentStatusIndex(PokedexSortData *param0, int statusIndex);

BOOL PokedexSort_TakeStep_Loop(PokedexSortData *param0, int step);

int PokedexSort_CurrentStatusIndex(const PokedexSortData *param0);

int PokedexSort_CaughtStatusLength(const PokedexSortData *param0);

int PokedexSort_SpeciesToStatusIndex(const PokedexSortData *param0, u32 species);

BOOL PokedexSort_SetCurrentStatusIndexWithSpecies(PokedexSortData *param0, int species);

enum Species PokedexSort_CurrentSpecies(const PokedexSortData *param0);

int PokedexSort_CurrentCaughtStatus(const PokedexSortData *param0);

const SpeciesCaughtStatus *PokedexSort_StatusIndexToCaughtStatus(const PokedexSortData *param0, int statusIndex);

BOOL PokedexSort_IsValidDisplayIndex(const PokedexSortData *param0, int displayIndex);

BOOL PokedexSort_SetCurrentValues(PokedexSortData *param0, int displayIndex);

BOOL PokedexSort_TakeStep(PokedexSortData *param0, int step);

BOOL PokedexSort_IsValidStep(PokedexSortData *param0, int step);

int PokedexSort_CurrentDisplayIndex(const PokedexSortData *param0);

int PokedexSort_NumDisplayed(const PokedexSortData *param0);

int PokedexSort_DisplayIndexToStatusIndex(const PokedexSortData *param0, int displayIndex);

void PokedexSort_UpdateCurrentValues(PokedexSortData *param0);

int PokedexSort_NumEncountered(const PokedexSortData *param0);

int PokedexSort_NumCaught(const PokedexSortData *param0);

String *PokedexSort_TrainerName(const PokedexSortData *param0);

u32 PokedexSort_TrainerGender(const PokedexSortData *param0);

BOOL ov21_021D392C(const PokedexSortData *param0, int param1);

BOOL PokedexSort_CanDetectForms(const PokedexSortData *param0);

void ov21_021D3960(PokedexSortData *param0);

u32 ov21_021D3998(const PokedexSortData *param0);

void FilterUnencountered(u16 *encounteredDex, int *caughtStatusLength, const Pokedex *pokedex, const u16 *fullDex, int pokedexLength);

void IntersectPokedexes(u16 *resultingPokedex, int *numResulting, const u16 *pokedex1, int dexLen1, const u16 *pokedex2, int dexLen2, BOOL keepUncaught, const Pokedex *pokedex);

void UpdateCaughtStatus(SortedPokedex *sortedPokedex, const Pokedex *pokedex, const u16 *encounteredPokedex, int caughtStatusLength);

void PopulateDisplayPokedex_Blanks(SortedPokedex *sortedPokedex, const u16 *fullDex, int pokedexLength);

void PopulateDisplayPokedex(SortedPokedex *sortedPokedex);

u16 *PokedexFromNARC(enum HeapID heapID, int pokedexSort, int *pokedexLength);

void DexSortOrder(int sortOrder, u16 *resultingPokedex, int *numResulting, const u16 *encounteredPokedex, int caughtStatusLength, enum HeapID heapID, const Pokedex *pokedex)
{
    u16 *pokedexFromFile;
    int pokedexLength;
    BOOL keepUncaught = FALSE;

    switch (sortOrder) {
    case SO_NUMERICAL:
        pokedexFromFile = NULL;
        break;
    case SO_ALPHABETICAL:
        pokedexFromFile = PokedexFromNARC(heapID, PDSI_ALPHABETICAL, &pokedexLength);
        keepUncaught = TRUE;
        break;
    case SO_HEAVIEST:
        pokedexFromFile = PokedexFromNARC(heapID, PDSI_HEAVIEST, &pokedexLength);
        break;
    case SO_LIGHTEST:
        pokedexFromFile = PokedexFromNARC(heapID, PDSI_LIGHTEST, &pokedexLength);
        break;
    case SO_TALLEST:
        pokedexFromFile = PokedexFromNARC(heapID, PDSI_TALLEST, &pokedexLength);
        break;
    case SO_SMALLEST:
        pokedexFromFile = PokedexFromNARC(heapID, PDSI_SMALLEST, &pokedexLength);
        break;
    default:
        GF_ASSERT(FALSE);
        break;
    }

    if (pokedexFromFile != NULL) {
        IntersectPokedexes(resultingPokedex, numResulting, pokedexFromFile, pokedexLength, encounteredPokedex, caughtStatusLength, keepUncaught, pokedex);
        Heap_Free(pokedexFromFile);
    } else {
        memcpy(resultingPokedex, encounteredPokedex, (sizeof(u16)) * caughtStatusLength);
        *numResulting = caughtStatusLength;
    }
}

void FilterByName(int filterName, u16 *resultingPokedex, int *numResulting, const u16 *encounteredPokedex, int caughtStatusLength, enum HeapID heapID, const Pokedex *pokedex)
{
    u16 *pokedexFromFile;
    int pokedexLength;

    switch (filterName) {
    case FN_NONE:
        pokedexFromFile = NULL;
        break;
    case FN_ABC:
        pokedexFromFile = PokedexFromNARC(heapID, PDSI_ABC, &pokedexLength);
        break;
    case FN_DEF:
        pokedexFromFile = PokedexFromNARC(heapID, PDSI_DEF, &pokedexLength);
        break;
    case FN_GHI:
        pokedexFromFile = PokedexFromNARC(heapID, PDSI_GHI, &pokedexLength);
        break;
    case FN_JKL:
        pokedexFromFile = PokedexFromNARC(heapID, PDSI_JKL, &pokedexLength);
        break;
    case FN_MNO:
        pokedexFromFile = PokedexFromNARC(heapID, PDSI_MNO, &pokedexLength);
        break;
    case FN_PQR:
        pokedexFromFile = PokedexFromNARC(heapID, PDSI_PQR, &pokedexLength);
        break;
    case FN_STU:
        pokedexFromFile = PokedexFromNARC(heapID, PDSI_STU, &pokedexLength);
        break;
    case FN_VWX:
        pokedexFromFile = PokedexFromNARC(heapID, PDSI_VWX, &pokedexLength);
        break;
    case FN_YZ:
        pokedexFromFile = PokedexFromNARC(heapID, PDSI_YZ, &pokedexLength);
        break;
    default:
        GF_ASSERT(FALSE);
        break;
    }

    if (pokedexFromFile != NULL) {
        IntersectPokedexes(resultingPokedex, numResulting, encounteredPokedex, caughtStatusLength, pokedexFromFile, pokedexLength, TRUE, pokedex);
        Heap_Free(pokedexFromFile);
    } else {
        memcpy(resultingPokedex, encounteredPokedex, (sizeof(u16)) * caughtStatusLength);
        *numResulting = caughtStatusLength;
    }
}

void FilterByType(int typeFilter, u16 *resultingPokedex, int *numResulting, const u16 *encounteredPokedex, int caughtStatusLength, enum HeapID heapID, const Pokedex *pokedex)
{
    u16 *pokedexFromFile;
    int pokedexLength;

    switch (typeFilter) {
    case FT_NONE:
        pokedexFromFile = NULL;
        break;
    case FT_NORMAL:
        pokedexFromFile = PokedexFromNARC(heapID, PDSI_NORMAL, &pokedexLength);
        break;
    case FT_FIGHTING:
        pokedexFromFile = PokedexFromNARC(heapID, PDSI_FIGHTING, &pokedexLength);
        break;
    case FT_FLYING:
        pokedexFromFile = PokedexFromNARC(heapID, PDSI_FLYING, &pokedexLength);
        break;
    case FT_POISON:
        pokedexFromFile = PokedexFromNARC(heapID, PDSI_POISON, &pokedexLength);
        break;
    case FT_GROUND:
        pokedexFromFile = PokedexFromNARC(heapID, PDSI_GROUND, &pokedexLength);
        break;
    case FT_ROCK:
        pokedexFromFile = PokedexFromNARC(heapID, PDSI_ROCK, &pokedexLength);
        break;
    case FT_BUG:
        pokedexFromFile = PokedexFromNARC(heapID, PDSI_BUG, &pokedexLength);
        break;
    case FT_GHOST:
        pokedexFromFile = PokedexFromNARC(heapID, PDSI_GHOST, &pokedexLength);
        break;
    case FT_STEEL:
        pokedexFromFile = PokedexFromNARC(heapID, PDSI_STEEL, &pokedexLength);
        break;
    case FT_FIRE:
        pokedexFromFile = PokedexFromNARC(heapID, PDSI_FIRE, &pokedexLength);
        break;
    case FT_WATER:
        pokedexFromFile = PokedexFromNARC(heapID, PDSI_WATER, &pokedexLength);
        break;
    case FT_GRASS:
        pokedexFromFile = PokedexFromNARC(heapID, PDSI_GRASS, &pokedexLength);
        break;
    case FT_ELECTRIC:
        pokedexFromFile = PokedexFromNARC(heapID, PDSI_ELECTRIC, &pokedexLength);
        break;
    case FT_PSYCHIC:
        pokedexFromFile = PokedexFromNARC(heapID, PDSI_PSYCHIC, &pokedexLength);
        break;
    case FT_ICE:
        pokedexFromFile = PokedexFromNARC(heapID, PDSI_ICE, &pokedexLength);
        break;
    case FT_DRAGON:
        pokedexFromFile = PokedexFromNARC(heapID, PDSI_DRAGON, &pokedexLength);
        break;
    case FT_DARK:
        pokedexFromFile = PokedexFromNARC(heapID, PDSI_DARK, &pokedexLength);
        break;
    default:
        GF_ASSERT(FALSE);
        break;
    }

    if (pokedexFromFile != NULL) {
        IntersectPokedexes(resultingPokedex, numResulting, encounteredPokedex, caughtStatusLength, pokedexFromFile, pokedexLength, FALSE, pokedex);
        Heap_Free(pokedexFromFile);
    } else {
        memcpy(resultingPokedex, encounteredPokedex, (sizeof(u16)) * caughtStatusLength);
        *numResulting = caughtStatusLength;
    }
}

void FilterByForm(int filterForm, u16 *resultingPokedex, int *numResulting, const u16 *encounteredPokedex, int caughtStatusLength, enum HeapID heapID, const Pokedex *pokedex)
{
    u16 *pokedexFromFile;
    int pokedexLength;

    switch (filterForm) {
    case FF_NONE:
        pokedexFromFile = NULL;
        break;
    case FF_QUADRUPED:
        pokedexFromFile = PokedexFromNARC(heapID, PDSI_QUADRUPED, &pokedexLength);
        break;
    case FF_BIPEDALTAILLESS:
        pokedexFromFile = PokedexFromNARC(heapID, PDSI_BIPEDALTAILLESS, &pokedexLength);
        break;
    case FF_BIPEDALTAILED:
        pokedexFromFile = PokedexFromNARC(heapID, PDSI_BIPEDALTAILED, &pokedexLength);
        break;
    case FF_SERPENTINE:
        pokedexFromFile = PokedexFromNARC(heapID, PDSI_SERPENTINE, &pokedexLength);
        break;
    case FF_MULTIWINGED:
        pokedexFromFile = PokedexFromNARC(heapID, PDSI_MULTIWINGED, &pokedexLength);
        break;
    case FF_WINGED:
        pokedexFromFile = PokedexFromNARC(heapID, PDSI_WINGED, &pokedexLength);
        break;
    case FF_INSECTOID:
        pokedexFromFile = PokedexFromNARC(heapID, PDSI_INSECTOID, &pokedexLength);
        break;
    case FF_HEADBASE:
        pokedexFromFile = PokedexFromNARC(heapID, PDSI_HEADBASE, &pokedexLength);
        break;
    case FF_HEADARMS:
        pokedexFromFile = PokedexFromNARC(heapID, PDSI_HEADARMS, &pokedexLength);
        break;
    case FF_HEADLEGS:
        pokedexFromFile = PokedexFromNARC(heapID, PDSI_HEADLEGS, &pokedexLength);
        break;
    case FF_TENTACLES:
        pokedexFromFile = PokedexFromNARC(heapID, PDSI_TENTACLES, &pokedexLength);
        break;
    case FF_FINS:
        pokedexFromFile = PokedexFromNARC(heapID, PDSI_FINS, &pokedexLength);
        break;
    case FF_HEAD:
        pokedexFromFile = PokedexFromNARC(heapID, PDSI_HEAD, &pokedexLength);
        break;
    case FF_MULTIBODY:
        pokedexFromFile = PokedexFromNARC(heapID, PDSI_MULTIBODY, &pokedexLength);
        break;
    default:
        GF_ASSERT(FALSE);
        break;
    }

    if (pokedexFromFile != NULL) {
        IntersectPokedexes(resultingPokedex, numResulting, encounteredPokedex, caughtStatusLength, pokedexFromFile, pokedexLength, TRUE, pokedex);
        Heap_Free(pokedexFromFile);
    } else {
        memcpy(resultingPokedex, encounteredPokedex, (sizeof(u16)) * caughtStatusLength);
        *numResulting = caughtStatusLength;
    }
}

void NumEncounteredAndCaught(SortedPokedex *sortedPokedex, int *caughtStatusLength, int *numCaught)
{
    *caughtStatusLength = 0;
    *numCaught = 0;

    for (int statusIndex = 0; statusIndex < sortedPokedex->caughtStatusLength; statusIndex++) {
        if (sortedPokedex->caughtStatusArray[statusIndex].caughtStatus == CS_CAUGHT) {
            (*numCaught)++;
        }

        (*caughtStatusLength)++;
    }
}
