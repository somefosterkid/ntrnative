#include "evolution.h"

#include <nitro.h>
#include <string.h>

#include "generated/evolution_methods.h"
#include "generated/game_records.h"
#include "generated/items.h"
#include "generated/moves.h"
#include "generated/species.h"
#include "generated/trainer_score_events.h"

#include "struct_defs/seal_case.h"
#include "struct_defs/sprite_animation_frame.h"
#include "struct_defs/struct_0207C894.h"

#include "applications/pokemon_summary_screen/main.h"

#include "bag.h"
#include "bg_window.h"
#include "g3d_pipeline.h"
#include "game_options.h"
#include "game_records.h"
#include "graphics.h"
#include "gx_layers.h"
#include "hardware_palette.h"
#include "heap.h"
#include "mail.h"
#include "menu.h"
#include "message.h"
#include "narc.h"
#include "network_icon.h"
#include "overlay_manager.h"
#include "palette.h"
#include "party.h"
#include "pokedex.h"
#include "pokemon.h"
#include "pokemon_anim.h"
#include "pokemon_sprite.h"
#include "poketch.h"
#include "render_text.h"
#include "render_window.h"
#include "screen_fade.h"
#include "sound_playback.h"
#include "string_gf.h"
#include "string_template.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "system.h"
#include "text.h"
#include "unk_0202419C.h"
#include "unk_0207C63C.h"
#include "vram_transfer.h"

#include "constdata/const_020F410C.h"
#include "res/graphics/diploma/diploma.naix"
#include "res/text/bank/battle_strings.h"
#include "dpcall/GfGfxLoader_LoadScrnData.h"

void SysTask_Evolution(SysTask *task, void *data);
BOOL Evolution_IsDone(EvolutionData *evolutionData);
void Evolution_Free(EvolutionData *evolutionData);
void Evolution_Main(EvolutionData *evolutionData);
void Evolution_ProcessEvolutionEffects(EvolutionData *evolutionData);
void Evolution_InitGraphics(EvolutionData *evolutionData, BgConfig *bgConfig);
void Evolution_FreeBgs(BgConfig *bgConfig);
void Evolution_CreateSprites(EvolutionData *evolutionData);
void Evolution_VBlankCallback(void *data);
u8 Evolution_PrintString(EvolutionData *evolutionData, int entryID);
BOOL Evolution_TextPrinterCallback(TextPrinterTemplate *template, u16 param1);
void Evolution_NewSummaryScreenApplicationManager(EvolutionData *evolutionData);

extern const WindowTemplate sYesNowWindowTemplate;

extern const u8 summaryPages[3];

EvolutionData *Evolution_Begin(Party *party, Pokemon *mon, int targetSpecies, Options *options, int showContest, Pokedex *pokedex, Bag *bag, GameRecords *records, Poketch *poketch, int method, int flags, enum HeapID heapID);

void SysTask_Evolution(SysTask *task, void *data);

BOOL Evolution_IsDone(EvolutionData *evolutionData);

void Evolution_Free(EvolutionData *evolutionData);

enum EvolutionState {
    EVOLUTION_STATE_START_DELAY,
    EVOLUTION_STATE_START_RESET_SCREEN_BRIGHTNESS,
    EVOLUTION_STATE_PRINT_WHAT,
    EVOLUTION_STATE_WAIT_PRINT_WHAT,
    EVOLUTION_STATE_PRINT_POKEMON_IS_EVOLVING,
    EVOLUTION_STATE_WAIT_PRINT_POKEMON_IS_EVOLVING,
    EVOLUTION_STATE_START_FADE,
    EVOLUTION_STATE_CLAMP_IN,
    EVOLUTION_STATE_ANIMATION_ALTERNATE_POKEMON,
    EVOLUTION_STATE_CLAMP_OUT_AND_FADE,
    EVOLUTION_STATE_PLAY_EVOLVED_POKEMON_ANIMATION_AND_CRY,
    EVOLUTION_STATE_SET_POKEMON_VALUES_AND_PRINT_CONGRATULATIONS,
    EVOLUTION_STATE_LOG_EVOLVED_POKEMON,
    EVOLUTION_STATE_CHECK_LEARN_MOVE,
    EVOLUTION_STATE_PRINT_WANTS_TO_LEARN_MOVE,
    EVOLUTION_STATE_WAIT_PRINT_WANTS_TO_LEARN_MOVE,
    EVOLUTION_STATE_PRINT_ALREADY_KNOWS_FOUR_MOVES,
    EVOLUTION_STATE_WAIT_PRINT_ALREADY_KNOWS_FOUR_MOVES,
    EVOLUTION_STATE_PRINT_SHOULD_A_MOVE_BE_DELETED,
    EVOLUTION_STATE_WAIT_PRINT_SHOULD_A_MOVE_BE_DELETED,
    EVOLUTION_STATE_PRINT_YES_NO_SHOULD_A_MOVE_BE_DELETED,
    EVOLUTION_STATE_PROCESS_INPUT_SHOULD_A_MOVE_BE_DELETED,
    EVOLUTION_STATE_SET_SUMMARY_DATA,
    EVOLUTION_STATE_CHOOSE_MOVE_TO_DELETE,
    EVOLUTION_STATE_WAIT_FADE_FROM_SUMMARY_SCREEN,
    EVOLUTION_STATE_PRINT_ONE_TWO_THREE_POOF,
    EVOLUTION_STATE_WAIT_PRINT_ONE_TWO_THREE_POOF,
    EVOLUTION_STATE_PRINT_FORGOT_HOW_TO_USE_MOVE,
    EVOLUTION_STATE_WAIT_PRINT_FORGOT_HOW_TO_USE_MOVE,
    EVOLUTION_STATE_PRINT_AND_DOT_DOT_DOT,
    EVOLUTION_STATE_WAIT_PRINT_AND_DOT_DOT_DOT,
    EVOLUTION_STATE_PRINT_POKEMON_LEARNED_MOVE,
    EVOLUTION_STATE_PRINT_STOP_TRYING_TO_TEACH_MOVE,
    EVOLUTION_STATE_WAIT_PRINT_STOP_TRYING_TO_TEACH_MOVE,
    EVOLUTION_STATE_PRINT_YES_NO_STOP_TRYING_TO_TEACH_MOVE,
    EVOLUTION_STATE_PROCESS_INPUT_STOP_TRYING_TO_TEACH_MOVE,
    EVOLUTION_STATE_WAIT_PRINT_DID_NOT_LEARN_MOVE,
    EVOLUTION_STATE_WAIT_PRINT_POKEMON_LEARNED_MOVE,
    EVOLUTION_STATE_WAIT_LEARNED_MOVE_FANFARE,
    EVOLUTION_STATE_NO_MOVE_TO_LEARN,
    EVOLUTION_STATE_END,
    EVOLUTION_STATE_CANCEL_EVOLUTION,
    EVOLUTION_STATE_CANCEL_EVOLUTION_ANIMATION,
    EVOLUTION_STATE_PRINT_POKEMON_STOPPED_EVOLVING,
    EVOLUTION_STATE_FADE_CANCELED_EVOLUTION,
    EVOLUTION_STATE_END_CANCELED_EVOLUTION
};

void Evolution_Main(EvolutionData *evolutionData);

void Evolution_ProcessEvolutionEffects(EvolutionData *evolutionData);

void Evolution_InitGraphics(EvolutionData *evolutionData, BgConfig *bgConfig);

void Evolution_FreeBgs(BgConfig *bgConfig)
{
    GXLayers_EngineAToggleLayers(GX_PLANEMASK_BG0, 0);
    GXLayers_EngineAToggleLayers(GX_PLANEMASK_BG1, 0);
    Bg_FreeTilemapBuffer(bgConfig, BG_LAYER_MAIN_1);
    Bg_FreeTilemapBuffer(bgConfig, BG_LAYER_MAIN_2);
    Bg_FreeTilemapBuffer(bgConfig, BG_LAYER_MAIN_3);
    Bg_FreeTilemapBuffer(bgConfig, BG_LAYER_SUB_0);
}

void Evolution_CreateSprites(EvolutionData *evolutionData)
{
    PokemonSpriteTemplate monSpriteTemplate;
    Pokemon *mon;

    Pokemon_BuildSpriteTemplate(&monSpriteTemplate, evolutionData->mon, FACE_FRONT);

    evolutionData->monSprites[0] = PokemonSpriteManager_CreateSprite(evolutionData->monSpriteMan, &monSpriteTemplate, 128, 80, 0, 0, NULL, NULL);
    mon = Pokemon_New(evolutionData->heapID);

    Pokemon_Copy(evolutionData->mon, mon);
    Pokemon_SetValue(mon, MON_DATA_SPECIES, (u8 *)&evolutionData->targetSpecies);
    Pokemon_CalcLevelAndStats(mon);
    Pokemon_BuildSpriteTemplate(&monSpriteTemplate, mon, FACE_FRONT);
    Heap_Free(mon);

    evolutionData->monSprites[1] = PokemonSpriteManager_CreateSprite(evolutionData->monSpriteMan, &monSpriteTemplate, 128, 80, 0, 0, NULL, NULL);

    PokemonSprite_SetAttribute(evolutionData->monSprites[1], MON_SPRITE_SCALE_X, 0);
    PokemonSprite_SetAttribute(evolutionData->monSprites[1], MON_SPRITE_SCALE_Y, 0);
}

void Evolution_VBlankCallback(void *data);

u8 Evolution_PrintString(EvolutionData *evolutionData, int entryID);

BOOL Evolution_TextPrinterCallback(TextPrinterTemplate *template, u16 param1);

void Evolution_NewSummaryScreenApplicationManager(EvolutionData *evolutionData);
