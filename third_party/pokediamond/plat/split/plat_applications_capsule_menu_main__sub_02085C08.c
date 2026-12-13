#include "applications/capsule_menu/main.h"

#include <nitro.h>
#include <string.h>

#include "struct_decls/tv_broadcast.h"
#include "struct_defs/seal_case.h"

#include "applications/capsule_menu/defs.h"
#include "applications/capsule_menu/graphics.h"
#include "applications/capsule_menu/manager.h"
#include "applications/capsule_menu/placement.h"
#include "applications/party_menu/defs.h"
#include "applications/party_menu/main.h"
#include "field/field_system.h"
#include "savedata/save_table.h"

#include "bag.h"
#include "ball_seal_info.h"
#include "bg_window.h"
#include "field_task.h"
#include "field_transition.h"
#include "g3d_pipeline.h"
#include "game_options.h"
#include "game_overlay.h"
#include "gx_layers.h"
#include "heap.h"
#include "mail.h"
#include "narc.h"
#include "overlay_manager.h"
#include "palette.h"
#include "party.h"
#include "pokemon.h"
#include "pokemon_anim.h"
#include "pokemon_sprite.h"
#include "save_player.h"
#include "savedata.h"
#include "screen_fade.h"
#include "sound.h"
#include "system.h"
#include "touch_pad.h"
#include "touch_screen_actions.h"
#include "tv_segment.h"
#include "vram_transfer.h"

#include "constdata/const_020F64C0.h"

FS_EXTERN_OVERLAY(overlay11);
FS_EXTERN_OVERLAY(battle_anim);
FS_EXTERN_OVERLAY(capsule_menu);

typedef struct {
    int unk_00;
} UnkStruct_02097F38_sub1;

typedef struct {
    CapsuleAppManager *capsuleAppMan;
    UnkStruct_02097F38_sub1 *unk_04;
    CapsuleAppData *appData;
    PartyMenu *partyMenu;
    SaveData *saveData;
    int state;
} CapsuleMenuFieldTask;

static int CapsuleMenu_Init(ApplicationManager *appMan, int *unused);
static int CapsuleMenu_Main(ApplicationManager *appMan, int *field);
int CapsuleMenu_Exit(ApplicationManager *appMan, int *unused);

extern const ApplicationManagerTemplate appManTemplate;

int CapsuleMenu_Init(ApplicationManager *appMan, int *unused);

int CapsuleMenu_Main(ApplicationManager *appMan, int *field);

int CapsuleMenu_Exit(ApplicationManager *appMan, int *unused)
{
    CapsuleAppManager *capsuleAppMan = ApplicationManager_Data(appMan);

    GXLayers_EngineAToggleLayers(GX_PLANEMASK_BG0, 0);
    GXLayers_EngineAToggleLayers(GX_PLANEMASK_BG1, 0);
    GXLayers_EngineAToggleLayers(GX_PLANEMASK_BG2, 0);
    GXLayers_EngineAToggleLayers(GX_PLANEMASK_BG3, 0);
    GXLayers_EngineBToggleLayers(GX_PLANEMASK_BG0, 0);
    GXLayers_EngineBToggleLayers(GX_PLANEMASK_BG1, 0);
    GXLayers_EngineBToggleLayers(GX_PLANEMASK_BG2, 0);
    GXLayers_EngineBToggleLayers(GX_PLANEMASK_BG3, 0);
    Bg_FreeTilemapBuffer(capsuleAppMan->graphicsMan.bgConfig, 1);
    Bg_FreeTilemapBuffer(capsuleAppMan->graphicsMan.bgConfig, 2);
    Bg_FreeTilemapBuffer(capsuleAppMan->graphicsMan.bgConfig, 3);
    Bg_FreeTilemapBuffer(capsuleAppMan->graphicsMan.bgConfig, 4);
    Bg_FreeTilemapBuffer(capsuleAppMan->graphicsMan.bgConfig, 5);
    Bg_FreeTilemapBuffer(capsuleAppMan->graphicsMan.bgConfig, 6);
    Bg_FreeTilemapBuffer(capsuleAppMan->graphicsMan.bgConfig, 7);
    Heap_Free(capsuleAppMan->graphicsMan.bgConfig);
    PaletteData_FreeBuffer(capsuleAppMan->graphicsMan.paletteData, PLTTBUF_MAIN_BG);
    PaletteData_FreeBuffer(capsuleAppMan->graphicsMan.paletteData, PLTTBUF_SUB_BG);
    PaletteData_FreeBuffer(capsuleAppMan->graphicsMan.paletteData, PLTTBUF_MAIN_OBJ);
    PaletteData_FreeBuffer(capsuleAppMan->graphicsMan.paletteData, PLTTBUF_SUB_OBJ);
    PaletteData_Free(capsuleAppMan->graphicsMan.paletteData);
    CapsuleMenu_SetCapsuleIndex(capsuleAppMan->appData, capsuleAppMan->capsuleIndex[0]);
    Heap_Free(capsuleAppMan->pokemon);
    SealPlacement_FreeInactiveSeals(capsuleAppMan);
    TouchScreenActions_Free(capsuleAppMan->graphicsMan.touchScreenActions);
    PokemonSpriteManager_Free(capsuleAppMan->graphicsMan.pokemonSpriteManager);
    PokemonAnimManager_Free(capsuleAppMan->graphicsMan.pokemonAnimManager);
    CapsuleGraphics_FreeFonts(capsuleAppMan);
    CapsuleGraphics_FreeSpriteSystem(&capsuleAppMan->graphicsMan);
    VramTransfer_Free();
    G3DPipelineBuffers_Free(capsuleAppMan->graphicsMan.pipelineBuffers);
    CapsuleManager_Deinit(HEAP_ID_53);
    ApplicationManager_FreeData(appMan);

    u32 result;

    result = DisableTouchPad();

    if (result != 1) {
        (void)0;
    }

    Heap_Destroy(HEAP_ID_53);
    Overlay_UnloadByID(FS_OVERLAY_ID(battle_anim));

    return 1;
}

Pokemon *CapsuleMenu_GetPokemonIndex(CapsuleAppData *appData, int index);

u8 CapsuleMenu_GetCapsuleIndex(CapsuleAppData *appData);

void CapsuleMenu_SetCapsuleIndex(CapsuleAppData *appData, u8 value);

u8 CapsuleMenu_GetAction(CapsuleAppData *appData);

void CapsuleMenu_SetAction(CapsuleAppData *appData, u8 value);

BOOL CapsuleMenu_FieldTaskCB(FieldTask *fieldTask);

void CapsuleMenu_StartFieldTask(FieldTask *task, SaveData *saveData);

typedef struct {
    u16 memberIdx;
    u8 nameIndex;
    u8 unused;
    u8 particleIndex;
    u8 isAlphabetSeal;
    u16 price;
    u8 nonAlphabetIndex; // index, ignores alphabet seals in the count
} SealTypeValues;

extern const SealTypeValues sealTypeValues[SEAL_ID_MAX];

int CapsuleMenu_GetSealMemberIdx(u8 index);

int CapsuleMenu_GetSealNameIndex(u8 index);

int CapsuleMenu_GetSealParticleIndex(u8 index);

int CapsuleMenu_IsAlphabetSeal(u8 index);

int CapsuleMenu_GetSealPrice(u8 index);

int CapsuleMenu_GetSealNonAlphabetIndex(u8 index);
