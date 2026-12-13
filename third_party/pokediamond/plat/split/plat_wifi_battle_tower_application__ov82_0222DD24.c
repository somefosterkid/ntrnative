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

static void WifiBattleTower_OnVBlank(void *appStatePtr);
static void WifiBattleTower_SetupVramBanks(void);
static void WifiBattleTower_InitAppState(WifiBattleTowerAppState *appState, ApplicationManager *appMan);
static void Dummy_0223B99C(WifiBattleTowerAppState *unused);
void WifiBattleTower_InitTransferSystems(void);
void WifiBattleTower_InitSpriteResources(WifiBattleTowerAppState *appState);
void WifiBattleTower_CreateSelectionArrows(WifiBattleTowerAppState *appState);
static void WifiBattleTower_DwcFree(DWCAllocType unused1, void *ptr, u32 unused2);
static void *WifiBattleTower_DwcAlloc(DWCAllocType unused, u32 size, int alignment);
static void WifiBattleTower_InitGraphics(WifiBattleTowerAppState *appState);
static void WifiBattleTower_FreeGraphics(WifiBattleTowerAppState *appState);

extern NNSFndHeapHandle sDwcHeap;

extern int (*sScreenFunctions[1][3])(WifiBattleTowerAppState *, int);

extern WifiBattleTowerAppState *wifiBattleTowerAppState;

BOOL WifiBattleTower_AppInit(ApplicationManager *appMan, int *state);

BOOL WifiBattleTower_AppMain(ApplicationManager *appMan, int *state);

BOOL WifiBattleTower_AppExit(ApplicationManager *appMan, int *state);

void WifiBattleTower_OnVBlank(void *appStatePtr);

void WifiBattleTower_SetupVramBanks(void);

void WifiBattleTower_InitAppState(WifiBattleTowerAppState *appState, ApplicationManager *appMan);

void Dummy_0223B99C(WifiBattleTowerAppState *unused);

void WifiBattleTower_InitTransferSystems(void)
{
    CharTransferTemplate ctTemplate = {
        20, 2048, 2048, HEAP_ID_68
    };

    CharTransfer_Init(&ctTemplate);

    PlttTransfer_Init(20, HEAP_ID_68);
    CharTransfer_ClearBuffers();
    PlttTransfer_Clear();
}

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

void WifiBattleTower_InitGraphics(WifiBattleTowerAppState *appState);

void WifiBattleTower_FreeGraphics(WifiBattleTowerAppState *appState);
