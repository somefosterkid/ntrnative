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

void PokedexSort_DefaultPokedexSort(PokedexSortData *param0, PokedexDefaultSortParams *param1, enum HeapID heapID)
{
    int sortOrder;
    int filterName;
    int filterType1;
    int filterType2;
    int filterForm;
    BOOL dexExists;
    u32 isNationalDex;

    memset(param0, 0, sizeof(PokedexSortData));

    param0->pokedex = param1->pokedex;
    param0->timeOfDay = param1->timeOfDay;

    if (Pokedex_IsNationalDexObtained(param0->pokedex)) {
        param0->isNationalDexUnlocked = TRUE;
    } else {
        param0->isNationalDexUnlocked = FALSE;
    }

    if (param1->bootMode == POKEDEX_BOOT_DEFAULT) {
        if (param0->isNationalDexUnlocked) {
            isNationalDex = TRUE;
        } else {
            isNationalDex = FALSE;
        }
    } else {
        isNationalDex = param1->bootMode;
    }

    if (isNationalDex == TRUE) {
        param0->isNationalDex = TRUE;
        sortOrder = SO_NUMERICAL;
        filterName = FN_NONE;
        filterType1 = FT_NONE;
        filterType2 = FT_NONE;
        filterForm = FF_NONE;
    } else {
        param0->isNationalDex = FALSE;
        sortOrder = SO_NUMERICAL;
        filterName = FN_NONE;
        filterType1 = FT_NONE;
        filterType2 = FT_NONE;
        filterForm = FF_NONE;
    }

    dexExists = PokedexSort_SortUnfiltered(param0, sortOrder, filterName, filterType1, filterType2, filterForm, param0->isNationalDex, heapID);

    GF_ASSERT(dexExists);

    PokedexSort_SetCurrentStatusIndexWithSpecies(param0, param1->currentSpecies);
    PokedexSort_SetCurrentSpecies(param0, param1->currentSpecies);
    PokedexSort_SetBootMode(param0, param1->bootMode);

    param0->trainerGameCode = TrainerInfo_GameCode(param1->trainerInfo);
    param0->trainerGender = TrainerInfo_Gender(param1->trainerInfo);
    param0->trainerName = TrainerInfo_NameNewString(param1->trainerInfo, heapID);
    param0->HWData = Pokedex_HeightWeightData(heapID);

    if (param0->trainerGender == 0) {
        Pokedex_HeightWeightData_Load(param0->HWData, 0, heapID);
    } else {
        Pokedex_HeightWeightData_Load(param0->HWData, 1, heapID);
    }

    param0->fullmoonIslandVisible = param1->fullmoonIslandVisible;
    param0->newmoonIslandVisible = param1->newmoonIslandVisible;
    param0->springPathVisible = param1->springPathVisible;
    param0->seabreakPathVisible = param1->seabreakPathVisible;
}

void PokedexSort_PokedexStatusFreeHWData(PokedexSortData *param0)
{
    String_Free(param0->trainerName);
    Pokedex_HeightWeightData_Release(param0->HWData);
    Pokedex_HeightWeightData_Free(param0->HWData);

    param0->HWData = NULL;
}

u32 PokedexSort_Gender(const PokedexSortData *param0, int species, int formIndex)
{
    return Pokedex_DisplayedGender(param0->pokedex, species, formIndex);
}

u32 PokedexSort_UnownForm(const PokedexSortData *param0, int formIndex)
{
    GF_ASSERT(formIndex < UNOWN_FORM_COUNT);
    return Pokedex_GetForm_Unown(param0->pokedex, formIndex);
}

u32 PokedexSort_ShellosForm(const PokedexSortData *param0, int formIndex)
{
    GF_ASSERT(formIndex < SHELLOS_FORM_COUNT);
    return Pokedex_GetForm_Shellos(param0->pokedex, formIndex);
}

u32 PokedexSort_GastrodonForm(const PokedexSortData *param0, int formIndex)
{
    GF_ASSERT(formIndex < GASTRODON_FORM_COUNT);
    return Pokedex_GetForm_Gastrodon(param0->pokedex, formIndex);
}

u32 PokedexSort_BurmyForm(const PokedexSortData *param0, int formIndex)
{
    GF_ASSERT(formIndex < BURMY_FORM_COUNT);
    return Pokedex_GetForm_Burmy(param0->pokedex, formIndex);
}

u32 PokedexSort_WormadamForm(const PokedexSortData *param0, int formIndex)
{
    GF_ASSERT(formIndex < WORMADAM_FORM_COUNT);
    return Pokedex_GetForm_Wormadam(param0->pokedex, formIndex);
}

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

void DexSortOrder(int sortOrder, u16 *resultingPokedex, int *numResulting, const u16 *encounteredPokedex, int caughtStatusLength, enum HeapID heapID, const Pokedex *pokedex);

void FilterByName(int filterName, u16 *resultingPokedex, int *numResulting, const u16 *encounteredPokedex, int caughtStatusLength, enum HeapID heapID, const Pokedex *pokedex);

void FilterByType(int typeFilter, u16 *resultingPokedex, int *numResulting, const u16 *encounteredPokedex, int caughtStatusLength, enum HeapID heapID, const Pokedex *pokedex);

void FilterByForm(int filterForm, u16 *resultingPokedex, int *numResulting, const u16 *encounteredPokedex, int caughtStatusLength, enum HeapID heapID, const Pokedex *pokedex);

void NumEncounteredAndCaught(SortedPokedex *sortedPokedex, int *caughtStatusLength, int *numCaught);
