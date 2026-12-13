#include "clear_game.h"

#include <nitro.h>
#include <string.h>

#include "constants/field_base_tiles.h"
#include "constants/heap.h"
#include "constants/narc.h"
#include "generated/game_records.h"
#include "generated/text_banks.h"

#include "struct_defs/clear_game_player_info.h"
#include "struct_defs/hall_of_fame_display_data.h"

#include "field/field_system.h"
#include "savedata/save_table.h"

#include "bg_window.h"
#include "field_message.h"
#include "field_overworld_state.h"
#include "field_task.h"
#include "game_options.h"
#include "game_records.h"
#include "gx_layers.h"
#include "hall_of_fame_entries.h"
#include "heap.h"
#include "item_use_pokemon.h"
#include "location.h"
#include "main.h"
#include "message.h"
#include "message_util.h"
#include "party.h"
#include "pokedex.h"
#include "render_window.h"
#include "rtc.h"
#include "save_player.h"
#include "savedata.h"
#include "screen_fade.h"
#include "sound_playback.h"
#include "string_gf.h"
#include "string_template.h"
#include "system_flags.h"
#include "trainer_info.h"
#include "unk_0203D1B8.h"
#include "unk_02054884.h"
#include "unk_020559DC.h"
#include "vars_flags.h"

#include "res/text/bank/common_strings.h"

typedef struct ClearGameStruct {
    BOOL gameCompleted;
    HallOfFameDisplayData displayData;
    ClearGamePlayerInfo playerInfo;
    Window window;
    String *string;
    void *dial;
    int printerID;
    int delay;
} ClearGameStruct;

void sub_02052F28(FieldSystem *fieldSystem, ClearGameStruct *clearGameStruct);
static void sub_02052FA8(FieldSystem *fieldSystem, ClearGameStruct *clearGameStruct);
static void sub_02053028(FieldSystem *fieldSystem, ClearGameStruct *clearGameStruct, int saveResult);
static void ClearGame_FreeStringDestroyDialClearWindow(ClearGameStruct *clearGameStruct);
static void ClearGame_FreeStringRemoveWindowFreeTilemapBuffer(FieldSystem *fieldSystem, ClearGameStruct *clearGameStruct);
static BOOL ClearGame_FieldMessageFinishedPrinting(ClearGameStruct *clearGameStruct);

void ClearGame_AddHallOfFameEntry(FieldSystem *fieldSystem, BOOL gameCompleted);

BOOL FieldTask_DoClearGameSequence(FieldTask *task);

void ClearGame(FieldTask *task);

void sub_02052F28(FieldSystem *fieldSystem, ClearGameStruct *clearGameStruct)
{
    static const GXBanks v0 = {
        GX_VRAM_BG_128_B,
        GX_VRAM_BGEXTPLTT_NONE,
        GX_VRAM_SUB_BG_128_C,
        GX_VRAM_SUB_BGEXTPLTT_NONE,
        GX_VRAM_OBJ_64_E,
        GX_VRAM_OBJEXTPLTT_NONE,
        GX_VRAM_SUB_OBJ_16_I,
        GX_VRAM_SUB_OBJEXTPLTT_NONE,
        GX_VRAM_TEX_0_A,
        GX_VRAM_TEXPLTT_01_FG
    };
    static const GraphicsModes v1 = {
        GX_DISPMODE_GRAPHICS,
        GX_BGMODE_0,
        GX_BGMODE_0,
        GX_BG0_AS_2D
    };
    static const BgTemplate v2 = {
        .x = 0,
        .y = 0,
        .bufferSize = 0x800,
        .baseTile = 0,
        .screenSize = BG_SCREEN_SIZE_256x256,
        .colorMode = GX_BG_COLORMODE_16,
        .screenBase = 0,
        .charBase = 0,
        .bgExtPltt = GX_BG_EXTPLTT_01,
        .priority = 1,
        .areaOver = 0,
        .mosaic = FALSE,
    };

    clearGameStruct->string = NULL;
    clearGameStruct->dial = NULL;

    Window_Init(&clearGameStruct->window);
    GXLayers_SetBanks(&v0);

    GX_SetDispSelect(GX_DISP_SELECT_MAIN_SUB);

    SetAllGraphicsModes(&v1);
    Bg_MaskPalette(BG_LAYER_MAIN_3, 0x0);
    Bg_InitFromTemplate(fieldSystem->bgConfig, BG_LAYER_MAIN_3, &v2, 0);
    Bg_ClearTilesRange(BG_LAYER_MAIN_3, 0x20, 0, HEAP_ID_FIELD3);
    Bg_FillTilemapRect(fieldSystem->bgConfig, BG_LAYER_MAIN_3, 0x0, 0, 0, 32, 32, TILEMAP_FILL_VAL_INCLUDES_PALETTE);
    Bg_CopyTilemapBufferToVRAM(fieldSystem->bgConfig, 3);
}

void sub_02052FA8(FieldSystem *fieldSystem, ClearGameStruct *clearGameStruct);

BOOL ClearGame_FieldMessageFinishedPrinting(ClearGameStruct *clearGameStruct);

void ClearGame_FreeStringDestroyDialClearWindow(ClearGameStruct *clearGameStruct);

void sub_02053028(FieldSystem *fieldSystem, ClearGameStruct *clearGameStruct, int saveResult);

void ClearGame_FreeStringRemoveWindowFreeTilemapBuffer(FieldSystem *fieldSystem, ClearGameStruct *clearGameStruct);
