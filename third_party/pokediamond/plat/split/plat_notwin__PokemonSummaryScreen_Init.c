#include "pch/global_pch.h"
#define ApplicationManager_Args OverlayManager_GetField18
#define ApplicationManager_NewData OverlayManager_CreateAndGetData
#define BgConfig_New BgConfig_Alloc
#define GXLayers_DisableEngineALayers GfGfx_DisableEngineAPlanes
#define GXLayers_DisableEngineBLayers GfGfx_DisableEngineBPlanes
#define GXLayers_TurnBothDispOn GfGfx_BothDispOn
#define SetAutorepeat SetKeyRepeatTimers
#define SetMonData sub_0207AAB0
#define SetVBlankCallback Main_SetVBlankIntrCB
#define SetVRAMBanks sub_02079F58
#define SetupBgs sub_02079F78
/* LoadBgGraphics: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/pokemon_summary_screen/main.h"
#include "bg_window.h"
#include "constants/heap.h"
#include "graphics.h"

#include "applications/pokemon_summary_screen/main.h"
#include <nitro.h>
#include <string.h>
#include "constants/battle/condition.h"
#include "constants/contests.h"
#include "constants/flavor.h"
#include "constants/moves.h"
#include "constants/pokemon.h"
#include "constants/string.h"
#include "generated/species.h"
#include "applications/poffin_case/main.h"
#include "applications/pokemon_summary_screen/3d_anim.h"
#include "applications/pokemon_summary_screen/main.h"
#include "applications/pokemon_summary_screen/sprites.h"
#include "applications/pokemon_summary_screen/subscreen.h"
#include "applications/pokemon_summary_screen/window.h"
#include "bg_window.h"
#include "font.h"
#include "font_special_chars.h"
#include "game_options.h"
#include "graphics.h"
#include "gx_layers.h"
#include "heap.h"
#include "item.h"
#include "message.h"
#include "move_table.h"
#include "narc.h"
#include "network_icon.h"
#include "overlay_manager.h"
#include "palette.h"
#include "party.h"
#include "pokemon.h"
#include "pokemon_anim.h"
#include "pokemon_sprite.h"
#include "render_window.h"
#include "ribbon.h"
#include "savedata.h"
#include "screen_fade.h"
#include "sound.h"
#include "sound_chatot.h"
#include "sound_playback.h"
#include "sprite.h"
#include "sprite_system.h"
#include "string_gf.h"
#include "string_template.h"
#include "system.h"
#include "system_flags.h"
#include "touch_pad.h"
#include "trainer_info.h"
#include "unk_0208C098.h"
#include "unk_02094EDC.h"
#include "vars_flags.h"
#include "vram_transfer.h"
#include "constdata/const_020F410C.h"
#include "res/graphics/pokemon_summary_screen/pl_pst_gra.naix"
#include "res/text/bank/pokemon_summary_screen.h"


#define HEAP_ALLOCATION_SIZE 0x40000

void LoadBgGraphics(PokemonSummaryScreen *summaryScreen);
void TryHideContestPages(PokemonSummaryScreen *summaryScreen);
void SetVRAMBanks(void);
void SetupBgs(BgConfig *bgConfig);
void SetAlphaBlending(void);
void InitializeStringsAndCopyOTName(PokemonSummaryScreen *summaryScreen);
void SetMonData(PokemonSummaryScreen *summaryScreen);
void SetupInitialPageGfx(PokemonSummaryScreen *summaryScreen);
void PokemonSummaryScreenVBlank(void *data);

int PokemonSummaryScreen_Init(ApplicationManager *appMan, int *state)
{
    SetVBlankCallback(NULL, NULL);
    DisableHBlank();
    GXLayers_DisableEngineALayers();
    GXLayers_DisableEngineBLayers();

    GX_SetVisiblePlane(0);
    GXS_SetVisiblePlane(0);
    GX_SetVisibleWnd(GX_WNDMASK_NONE);
    GXS_SetVisibleWnd(GX_WNDMASK_NONE);
    G2_BlendNone();
    G2S_BlendNone();

    SetAutorepeat(4, 8);
    Heap_Create(HEAP_ID_APPLICATION, HEAP_ID_POKEMON_SUMMARY_SCREEN, HEAP_ALLOCATION_SIZE);

    PokemonSummaryScreen *summaryScreen = ApplicationManager_NewData(appMan, sizeof(PokemonSummaryScreen), HEAP_ID_POKEMON_SUMMARY_SCREEN);

    memset(summaryScreen, 0, sizeof(PokemonSummaryScreen));

    summaryScreen->data = ApplicationManager_Args(appMan);
    summaryScreen->bgConfig = BgConfig_New(HEAP_ID_POKEMON_SUMMARY_SCREEN);
    summaryScreen->monSprite.monAnimMan = PokemonAnimManager_New(HEAP_ID_POKEMON_SUMMARY_SCREEN, 1, TRUE);

    Font_UseImmediateGlyphAccess(FONT_SYSTEM, HEAP_ID_POKEMON_SUMMARY_SCREEN);
    EnableTouchPad();
    InitializeTouchPad(4);
    TryHideContestPages(summaryScreen);
    SetVRAMBanks();
    SetupBgs(summaryScreen->bgConfig);
    LoadBgGraphics(summaryScreen);
    SetAlphaBlending();
    PokemonSummaryScreen_Setup3DGfx(summaryScreen);
    InitializeStringsAndCopyOTName(summaryScreen);
    SetMonData(summaryScreen);
    PokemonSummaryScreen_InitSpriteResources(summaryScreen);
    PokemonSummaryScreen_SetDefaultSpriteStates(summaryScreen);
    PokemonSummaryScreen_LoadMonSprite(summaryScreen);
    PokemonSummaryScreen_SetCaughtBallGfx(summaryScreen);
    PokemonSummaryScreen_UpdateStatusIcon(summaryScreen);
    PokemonSummaryScreen_DrawStaticWindows(summaryScreen);
    SetupInitialPageGfx(summaryScreen);
    PokemonSummaryScreen_SetSubscreenType(summaryScreen);
    PokemonSummaryScreen_SetupCamera(summaryScreen);
    SetVBlankCallback(PokemonSummaryScreenVBlank, summaryScreen);
    GXLayers_TurnBothDispOn();
    Sound_SetSceneAndPlayBGM(SOUND_SCENE_SUB_61, SEQ_NONE, 0);
    NetworkIcon_InitIfConnected();

    return TRUE;
}
