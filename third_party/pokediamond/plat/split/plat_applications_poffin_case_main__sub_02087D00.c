#include "applications/poffin_case/main.h"

#include <nitro.h>

#include "generated/natures.h"

#include "applications/party_menu/defs.h"
#include "applications/party_menu/main.h"
#include "applications/poffin_case/cutscene.h"
#include "applications/poffin_case/manager.h"
#include "applications/pokemon_summary_screen/main.h"

#include "bag.h"
#include "game_options.h"
#include "heap.h"
#include "overlay_manager.h"
#include "party.h"
#include "poffin.h"
#include "pokemon.h"
#include "save_player.h"
#include "savedata.h"
#include "string_template.h"

#include "constdata/const_020F410C.h"

FS_EXTERN_OVERLAY(poffin_case);

// clang-format off
extern const u8 sFlavorPreferences[][2];
// clang-format on

enum PoffinCaseAppState {
    STATE_INIT_POFFIN_MANAGER = 0,
    STATE_INIT_PARTY_MENU,
    STATE_INIT_POKEMON_SUMMARY,
    STATE_OPEN_SUMMARY_BEFORE_GIVING,
    STATE_INIT_GIVING_CUTSCENE,
    STATE_PLAY_GIVING_CUTSCENE,
    STATE_INIT_SUMMARY_AFTER_GIVING,
    STATE_OPEN_SUMMARY_AFTER_GIVING,
    STATE_EXIT,
};

typedef struct PoffinCaseApp {
    enum HeapID heapID;
    int unused;
    u8 monIndex;
    u16 unused2;
    PoffinCaseAppData *data;
    void *subAppData;
    ApplicationManager *subApp;
} PoffinCaseApp;

int PoffinCaseApp_Init(ApplicationManager *appMan, int *state);
int PoffinCaseApp_Main(ApplicationManager *appMan, int *state);
int PoffinCaseApp_Exit(ApplicationManager *appMan, int *state);
void RemoveDeletedPoffins(PoffinCaseApp *app);
int State_InitPoffinManager(PoffinCaseApp *app);
int State_InitPartyMenu(PoffinCaseApp *app);
int State_InitPokemonSummaryBeforeGiving(PoffinCaseApp *app);
int State_OpenSummaryBeforeGiving(PoffinCaseApp *app);
int State_InitPoffinGivingCutscene(PoffinCaseApp *app);
int State_PlayPoffinGivingCutscene(PoffinCaseApp *app);
int State_InitSummaryAfterGiving(PoffinCaseApp *app);
int State_OpenSummaryAfterGiving(PoffinCaseApp *app);

extern const ApplicationManagerTemplate gPoffinCaseAppTemplate;

PoffinCaseAppData *PoffinCaseAppData_New(SaveData *saveData, enum HeapID heapID)
{
    StringTemplate *unused;
    u8 count = 0, j = 0;

    PoffinCaseAppData *appData = Heap_Alloc(heapID, sizeof(PoffinCaseAppData));
    MI_CpuClear8(appData, sizeof(PoffinCaseAppData));

    appData->poffinCase = SaveData_GetPoffinCase(saveData);
    appData->trainerInfo = SaveData_GetTrainerInfo(saveData);
    appData->party = SaveData_GetParty(saveData);
    appData->bag = SaveData_GetBag(saveData);
    appData->options = SaveData_GetOptions(saveData);

    Poffin *poffin = Poffin_New(heapID);
    unused = StringTemplate_New(1, 32, heapID);

    for (u8 i = 0; i < MAX_POFFINS; i++) {
        PoffinCase_CopyPoffinFromSlot(appData->poffinCase, i, poffin);

        if (!Poffin_HasValidFlavor(poffin)) {
            continue;
        }

        u8 poffinAttributes[7];
        Poffin_StoreAttributesToArray(poffin, poffinAttributes);

        PoffinCaseAppItem *caseItem = &appData->poffins[count];

        caseItem->caseIndex = i;
        caseItem->level = Poffin_CalcLevel(poffin);
        caseItem->type = poffinAttributes[POFFIN_ATTRIBUTEID_TYPE];
        caseItem->smoothness = poffinAttributes[POFFIN_ATTRIBUTEID_SMOOTHNESS];

        u8 poffinTypeBitMask = 1;
        for (j = 0; j < FLAVOR_MAX; j++) {
            if (poffinAttributes[j + 1]) {
                caseItem->flavors |= poffinTypeBitMask;
            }

            poffinTypeBitMask <<= 1;
        }

        caseItem->alwaysTrue = caseItem->isListed = TRUE;
        caseItem->index = count++;
        caseItem->prev = caseItem->next = 0xFF;
    }

    StringTemplate_Free(unused);
    Heap_Free(poffin);

    appData->poffinCount = count;
    appData->flavorFilter = FLAVOR_MAX;

    return appData;
}

void PoffinCaseAppData_Free(PoffinCaseAppData *appData)
{
    Heap_Free(appData);
}

BOOL RunSubApplication(ApplicationManager **appManPtr);

BOOL PoffinCaseApp_Init(ApplicationManager *appMan, int *state);

BOOL PoffinCaseApp_Main(ApplicationManager *appMan, int *state);

BOOL PoffinCaseApp_Exit(ApplicationManager *appMan, int *state);

void RemoveDeletedPoffins(PoffinCaseApp *app);

int State_InitPoffinManager(PoffinCaseApp *app);

int State_InitPartyMenu(PoffinCaseApp *app);

int State_InitPokemonSummaryBeforeGiving(PoffinCaseApp *app);

int State_OpenSummaryBeforeGiving(PoffinCaseApp *app);

int State_InitPoffinGivingCutscene(PoffinCaseApp *app);

int State_PlayPoffinGivingCutscene(PoffinCaseApp *app);

int State_InitSummaryAfterGiving(PoffinCaseApp *app);

int State_OpenSummaryAfterGiving(PoffinCaseApp *app);

enum PoffinPreference PoffinCase_GetPoffinPreference(Poffin *poffin, u8 nature);

void PoffinCase_UpdateMonContestStats(Poffin *poffin, Pokemon *mon);
