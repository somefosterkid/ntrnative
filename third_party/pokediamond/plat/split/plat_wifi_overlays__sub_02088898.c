#include "wifi_overlays.h"

#include <nitro.h>
#include <string.h>

#include "wfc_settings/wfc_settings.h"

#include "game_overlay.h"
#include "heap.h"
#include "main.h"
#include "overlay_manager.h"
#include "savedata.h"

FS_EXTERN_OVERLAY(nintendo_wfc);
FS_EXTERN_OVERLAY(wfc_settings);
FS_EXTERN_OVERLAY(http);

void Overlay_LoadWFCOverlay(void);

void Overlay_UnloadWFCOverlay(void);

void Overlay_LoadWFCSettingsOverlay(void);

void Overlay_UnloadWFCSettingsOverlay(void);

void StartWFCSettings(SaveData *saveData, enum HeapID heapID)
{
    Overlay_LoadWFCOverlay();
    Overlay_LoadWFCSettingsOverlay();

    WFCSettings_StartApplication(heapID);

    Overlay_UnloadWFCSettingsOverlay();
    Overlay_UnloadWFCOverlay();

    OS_ResetSystem(RESET_CLEAN);
}

void Overlay_LoadHttpOverlay(void);

void Overlay_UnloadHttpOverlay(void);

BOOL RebootIntoWFCSettings(ApplicationManager *appMan, int *unused);

extern const ApplicationManagerTemplate gRebootIntoWFCSettingsAppTemplate;
