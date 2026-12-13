#include "pch/global_pch.h"
#define ApplicationManager_Data OverlayManager_GetData
#define ApplicationManager_FreeData OverlayManager_FreeData
#define Bg_FreeTilemapBuffer FreeBgTilemapBuffer
#define FieldTask_GetEnv TaskManager_GetEnvironment
#define FieldTask_GetFieldSystem TaskManager_GetFieldSystem
#define FieldTransition_StartMap CallTask_RestoreOverworld
#define GXLayers_EngineAToggleLayers GfGfx_EngineATogglePlanes
#define GXLayers_EngineBToggleLayers GfGfx_EngineBTogglePlanes
#define MapHeader_GetMapLabelTextID MapHeader_GetMapSec
#define NamingScreenArgs_Init sub_02077A84
#define PaletteData_FreeBuffer PaletteData_FreeBuffers
#define PokemonAnimManager_Free sub_02014C28
#define PokemonSpriteManager_Free sub_020072E8
#define Pokemon_GetValue GetMonData
#define Pokemon_SetValue SetMonData
#define SaveData_GetOptions Save_PlayerData_GetOptionsAddr
#define SaveData_GetTrainerInfo Save_PlayerData_GetProfile
#define SaveData_UpdateCatchRecords sub_0202C144
#define sEggHatchAppTemplate UNK_020FCE14
#include "egg_hatch.h"

#include <nitro.h>
#include <string.h>

#include "generated/game_records.h"
#include "generated/species.h"

#include "applications/naming_screen.h"
#include "cutscenes/egg_hatch/graphics.h"
#include "cutscenes/egg_hatch/main.h"
#include "field/field_system.h"
#include "overlay005/daycare.h"

#include "bg_window.h"
#include "field_system.h"
#include "field_task.h"
#include "field_transition.h"
#include "g3d_pipeline.h"
#include "game_options.h"
#include "game_records.h"
#include "gx_layers.h"
#include "heap.h"
#include "map_header.h"
#include "narc.h"
#include "overlay_manager.h"
#include "palette.h"
#include "pokemon.h"
#include "pokemon_anim.h"
#include "pokemon_sprite.h"
#include "save_catchrecords.h"
#include "save_player.h"
#include "screen_fade.h"
#include "sound_playback.h"
#include "system.h"
#include "trainer_info.h"
#include "unk_02092494.h"
#include "vram_transfer.h"

FS_EXTERN_OVERLAY(egg_hatch_cutscene);

BOOL EggHatch_Init(ApplicationManager *appMan, int *state);
BOOL EggHatch_Main(ApplicationManager *appMan, int *state);
BOOL sub_020861DC(ApplicationManager *appMan, int *state);

extern const ApplicationManagerTemplate sEggHatchAppTemplate;

BOOL EggHatch_Init(ApplicationManager *appMan, int *state);

BOOL EggHatch_Main(ApplicationManager *appMan, int *state);

BOOL sub_020861DC(ApplicationManager *appMan, int *state)
{
    EggHatchCutscene *eggHatch = ApplicationManager_Data(appMan);

    G3DPipelineBuffers_Free(eggHatch->graphics.g3dPipeline);

    GXLayers_EngineAToggleLayers(GX_PLANEMASK_BG0, FALSE);
    GXLayers_EngineAToggleLayers(GX_PLANEMASK_BG1, FALSE);
    GXLayers_EngineAToggleLayers(GX_PLANEMASK_BG0 | GX_PLANEMASK_BG1, FALSE);
    GXLayers_EngineBToggleLayers(GX_PLANEMASK_BG2, FALSE);

    PaletteData_FreeBuffer(eggHatch->graphics.plttData, PLTTBUF_MAIN_BG);
    PaletteData_FreeBuffer(eggHatch->graphics.plttData, PLTTBUF_MAIN_OBJ);
    PaletteData_FreeBuffer(eggHatch->graphics.plttData, PLTTBUF_SUB_BG);
    PaletteData_FreeBuffer(eggHatch->graphics.plttData, PLTTBUF_SUB_OBJ);
    PaletteData_Free(eggHatch->graphics.plttData);

    Bg_FreeTilemapBuffer(eggHatch->graphics.bgConfig, BG_LAYER_MAIN_1);
    Bg_FreeTilemapBuffer(eggHatch->graphics.bgConfig, BG_LAYER_MAIN_2);
    Bg_FreeTilemapBuffer(eggHatch->graphics.bgConfig, BG_LAYER_MAIN_3);
    Bg_FreeTilemapBuffer(eggHatch->graphics.bgConfig, BG_LAYER_SUB_0);

    Heap_Free(eggHatch->graphics.bgConfig);
    VramTransfer_Free();
    PokemonSpriteManager_Free(eggHatch->graphics.monSpriteMan);
    PokemonAnimManager_Free(eggHatch->graphics.animMan);

    EggHatch_FreeSpriteSystem(&eggHatch->graphics);

    ApplicationManager_FreeData(appMan);
    Heap_Destroy(HEAP_ID_EGG_HATCH);

    return TRUE;
}

BOOL FieldTask_HatchEgg(FieldTask *fieldTask)
{
    EggHatchApp *app = FieldTask_GetEnv(fieldTask);

    switch (app->state) {
    case 0:
        Egg_CreateHatchedMon(app->args.mon, HEAP_ID_FIELD2);
        FieldTransition_FinishMap(fieldTask);
        app->state++;
        break;
    case 1:
        FieldTask_RunApplication(fieldTask, &sEggHatchAppTemplate, app);
        app->state++;
        break;
    case 2: {
        FieldSystem *fieldSystem = FieldTask_GetFieldSystem(fieldTask);

        Pokemon *mon = app->args.mon;
        TrainerInfo *trainerInfo = SaveData_GetTrainerInfo(FieldSystem_GetSaveData(fieldSystem));
        int location = MapHeader_GetMapLabelTextID(fieldSystem->location->mapHeaderID);
        int isEgg = FALSE;

        Pokemon_SetValue(mon, MON_DATA_IS_EGG, &isEgg);
        UpdateMonStatusAndTrainerInfo(mon, trainerInfo, 6, location, HEAP_ID_FIELD2);
        Pokemon_SetValue(mon, MON_DATA_SPECIES_NAME, NULL);

        SaveData_UpdateCatchRecords(FieldSystem_GetSaveData(fieldSystem), app->args.mon);

        if (app->nicknameMon == TRUE) {
            app->state = 3;
        } else {
            app->state = 5;
        }
    } break;
    case 3: {
        FieldSystem *fieldSystem = FieldTask_GetFieldSystem(fieldTask);

        int species = Pokemon_GetValue(app->args.mon, MON_DATA_SPECIES, 0);

        app->nameScreenArgs = NamingScreenArgs_Init(HEAP_ID_FIELD2, NAMING_SCREEN_TYPE_POKEMON, species, MON_NAME_LEN, SaveData_GetOptions(FieldSystem_GetSaveData(fieldSystem)));
        app->nameScreenArgs->monGender = Pokemon_GetValue(app->args.mon, MON_DATA_GENDER, NULL);
        app->nameScreenArgs->monForm = Pokemon_GetValue(app->args.mon, MON_DATA_FORM, NULL);
        FieldTask_RunApplication(fieldTask, &gNamingScreenAppTemplate, app->nameScreenArgs);
        app->state++;
    } break;
    case 4:
        if (app->nameScreenArgs->returnCode == NAMING_SCREEN_CODE_OK) {
            Pokemon_SetValue(app->args.mon, MON_DATA_NICKNAME_STRING_AND_FLAG, app->nameScreenArgs->textInputStr);
        }

        NamingScreenArgs_Free(app->nameScreenArgs);
        app->state++;
        break;
    case 5:
        FieldTransition_StartMap(fieldTask);
        app->state++;
        break;
    case 6:
        Heap_Free(app);
        return TRUE;
    }

    return FALSE;
}

void EggHatch_HatchEgg(FieldTask *task, void *args);
