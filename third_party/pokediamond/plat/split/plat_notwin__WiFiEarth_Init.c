/* WiFiEarth_Init: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/wifi_earth_data.h"
#include "bg_window.h"
#include "camera.h"
#include "constants/heap.h"
#include "easy3d.h"
#include "global/pm_version.h"
#include "gx_layers.h"
#include "heap.h"
#include "nitro/gx/gx.h"
#include "overlay_manager.h"
#include "savedata.h"
#include "string_template.h"
#include "struct_defs/species.h"
#include "struct_defs/wi_fi_history.h"
#include "system.h"
#include "text.h"
#include "wifi_history_save_data.h"

void WiFiEarth_SetupGXBanks(void);
void WiFiEarth_SetupGraphicsModes(void);
void WiFiEarth_LoadLocationMarkers(WiFiEarthData *wifiEarth);
WiFiHistory *sub_02029AFC(SaveData *saveData);
void GfGfx_DisableEngineBPlanes(void);
void *OverlayManager_GetField18(ApplicationManager *appMan);
Options *Save_PlayerData_GetOptionsAddr(SaveData *saveData);

BOOL WiFiEarth_Init(ApplicationManager *appMan, int *unused)
{
    SetVBlankCallback(NULL, NULL);
    SetHBlankCallback(NULL, NULL);
    GXLayers_DisableEngineALayers();
    GfGfx_DisableEngineBPlanes();

    GX_SetVisiblePlane(0);
    GXS_SetVisiblePlane(0);

    Heap_Create(HEAP_ID_MAIN, HEAP_ID_50, 0x80000);

    WiFiEarthData *wifiEarth = ApplicationManager_NewData(appMan, sizeof(WiFiEarthData), HEAP_ID_50);
    memset(wifiEarth, 0, sizeof(WiFiEarthData));
    wifiEarth->heapID = HEAP_ID_50;

    wifiEarth->isJapanese = gGameLanguage == 1;

    SaveData *saveData = OverlayManager_GetField18(appMan);

    wifiEarth->wiFiHistory = sub_02029AFC(saveData);
    wifiEarth->country1 = WiFiHistory_GetCountry(wifiEarth->wiFiHistory);
    wifiEarth->region1 = WiFiHistory_GetRegion(wifiEarth->wiFiHistory);
    wifiEarth->hasInteractedOutsideJapan = WiFiHistory_HasInteractedOutsideJapan(wifiEarth->wiFiHistory);
    wifiEarth->options = Save_PlayerData_GetOptionsAddr(saveData);

    WiFiEarth_SetupGXBanks();
    WiFiEarth_SetupGraphicsModes();
    Easy3D_Init(wifiEarth->heapID);

    wifiEarth->bgConfig = BgConfig_New(wifiEarth->heapID);

    GXLayers_TurnBothDispOn();
    Text_ResetAllPrinters();

    wifiEarth->locationTemplate = StringTemplate_New(8, 64, wifiEarth->heapID);
    wifiEarth->camera = Camera_Alloc(wifiEarth->heapID);
    wifiEarth->renderMode = WIFI_EARTH_RENDER_NONE;

    gSystem.whichScreenIs3D = 1;

    GXLayers_SwapDisplay();
    SetAutorepeat(4, 8);

    WiFiEarth_LoadLocationMarkers(wifiEarth);

    return TRUE;
}
