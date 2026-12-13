/* PokemonSummaryScreen_Exit: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c+hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/pokemon_summary_screen/3d_anim.h"
#include "applications/pokemon_summary_screen/main.h"
#include "applications/pokemon_summary_screen/sprites.h"
#include "applications/pokemon_summary_screen/window.h"
#include "bg_window.h"
#include "constants/heap.h"
#include "font.h"
#include "heap.h"
#include "nitro/gx/g2.h"
#include "overlay_manager.h"
#include "system.h"
#include "touch_pad.h"
#include "vram_transfer.h"

void *OverlayManager_GetData(ApplicationManager *appMan);

void sub_0207A08C(BgConfig *bgConfig);
void FreeStrings(PokemonSummaryScreen *summaryScreen);

int PokemonSummaryScreen_Exit(ApplicationManager *appMan, int *state) {
    PokemonSummaryScreen *summaryScreen = OverlayManager_GetData(appMan);

    SetVBlankCallback(NULL, NULL);
    PokemonSummaryScreen_FreeCameraAndMonSprite(summaryScreen);
    PokemonSummaryScreen_FreeSpriteResources(summaryScreen);
    PokemonSummaryScreen_RemoveWindows(summaryScreen);
    sub_0207A08C(summaryScreen->bgConfig);
    DisableTouchPad();
    VramTransfer_Free();
    FreeStrings(summaryScreen);
    Font_UseLazyGlyphAccess(FONT_SYSTEM);

    G2_BlendNone();

    ApplicationManager_FreeData(appMan);
    Heap_Destroy(HEAP_ID_19);

    return TRUE;
}
