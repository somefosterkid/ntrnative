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

void PokedexSort_SetCurrentSpecies(PokedexSortData *param0, u32 species)
{
    param0->currentSpecies = species;
}

u32 PokedexSort_GetCurrentSpecies(const PokedexSortData *param0)
{
    return param0->currentSpecies;
}

void PokedexSort_SetBootMode(PokedexSortData *param0, u32 bootMode)
{
    param0->bootMode = bootMode;
}

u32 PokedexSort_GetBootMode(const PokedexSortData *param0)
{
    return param0->bootMode;
}

BOOL PokedexSort_Sort(PokedexSortData *param0, enum SortOrder sortOrder, enum FilterName filterName, enum FilterType filterType1, enum FilterType filterType2, enum FilterForm filterForm, int isNationalDex, enum HeapID heapID, BOOL isFiltered)
{
    u16 *encounteredPokedex;
    int caughtStatusLength;
    u16 *resultingPokedex;
    int numResulting;
    u16 *fullDex;
    int fullDexLength;
    BOOL dexExists;

    encounteredPokedex = Heap_AllocAtEnd(heapID, sizeof(u16) * NATIONAL_DEX_COUNT);

    GF_ASSERT(encounteredPokedex);
    memset(encounteredPokedex, 0, sizeof(u16) * NATIONAL_DEX_COUNT);

    caughtStatusLength = 0;
    resultingPokedex = Heap_AllocAtEnd(heapID, sizeof(u16) * NATIONAL_DEX_COUNT);

    GF_ASSERT(resultingPokedex);
    memset(resultingPokedex, 0, sizeof(u16) * NATIONAL_DEX_COUNT);

    numResulting = 0;

    if (isNationalDex == FALSE) {
        fullDex = PokedexFromNARC(heapID, PDSI_SINNOH, &fullDexLength);
        FilterUnencountered(encounteredPokedex, &caughtStatusLength, param0->pokedex, fullDex, fullDexLength);
    } else {
        fullDex = PokedexFromNARC(heapID, PDSI_NATIONAL, &fullDexLength);
        FilterUnencountered(encounteredPokedex, &caughtStatusLength, param0->pokedex, fullDex, fullDexLength);
    }

    DexSortOrder(sortOrder, resultingPokedex, &numResulting, encounteredPokedex, caughtStatusLength, heapID, param0->pokedex);

    memcpy(encounteredPokedex, resultingPokedex, sizeof(u16) * numResulting);
    caughtStatusLength = numResulting;

    memset(resultingPokedex, 0, sizeof(u16) * numResulting);
    numResulting = 0;

    do {
        FilterByName(filterName, resultingPokedex, &numResulting, encounteredPokedex, caughtStatusLength, heapID, param0->pokedex);

        if (numResulting == 0) {
            dexExists = FALSE;
            break;
        }

        memcpy(encounteredPokedex, resultingPokedex, sizeof(u16) * numResulting);
        caughtStatusLength = numResulting;

        memset(resultingPokedex, 0, sizeof(u16) * numResulting);
        numResulting = 0;

        FilterByType(filterType1, resultingPokedex, &numResulting, encounteredPokedex, caughtStatusLength, heapID, param0->pokedex);

        if (numResulting == 0) {
            dexExists = FALSE;
            break;
        }

        memcpy(encounteredPokedex, resultingPokedex, sizeof(u16) * numResulting);
        caughtStatusLength = numResulting;

        memset(resultingPokedex, 0, sizeof(u16) * numResulting);
        numResulting = 0;

        FilterByType(filterType2, resultingPokedex, &numResulting, encounteredPokedex, caughtStatusLength, heapID, param0->pokedex);

        if (numResulting == 0) {
            dexExists = FALSE;
            break;
        }

        memcpy(encounteredPokedex, resultingPokedex, sizeof(u16) * numResulting);
        caughtStatusLength = numResulting;

        memset(resultingPokedex, 0, sizeof(u16) * numResulting);
        numResulting = 0;

        FilterByForm(filterForm, resultingPokedex, &numResulting, encounteredPokedex, caughtStatusLength, heapID, param0->pokedex);

        if (numResulting == 0) {
            dexExists = FALSE;
            break;
        }

        memcpy(encounteredPokedex, resultingPokedex, sizeof(u16) * numResulting);
        caughtStatusLength = numResulting;

        memset(resultingPokedex, 0, sizeof(u16) * numResulting);
        numResulting = 0;

        UpdateCaughtStatus(&param0->sortedPokedex, param0->pokedex, encounteredPokedex, caughtStatusLength);

        if ((sortOrder != SO_NUMERICAL) || (filterName != FN_NONE) || (filterType1 != FT_NONE) || (filterType2 != FT_NONE) || (filterForm != FF_NONE)) {
            isFiltered = TRUE;
        }

        if (isFiltered == FALSE) {
            PopulateDisplayPokedex_Blanks(&param0->sortedPokedex, fullDex, fullDexLength);
        } else {
            PopulateDisplayPokedex(&param0->sortedPokedex);
        }

        dexExists = TRUE;
    } while (FALSE);

    NumEncounteredAndCaught(&param0->sortedPokedex, &param0->numEncountered, &param0->numCaught);

    Heap_Free(encounteredPokedex);
    Heap_Free(resultingPokedex);
    Heap_Free(fullDex);

    return dexExists;
}

BOOL PokedexSort_SortUnfiltered(PokedexSortData *param0, enum SortOrder sortOrder, enum FilterName filterName, enum FilterType filterType1, enum FilterType filterType2, enum FilterForm filterForm, int isNationalDex, enum HeapID heapID)
{
    return PokedexSort_Sort(param0, sortOrder, filterName, filterType1, filterType2, filterForm, isNationalDex, heapID, FALSE);
}

BOOL ov21_021D36A4(const PokedexSortData *param0, int param1)
{
    if (param1 == 0) {
        return TRUE;
    }

    if (param0->isNationalDexUnlocked) {
        return TRUE;
    }

    return FALSE;
}

BOOL ov21_021D36C0(PokedexSortData *param0, int param1)
{
    BOOL v0 = ov21_021D36A4(param0, param1);

    if (v0) {
        param0->isNationalDex = param1;
    }

    return v0;
}

int PokedexSort_IsNationalDex(const PokedexSortData *param0)
{
    return param0->isNationalDex;
}

BOOL PokedexSort_IsValidStatusIndex(const PokedexSortData *param0, int dexIndex)
{
    if (((dexIndex) >= 0) && ((dexIndex) < param0->sortedPokedex.caughtStatusLength)) {
        return TRUE;
    }

    return FALSE;
}

BOOL PokedexSort_SetCurrentStatusIndex(PokedexSortData *param0, int statusIndex)
{
    if (PokedexSort_IsValidStatusIndex(param0, statusIndex)) {
        param0->sortedPokedex.currentStatusIndex = statusIndex;
        return TRUE;
    }

    return FALSE;
}

BOOL PokedexSort_TakeStep_Loop(PokedexSortData *param0, int step)
{
    if (PokedexSort_IsValidStatusIndex(param0, param0->sortedPokedex.currentStatusIndex + step)) {
        param0->sortedPokedex.currentStatusIndex += step;
        return TRUE;
    }

    if (step >= 0) {
        param0->sortedPokedex.currentStatusIndex = param0->sortedPokedex.caughtStatusLength - 1;
    } else {
        param0->sortedPokedex.currentStatusIndex = 0;
    }

    return FALSE;
}

int PokedexSort_CurrentStatusIndex(const PokedexSortData *param0)
{
    return param0->sortedPokedex.currentStatusIndex;
}

int PokedexSort_CaughtStatusLength(const PokedexSortData *param0)
{
    return param0->sortedPokedex.caughtStatusLength;
}

int PokedexSort_SpeciesToStatusIndex(const PokedexSortData *param0, u32 species)
{
    int statusIndex;
    int caughtStatusLength = PokedexSort_CaughtStatusLength(param0);
    int compareSpecies;

    for (statusIndex = 0; statusIndex < caughtStatusLength; statusIndex++) {
        compareSpecies = param0->sortedPokedex.caughtStatusArray[statusIndex].species;

        if (compareSpecies == species) {
            break;
        }
    }

    return statusIndex;
}

BOOL PokedexSort_SetCurrentStatusIndexWithSpecies(PokedexSortData *param0, int species)
{
    u32 caughtStatusLength = PokedexSort_CaughtStatusLength(param0);
    u32 statusIndex = PokedexSort_SpeciesToStatusIndex(param0, species);

    if (caughtStatusLength > statusIndex) {
        return PokedexSort_SetCurrentStatusIndex(param0, statusIndex);
    }

    return FALSE;
}

enum Species PokedexSort_CurrentSpecies(const PokedexSortData *param0)
{
    return param0->sortedPokedex.caughtStatusArray[param0->sortedPokedex.currentStatusIndex].species;
}

int PokedexSort_CurrentCaughtStatus(const PokedexSortData *param0)
{
    return param0->sortedPokedex.caughtStatusArray[param0->sortedPokedex.currentStatusIndex].caughtStatus;
}

const SpeciesCaughtStatus *PokedexSort_StatusIndexToCaughtStatus(const PokedexSortData *param0, int statusIndex)
{
    if (PokedexSort_IsValidStatusIndex(param0, statusIndex)) {
        return &param0->sortedPokedex.caughtStatusArray[statusIndex];
    }

    return NULL;
}

BOOL PokedexSort_IsValidDisplayIndex(const PokedexSortData *param0, int displayIndex)
{
    if ((param0->sortedPokedex.numDisplayed > displayIndex) && (displayIndex >= 0)) {
        return TRUE;
    }

    return FALSE;
}

BOOL PokedexSort_SetCurrentValues(PokedexSortData *param0, int displayIndex)
{
    if (PokedexSort_IsValidDisplayIndex(param0, displayIndex)) {
        param0->sortedPokedex.currentDisplayIndex = displayIndex;

        PokedexSort_SetCurrentStatusIndex(param0, param0->sortedPokedex.displayPokedex[param0->sortedPokedex.currentDisplayIndex]);
        return TRUE;
    }

    return FALSE;
}

BOOL PokedexSort_TakeStep(PokedexSortData *param0, int step)
{
    if (PokedexSort_IsValidStep(param0, step)) {
        param0->sortedPokedex.currentDisplayIndex += step;

        PokedexSort_SetCurrentStatusIndex(param0, param0->sortedPokedex.displayPokedex[param0->sortedPokedex.currentDisplayIndex]);
        return TRUE;
    }

    return FALSE;
}

BOOL PokedexSort_IsValidStep(PokedexSortData *param0, int step)
{
    if (PokedexSort_IsValidDisplayIndex(param0, param0->sortedPokedex.currentDisplayIndex + step)) {
        return TRUE;
    }

    return FALSE;
}

int PokedexSort_CurrentDisplayIndex(const PokedexSortData *param0)
{
    return param0->sortedPokedex.currentDisplayIndex;
}

int PokedexSort_NumDisplayed(const PokedexSortData *param0)
{
    return param0->sortedPokedex.numDisplayed;
}

int PokedexSort_DisplayIndexToStatusIndex(const PokedexSortData *param0, int displayIndex)
{
    return param0->sortedPokedex.displayPokedex[displayIndex];
}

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

void DexSortOrder(int sortOrder, u16 *resultingPokedex, int *numResulting, const u16 *encounteredPokedex, int caughtStatusLength, enum HeapID heapID, const Pokedex *pokedex);

void FilterByName(int filterName, u16 *resultingPokedex, int *numResulting, const u16 *encounteredPokedex, int caughtStatusLength, enum HeapID heapID, const Pokedex *pokedex);

void FilterByType(int typeFilter, u16 *resultingPokedex, int *numResulting, const u16 *encounteredPokedex, int caughtStatusLength, enum HeapID heapID, const Pokedex *pokedex);

void FilterByForm(int filterForm, u16 *resultingPokedex, int *numResulting, const u16 *encounteredPokedex, int caughtStatusLength, enum HeapID heapID, const Pokedex *pokedex);

void NumEncounteredAndCaught(SortedPokedex *sortedPokedex, int *caughtStatusLength, int *numCaught);
