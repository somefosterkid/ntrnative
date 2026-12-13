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

BOOL PoffinBerrySelection_RunSubApplication(ApplicationManager **appManPtr)
{
    if (*appManPtr && ApplicationManager_Exec(*appManPtr)) {
        ApplicationManager_Free(*appManPtr);
        *appManPtr = NULL;
        return TRUE;
    }

    return FALSE;
}

int PoffinBerrySelection_Init(ApplicationManager *appMan, int *state);

int PoffinBerrySelection_Main(ApplicationManager *appMan, int *state);

int PoffinBerrySelection_Exit(ApplicationManager *appMan, int *state);
