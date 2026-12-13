#include "pch/global_pch.h"
#define SetVBlankCallback Main_SetVBlankIntrCB
#include "wifi_battle_tower/application.h"

#include <dwc.h>
#include <nitro.h>
#include <string.h>

#include "struct_defs/struct_0206BC70.h"

#include "wifi_battle_tower/app_state.h"
#include "wifi_battle_tower/http.h"
#include "wifi_battle_tower/screen.h"

#include "bg_window.h"
#include "char_transfer.h"
#include "coordinates.h"
#include "gx_layers.h"
#include "heap.h"
#include "inlines.h"
#include "menu.h"
#include "message.h"
#include "narc.h"
#include "network_icon.h"
#include "overlay_manager.h"
#include "pltt_transfer.h"
#include "render_oam.h"
#include "screen_fade.h"
#include "sound.h"
#include "sprite.h"
#include "sprite_resource.h"
#include "sprite_transfer.h"
#include "sprite_util.h"
#include "string_template.h"
#include "system.h"
#include "unk_02033200.h"
#include "vram_transfer.h"
#include "wifi_overlays.h"

void WifiBattleTower_OnVBlank(void *appStatePtr);
void WifiBattleTower_SetupVramBanks(void);
void WifiBattleTower_InitAppState(WifiBattleTowerAppState *appState, ApplicationManager *appMan);
void Dummy_0223B99C(WifiBattleTowerAppState *unused);
void WifiBattleTower_InitTransferSystems(void);
void WifiBattleTower_InitSpriteResources(WifiBattleTowerAppState *appState);
void WifiBattleTower_CreateSelectionArrows(WifiBattleTowerAppState *appState);
void WifiBattleTower_DwcFree(DWCAllocType unused1, void *ptr, u32 unused2);
void *WifiBattleTower_DwcAlloc(DWCAllocType unused, u32 size, int alignment);
void ov82_0222DFD4(WifiBattleTowerAppState *appState);
void WifiBattleTower_FreeGraphics(WifiBattleTowerAppState *appState);

#if defined(SDK_PORT) || defined(NONMATCHING)
extern NNSFndHeapHandle sDwcHeap __asm__("dp_plat_src_wifi_battle_tower_application_sDwcHeap");
#else
extern NNSFndHeapHandle sDwcHeap;
#endif

extern int (*sScreenFunctions[1][3])(WifiBattleTowerAppState *, int);

extern WifiBattleTowerAppState *wifiBattleTowerAppState;

BOOL WifiBattleTower_AppInit(ApplicationManager *appMan, int *state);

BOOL WifiBattleTower_AppMain(ApplicationManager *appMan, int *state);

BOOL WifiBattleTower_AppExit(ApplicationManager *appMan, int *state);

void WifiBattleTower_OnVBlank(void *appStatePtr);

void WifiBattleTower_SetupVramBanks(void);

void WifiBattleTower_InitAppState(WifiBattleTowerAppState *appState, ApplicationManager *appMan);

void Dummy_0223B99C(WifiBattleTowerAppState *unused);

void WifiBattleTower_InitTransferSystems(void);

void WifiBattleTower_InitSpriteResources(WifiBattleTowerAppState *appState);

extern const CoordinatesU16 sSelectionArrowPositions[2];

void WifiBattleTower_BuildAffineSpriteTemplate(AffineSpriteListTemplate *template, WifiBattleTowerAppState *appState, SpriteResourcesHeader *spriteResourceHeader, int vramType);

void WifiBattleTower_CreateSelectionArrows(WifiBattleTowerAppState *appState);

extern const WindowTemplate sYesNoWindowTemplate;

Menu *WifiBattleTower_CreateYesNoMenu(BgConfig *bgConfig, int tilemapTop, int baseTile);

void WifiBattleTower_SetState(WifiBattleTowerAppState *appState, enum WifiBattleTowerState state, enum WifiBattleTowerState nextState);

void *WifiBattleTower_DwcAlloc(DWCAllocType unused, u32 size, int alignment);

void WifiBattleTower_DwcFree(DWCAllocType unused1, void *ptr, u32 unused2);

int WifiBattleTower_GetSignalStrength(void);

void WifiBattleTower_SetExitMode(WifiBattleTowerAppState *appState, int exitMode, int unused);

void ov82_0222DFD4(WifiBattleTowerAppState *appState)
{
    WifiBattleTower_SetupVramBanks();
    WifiBattleTower_InitTransferSystems();
    WifiBattleTower_InitSpriteResources(appState);
    WifiBattleTower_CreateSelectionArrows(appState);

    SetVBlankCallback(WifiBattleTower_OnVBlank, NULL);
}

void WifiBattleTower_FreeGraphics(WifiBattleTowerAppState *appState);
