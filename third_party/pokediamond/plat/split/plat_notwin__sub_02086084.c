/* sub_02086084: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "constants/graphics.h"
#include "constants/heap.h"
#include "cutscenes/egg_hatch/graphics.h"
#include "egg_hatch.h"
#include "game_options.h"
#include "heap.h"
#include "overlay_manager.h"
#include "palette.h"
#include "pokemon_anim.h"
#include "pokemon_sprite.h"
#include "sound_playback.h"
#include "system.h"
#include "vram_transfer.h"

BOOL sub_02086084(ApplicationManager *appMan, int *state)
{
    SetVBlankCallback(NULL, NULL);
    DisableHBlank();
    Heap_Create(HEAP_ID_APPLICATION, HEAP_ID_EGG_HATCH, HEAP_SIZE_EGG_HATCH);

    EggHatchCutscene *eggHatch = ApplicationManager_NewData(appMan, sizeof(EggHatchCutscene), HEAP_ID_EGG_HATCH);
    memset(eggHatch, 0, sizeof(EggHatchCutscene));

    EggHatchApp *app = ApplicationManager_Args(appMan);

    eggHatch->app = app;
    eggHatch->graphics.renderDelay = Options_TextFrameDelay(eggHatch->app->args.options);
    eggHatch->graphics.frame = Options_Frame(eggHatch->app->args.options);
    eggHatch->graphics.g3dPipeline = EggHatch_InitG3DPipeline();
    eggHatch->graphics.monSpriteMan = PokemonSpriteManager_New(HEAP_ID_EGG_HATCH);
    eggHatch->graphics.bgConfig = BgConfig_New(HEAP_ID_EGG_HATCH);

    VramTransfer_New(64, HEAP_ID_EGG_HATCH);

    eggHatch->graphics.animMan = PokemonAnimManager_New(HEAP_ID_EGG_HATCH, 1, FALSE);
    eggHatch->graphics.plttData = PaletteData_New(HEAP_ID_EGG_HATCH);

    PaletteData_SetAutoTransparent(eggHatch->graphics.plttData, TRUE);
    PaletteData_AllocBuffer(eggHatch->graphics.plttData, PLTTBUF_MAIN_BG, PALETTE_SIZE_BYTES * 16, HEAP_ID_EGG_HATCH);
    PaletteData_AllocBuffer(eggHatch->graphics.plttData, PLTTBUF_MAIN_OBJ, PALETTE_SIZE_BYTES * 16, HEAP_ID_EGG_HATCH);
    PaletteData_AllocBuffer(eggHatch->graphics.plttData, PLTTBUF_SUB_BG, PALETTE_SIZE_BYTES * 16, HEAP_ID_EGG_HATCH);
    PaletteData_AllocBuffer(eggHatch->graphics.plttData, PLTTBUF_SUB_OBJ, PALETTE_SIZE_BYTES * 16, HEAP_ID_EGG_HATCH);

    EggHatch_InitGraphicsPlane();
    EggHatch_SetBlendAlphas();
    EggHatch_ZeroParticleSystem();

    EggHatch_InitBackgrounds(eggHatch->graphics.bgConfig);
    EggHatch_InitSpriteSystem(&eggHatch->graphics);

    Sound_StopWaveOutAndSequences();
    SetVBlankCallback(EggHatch_VBlankCallback, eggHatch);

    return TRUE;
}
