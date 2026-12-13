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

void Overlay_LoadWFCOverlay(void)
{
    Overlay_LoadByID(FS_OVERLAY_ID(nintendo_wfc), OVERLAY_LOAD_ASYNC);
}

void Overlay_UnloadWFCOverlay(void)
{
    Overlay_UnloadByID(FS_OVERLAY_ID(nintendo_wfc));
}

void Overlay_LoadWFCSettingsOverlay(void)
{
    Overlay_LoadByID(FS_OVERLAY_ID(wfc_settings), OVERLAY_LOAD_ASYNC);
}

void Overlay_UnloadWFCSettingsOverlay(void)
{
    Overlay_UnloadByID(FS_OVERLAY_ID(wfc_settings));
}

void StartWFCSettings(SaveData *saveData, enum HeapID heapID);

void Overlay_LoadHttpOverlay(void);

void Overlay_UnloadHttpOverlay(void);

BOOL RebootIntoWFCSettings(ApplicationManager *appMan, int *unused);

extern const ApplicationManagerTemplate gRebootIntoWFCSettingsAppTemplate;
