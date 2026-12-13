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
void GTSApplication_Noop(GTSApplicationState *appState);
void GTSApplication_InitCharTransfer(void);
void GTSApplication_InitGraphics(GTSApplicationState *appState);
void GTSApplication_InitSpriteHeaders(GTSApplicationState *appState);
void GTSApplication_DWCFree(DWCAllocType name, void *ptr, u32 size);
void *GTSApplication_DWCAlloc(DWCAllocType name, u32 size, int align);
void GTSApplication_InitRenderingSystem(GTSApplicationState *appState);
void GTSApplication_CleanupGraphics(GTSApplicationState *appState);
void GTSApplication_DecrementNetworkTimer(GTSApplicationState *appState);
void GTSApplication_CountBoxPokemon(GTSApplicationState *appState);

extern NNSFndHeapHandle sGTSHeapHandle;

// gtsApplicationScreens { init, main, exit }
extern int (*gtsApplicationScreens[10][3])(GTSApplicationState *, int);

extern GTSApplicationState *unused_GTSApplicationState;

BOOL GTSApplication_Init(ApplicationManager *appMan, int *loopState);

BOOL GTSApplication_Main(ApplicationManager *appMan, int *loopState);

BOOL GTSApplication_Exit(ApplicationManager *appMan, int *unused);

void GTSApplication_VBlankCallback(void *appStatePtr);

void GTSApplication_SetVRAMBanks(void);

void GTSApplication_InitPlayerData(GTSApplicationState *appState, ApplicationManager *appMan);

void GTSApplication_Noop(GTSApplicationState *appState);

void GTSApplication_InitCharTransfer(void);

void GTSApplication_InitGraphics(GTSApplicationState *appState);

void GTSApplication_InitAffineTemplate(AffineSpriteListTemplate *template, GTSApplicationState *appState, SpriteResourcesHeader *spriteResourceHeader, enum NNS_G2D_VRAM_TYPE vramType);

void GTSApplication_InitSpriteHeaders(GTSApplicationState *appState);

extern const WindowTemplate sGTSYesNoWindowTemplate;

Menu *GTSApplication_CreateYesNoMenu(BgConfig *bgConfig, int tilemapTop, int baseTile)
{
    WindowTemplate template = sGTSYesNoWindowTemplate;
    template.tilemapTop = tilemapTop;
    template.baseTile = baseTile;

    return Menu_MakeYesNoChoice(bgConfig, &template, 1 + SCROLLING_MESSAGE_BOX_TILE_COUNT, 11, HEAP_ID_62);
}

void GTSApplication_SetCurrentAndNextScreenInstruction(GTSApplicationState *appState, int currentInstruction, int nextInstruction)
{
    appState->currentScreenInstruction = currentInstruction;
    appState->nextScreenInstruction = nextInstruction;
}

void GTSApplication_SetSpritePosition(Sprite *sprite, int x, int y)
{
    VecFx32 pos;

    pos.x = FX32_CONST(x);
    pos.y = FX32_CONST(y);
    pos.z = 0;

    Sprite_SetPosition(sprite, &pos);
}

void *GTSApplication_DWCAlloc(DWCAllocType name, u32 size, int align)
{
    UNUSED(name);

    OSIntrMode oldInterruptMode = OS_DisableInterrupts();
    void *ptr = NNS_FndAllocFromExpHeapEx(sGTSHeapHandle, size, align);

    OS_RestoreInterrupts(oldInterruptMode);

    return ptr;
}

void GTSApplication_DWCFree(DWCAllocType name, void *ptr, u32 size)
{
    UNUSED(name);
    UNUSED(size);

    if (!ptr) {
        return;
    }

    OSIntrMode oldInterruptMode = OS_DisableInterrupts();

    NNS_FndFreeToExpHeap(sGTSHeapHandle, ptr);
    OS_RestoreInterrupts(oldInterruptMode);
}

int GTSApplication_GetNetworkStrength(void)
{
    return WM_LINK_LEVEL_3 - DWC_GetLinkLevel();
}

void GTSApplication_SetNextScreenWithArgument(GTSApplicationState *appState, int nextScreen, enum ScreenArgument screenArgument)
{
    appState->nextScreen = nextScreen;
    appState->screenArgument = screenArgument;
}

void GTSApplication_MoveToNextScreen(GTSApplicationState *appState)
{
    appState->previousScreen = appState->screenId;
    appState->screenId = appState->nextScreen;
}

int GTSApplication_GetTextFrameDelay(GTSApplicationState *appState)
{
    return Options_TextFrameDelay(appState->playerData->options);
}

void GTSApplication_InitRenderingSystem(GTSApplicationState *appState)
{
    GTSApplication_SetVRAMBanks();
    GTSApplication_InitCharTransfer();
    GTSApplication_InitGraphics(appState);
    GTSApplication_InitSpriteHeaders(appState);

    SetVBlankCallback(GTSApplication_VBlankCallback, appState);
}

void GTSApplication_CleanupGraphics(GTSApplicationState *appState);

void GTSApplication_DecrementNetworkTimer(GTSApplicationState *appState);

void GTSApplication_StartCountingBoxPokemon(GTSApplicationState *appState);

void GTSApplication_CountBoxPokemon(GTSApplicationState *appState);

void GTSApplication_AddWaitDial(GTSApplicationState *appState);

void GTSApplication_DestroyWaitDial(GTSApplicationState *appState);
