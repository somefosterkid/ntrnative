#include "gts_application/application.h"

#include <dwc.h>
#include <nitro.h>
#include <string.h>

#include "constants/graphics.h"
#include "constants/species.h"

#include "struct_defs/gts_player_data.h"

#include "global/utility.h"
#include "gts_application/avatar.h"
#include "gts_application/gts.h"
#include "gts_application/networking.h"
#include "gts_application/screens/deposit.h"
#include "gts_application/screens/listing.h"
#include "gts_application/screens/main_menu.h"
#include "gts_application/screens/network_handler.h"
#include "gts_application/screens/pokemon_summary.h"
#include "gts_application/screens/search.h"
#include "gts_application/screens/search_listing.h"
#include "gts_application/screens/select_pokemon.h"
#include "gts_application/screens/trade.h"
#include "gts_application/screens/wfc_init.h"

#include "bg_window.h"
#include "char_transfer.h"
#include "game_options.h"
#include "graphics.h"
#include "gx_layers.h"
#include "heap.h"
#include "inlines.h"
#include "menu.h"
#include "message.h"
#include "narc.h"
#include "overlay_manager.h"
#include "pc_boxes.h"
#include "pltt_transfer.h"
#include "pokemon_icon.h"
#include "render_oam.h"
#include "render_window.h"
#include "screen_fade.h"
#include "sound.h"
#include "sprite.h"
#include "sprite_resource.h"
#include "sprite_transfer.h"
#include "sprite_util.h"
#include "string_template.h"
#include "system.h"
#include "trainer_info.h"
#include "unk_02033200.h"
#include "vram_transfer.h"
#include "wifi_overlays.h"

void GTSApplication_VBlankCallback(void *appStatePtr);
void GTSApplication_SetVRAMBanks(void);
void GTSApplication_InitPlayerData(GTSApplicationState *appState, ApplicationManager *appMan);
static void GTSApplication_Noop(GTSApplicationState *appState);
static void GTSApplication_InitCharTransfer(void);
static void GTSApplication_InitGraphics(GTSApplicationState *appState);
static void GTSApplication_InitSpriteHeaders(GTSApplicationState *appState);
static void GTSApplication_DWCFree(DWCAllocType name, void *ptr, u32 size);
static void *GTSApplication_DWCAlloc(DWCAllocType name, u32 size, int align);
static void GTSApplication_InitRenderingSystem(GTSApplicationState *appState);
static void GTSApplication_CleanupGraphics(GTSApplicationState *appState);
static void GTSApplication_DecrementNetworkTimer(GTSApplicationState *appState);
static void GTSApplication_CountBoxPokemon(GTSApplicationState *appState);

extern NNSFndHeapHandle sGTSHeapHandle;

// gtsApplicationScreens { init, main, exit }
extern int (*gtsApplicationScreens[10][3])(GTSApplicationState *, int);

extern GTSApplicationState *unused_GTSApplicationState;

BOOL GTSApplication_Init(ApplicationManager *appMan, int *loopState);

BOOL GTSApplication_Main(ApplicationManager *appMan, int *loopState);

BOOL GTSApplication_Exit(ApplicationManager *appMan, int *unused);

void GTSApplication_VBlankCallback(void *appStatePtr);

void GTSApplication_SetVRAMBanks(void)
{
    GXBanks banks = {
        GX_VRAM_BG_128_A,
        GX_VRAM_BGEXTPLTT_NONE,
        GX_VRAM_SUB_BG_128_C,
        GX_VRAM_SUB_BGEXTPLTT_NONE,
        GX_VRAM_OBJ_64_E,
        GX_VRAM_OBJEXTPLTT_NONE,
        GX_VRAM_SUB_OBJ_16_I,
        GX_VRAM_SUB_OBJEXTPLTT_NONE,
        GX_VRAM_TEX_0_B,
        GX_VRAM_TEXPLTT_01_FG
    };

    GXLayers_SetBanks(&banks);
}

void GTSApplication_InitPlayerData(GTSApplicationState *appState, ApplicationManager *appMan);

void GTSApplication_Noop(GTSApplicationState *appState);

void GTSApplication_InitCharTransfer(void);

void GTSApplication_InitGraphics(GTSApplicationState *appState);

void GTSApplication_InitAffineTemplate(AffineSpriteListTemplate *template, GTSApplicationState *appState, SpriteResourcesHeader *spriteResourceHeader, enum NNS_G2D_VRAM_TYPE vramType);

void GTSApplication_InitSpriteHeaders(GTSApplicationState *appState);

extern const WindowTemplate sGTSYesNoWindowTemplate;

Menu *GTSApplication_CreateYesNoMenu(BgConfig *bgConfig, int tilemapTop, int baseTile);

void GTSApplication_SetCurrentAndNextScreenInstruction(GTSApplicationState *appState, int currentInstruction, int nextInstruction);

void GTSApplication_SetSpritePosition(Sprite *sprite, int x, int y);

void *GTSApplication_DWCAlloc(DWCAllocType name, u32 size, int align);

void GTSApplication_DWCFree(DWCAllocType name, void *ptr, u32 size);

int GTSApplication_GetNetworkStrength(void);

void GTSApplication_SetNextScreenWithArgument(GTSApplicationState *appState, int nextScreen, enum ScreenArgument screenArgument);

void GTSApplication_MoveToNextScreen(GTSApplicationState *appState);

int GTSApplication_GetTextFrameDelay(GTSApplicationState *appState);

void GTSApplication_InitRenderingSystem(GTSApplicationState *appState);

void GTSApplication_CleanupGraphics(GTSApplicationState *appState);

void GTSApplication_DecrementNetworkTimer(GTSApplicationState *appState);

void GTSApplication_StartCountingBoxPokemon(GTSApplicationState *appState);

void GTSApplication_CountBoxPokemon(GTSApplicationState *appState);

void GTSApplication_AddWaitDial(GTSApplicationState *appState);

void GTSApplication_DestroyWaitDial(GTSApplicationState *appState);
