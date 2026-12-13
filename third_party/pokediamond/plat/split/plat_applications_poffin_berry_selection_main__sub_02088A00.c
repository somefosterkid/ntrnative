#include "nintendo_wfc/main.h"

#include <nitro.h>
#include <string.h>

#include "constants/communication/comm_sync.h"

#include "applications/poffin_berry_selection.h"

#include "bag.h"
#include "comm_manager.h"
#include "communication_information.h"
#include "communication_system.h"
#include "heap.h"
#include "overlay_manager.h"
#include "unk_020363E8.h"

BOOL PoffinBerrySelection_RunSubApplication(ApplicationManager **appManPtr);

int PoffinBerrySelection_Init(ApplicationManager *appMan, int *state);

int PoffinBerrySelection_Main(ApplicationManager *appMan, int *state)
{
    PoffinBerrySelectionData *data = ApplicationManager_Data(appMan);
    PoffinBerrySelectionContext *ctx = ApplicationManager_Args(appMan);

    int prevState = *state;

    switch (*state) {
    case MAIN_STATE_GET_BERRY_SELECTION:
        *state = PoffinBerrySelection_GetBerrySelection(data, &data->subState);
        break;
    case MAIN_STATE_LOAD_POFFIN_COOKING_APP:
        *state = PoffinBerrySelection_LoadPoffinCookingApp(data, &data->subState);
        break;
    case MAIN_STATE_RUN_POFFIN_COOKING_APP:
        *state = PoffinBerrySelection_RunPoffinCookingApp(data, &data->subState);
        break;
    case MAIN_STATE_END:
        *state = PoffinBerrySelection_End(data, &data->subState);
        break;
    case MAIN_STATE_EXIT:
        return TRUE;
    }

    if (prevState != *state) {
        data->subState = SUB_STATE_LOAD_BAG_APP;
    }

    return FALSE;
}

int PoffinBerrySelection_Exit(ApplicationManager *appMan, int *state);
