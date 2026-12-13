/* CapsuleMenu_Init: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/capsule_menu/defs.h"
#include "applications/capsule_menu/graphics.h"
#include "applications/capsule_menu/main.h"
#include "applications/capsule_menu/manager.h"
#include "ball_seal_info.h"
#include "bg_window.h"
#include "constants/ball_capsule.h"
#include "constants/graphics.h"
#include "constants/heap.h"
#include "game_options.h"
#include "generated/seals.h"
#include "heap.h"
#include "nitro/fs/file.h"
#include "overlay_manager.h"
#include "palette.h"
#include "pokemon.h"
#include "pokemon_anim.h"
#include "pokemon_sprite.h"
#include "sound.h"
#include "struct_defs/seal_case.h"
#include "struct_defs/species.h"
#include "system.h"
#include "touch_pad.h"
#include "vram_transfer.h"
#include "dp_mon_data.h"

int CapsuleMenu_Init(ApplicationManager *appMan, int *unused)
{
    CapsuleAppManager *capsuleAppMan;
    CapsuleAppData *sealAppData;
    int i;
    int capsuleId;
    BallCapsule *capsule;
    int optionsFrame;
    u32 result;

    Heap_Create(HEAP_ID_APPLICATION, HEAP_ID_53, 0x80000);
    CapsuleManager_InitGraphicsPlane(HEAP_ID_53);
    CapsuleManager_SetNormalAlpha();

    capsuleAppMan = ApplicationManager_NewData(appMan, sizeof(CapsuleAppManager), HEAP_ID_53);
    memset(capsuleAppMan, 0, sizeof(CapsuleAppManager));

    capsuleAppMan->graphicsMan.pipelineBuffers = CapsuleGraphics_PipelineInit();
    sealAppData = ApplicationManager_Args(appMan);
    capsuleAppMan->appData = sealAppData;
    capsuleAppMan->pokemon = Pokemon_New(HEAP_ID_53);
    capsuleAppMan->graphicsMan.index = 0xFF;
    capsuleAppMan->sealPages.page = 0;

    capsuleAppMan->sealPages.maxPage = SealCase_CountUniqueSeals(capsuleAppMan->appData->sealCase) / 8 + 1;

    if (capsuleAppMan->sealPages.maxPage > (SEAL_ID_MAX / 8)) {
        capsuleAppMan->sealPages.maxPage = (SEAL_ID_MAX / 8);
    }

    capsuleAppMan->capsuleIndex[0] = CapsuleMenu_GetCapsuleIndex(capsuleAppMan->appData);
    capsuleAppMan->capsuleIndex[1] = CapsuleMenu_GetCapsuleIndex(capsuleAppMan->appData);

    capsuleAppMan->sealCount = SealCase_GetSealsObtained(capsuleAppMan->appData->sealCase);

    for (i = 0; i < CAPSULE_NUM; i++) {
        capsule = SealCase_GetCapsuleById(capsuleAppMan->appData->sealCase, i);
        capsuleAppMan->capsules[i].pokemonIndex = 0xFF;
        capsuleAppMan->capsules[i].capsule = capsule;
    }

    for (i = 0; i < 6; i++) {
        if (capsuleAppMan->appData->pokemon[i] == NULL) {
            continue;
        }

        capsuleId = Pokemon_GetValue(capsuleAppMan->appData->pokemon[i], MON_DATA_BALL_CAPSULE_ID, 0);

        if (capsuleId != 0) {
            capsuleAppMan->capsules[capsuleId - 1].pokemonIndex = i;
        }
    }

    capsuleAppMan->graphicsMan.bgConfig = BgConfig_New(HEAP_ID_53);
    VramTransfer_New(64, HEAP_ID_53);
    capsuleAppMan->graphicsMan.paletteData = PaletteData_New(HEAP_ID_53);
    PaletteData_SetAutoTransparent(capsuleAppMan->graphicsMan.paletteData, TRUE);
    PaletteData_AllocBuffer(capsuleAppMan->graphicsMan.paletteData, PLTTBUF_MAIN_BG, PALETTE_SIZE_BYTES * 16, HEAP_ID_53);
    PaletteData_AllocBuffer(capsuleAppMan->graphicsMan.paletteData, PLTTBUF_SUB_BG, PALETTE_SIZE_BYTES * 16, HEAP_ID_53);
    PaletteData_AllocBuffer(capsuleAppMan->graphicsMan.paletteData, PLTTBUF_MAIN_OBJ, PALETTE_SIZE_BYTES * 16, HEAP_ID_53);
    PaletteData_AllocBuffer(capsuleAppMan->graphicsMan.paletteData, PLTTBUF_SUB_OBJ, PALETTE_SIZE_BYTES * 16, HEAP_ID_53);

    CapsuleManager_InitBgConfig(capsuleAppMan->graphicsMan.bgConfig);
    CapsuleGraphics_AllocTexPlttVram();

    capsuleAppMan->graphicsMan.pokemonSpriteManager = PokemonSpriteManager_New(HEAP_ID_53);
    capsuleAppMan->graphicsMan.pokemonAnimManager = PokemonAnimManager_New(HEAP_ID_53, 1, FALSE);

    optionsFrame = Options_Frame(capsuleAppMan->appData->options);
    CapsuleGraphics_LoadMainWindow(capsuleAppMan->graphicsMan.bgConfig, capsuleAppMan->graphicsMan.paletteData, optionsFrame);
    CapsuleGraphics_LoadSubWindow(capsuleAppMan->graphicsMan.bgConfig, capsuleAppMan->graphicsMan.paletteData, optionsFrame);

    CapsuleGraphics_InitSpriteManager(&capsuleAppMan->graphicsMan);

    EnableTouchPad();
    result = InitializeTouchPad(4);

    if (result != 1) {
        (void)0;
    }

    CapsuleManager_InitTouchRects(capsuleAppMan);
    SetVBlankCallback(CapsuleManager_VBlankCallback, capsuleAppMan);
    CapsuleGraphics_InitFontOAMManager(capsuleAppMan);
    Sound_SetSceneAndPlayBGM(SOUND_SCENE_SUB_59, SEQ_NONE, 0);

    return 1;
}
