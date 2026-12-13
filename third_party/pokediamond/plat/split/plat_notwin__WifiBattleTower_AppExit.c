/* WifiBattleTower_AppExit: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/heap.h"
#include "heap.h"
#include "message.h"
#include "overlay_manager.h"
#include "string_template.h"
#include "system.h"
#include "unk_02033200.h"
#include "wifi_battle_tower/app_state.h"
#include "wifi_overlays.h"

BOOL WifiBattleTower_AppExit(ApplicationManager *appMan, int *state)
{
    WifiBattleTowerAppState *appState = ApplicationManager_Data(appMan);

    Heap_Free(appState->dwcHeapBuffer);
    Overlay_UnloadHttpOverlay();
    Overlay_UnloadWFCOverlay();

    WifiBattleTower_FreeGraphics(appState);

    MessageLoader_Free(appState->msgLoader3);
    MessageLoader_Free(appState->msgLoader2);
    MessageLoader_Free(appState->msgLoader1);
    StringTemplate_Free(appState->stringTemplate);

    Dummy_0223B99C(appState);

    WirelessDriver_Shutdown();
    Heap_Free(appState->bgConfig);
    ApplicationManager_FreeData(appMan);
    SetVBlankCallback(NULL, NULL);
    Heap_Destroy(HEAP_ID_68);

    return TRUE;
}
