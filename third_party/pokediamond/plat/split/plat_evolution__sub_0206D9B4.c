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

static void SysTask_Evolution(SysTask *task, void *data);
BOOL Evolution_IsDone(EvolutionData *evolutionData);
void Evolution_Free(EvolutionData *evolutionData);
void Evolution_Main(EvolutionData *evolutionData);
void Evolution_ProcessEvolutionEffects(EvolutionData *evolutionData);
void Evolution_InitGraphics(EvolutionData *evolutionData, BgConfig *bgConfig);
static void Evolution_FreeBgs(BgConfig *bgConfig);
static void Evolution_CreateSprites(EvolutionData *evolutionData);
void Evolution_VBlankCallback(void *data);
static u8 Evolution_PrintString(EvolutionData *evolutionData, int entryID);
static BOOL Evolution_TextPrinterCallback(TextPrinterTemplate *template, u16 param1);
static void Evolution_NewSummaryScreenApplicationManager(EvolutionData *evolutionData);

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

void Evolution_InitGraphics(EvolutionData *evolutionData, BgConfig *bgConfig)
{
    GXLayers_DisableEngineALayers();

    GXBanks banks = {
        GX_VRAM_BG_128_C,
        GX_VRAM_BGEXTPLTT_NONE,
        GX_VRAM_SUB_BG_32_H,
        GX_VRAM_SUB_BGEXTPLTT_NONE,
        GX_VRAM_OBJ_64_E,
        GX_VRAM_OBJEXTPLTT_NONE,
        GX_VRAM_SUB_OBJ_16_I,
        GX_VRAM_SUB_OBJEXTPLTT_NONE,
        GX_VRAM_TEX_01_AB,
        GX_VRAM_TEXPLTT_01_FG
    };

    GXLayers_SetBanks(&banks);

    MI_CpuClear32((void *)HW_BG_VRAM, HW_BG_VRAM_SIZE);
    MI_CpuClear32((void *)HW_DB_BG_VRAM, HW_DB_BG_VRAM_SIZE);
    MI_CpuClear32((void *)HW_OBJ_VRAM, HW_OBJ_VRAM_SIZE);
    MI_CpuClear32((void *)HW_DB_OBJ_VRAM, HW_DB_OBJ_VRAM_SIZE);

    GraphicsModes graphicsModes = {
        GX_DISPMODE_GRAPHICS,
        GX_BGMODE_0,
        GX_BGMODE_0,
        GX_BG0_AS_3D
    };

    SetAllGraphicsModes(&graphicsModes);

    BgTemplate bgTemplates[] = {
        {
            .x = 0,
            .y = 0,
            .bufferSize = 0x800,
            .baseTile = 0,
            .screenSize = BG_SCREEN_SIZE_256x256,
            .colorMode = GX_BG_COLORMODE_16,
            .screenBase = GX_BG_SCRBASE_0x0000,
            .charBase = GX_BG_CHARBASE_0x04000,
            .bgExtPltt = GX_BG_EXTPLTT_01,
            .priority = 0,
            .areaOver = 0,
            .mosaic = FALSE,
        },
        {
            .x = 0,
            .y = 0,
            .bufferSize = 0x2000,
            .baseTile = 0,
            .screenSize = BG_SCREEN_SIZE_512x512,
            .colorMode = GX_BG_COLORMODE_16,
            .screenBase = GX_BG_SCRBASE_0x1000,
            .charBase = GX_BG_CHARBASE_0x0c000,
            .bgExtPltt = GX_BG_EXTPLTT_01,
            .priority = 1,
            .areaOver = 0,
            .mosaic = FALSE,
        },
        {
            .x = 0,
            .y = 0,
            .bufferSize = 0x1000,
            .baseTile = 0,
            .screenSize = BG_SCREEN_SIZE_512x256,
            .colorMode = GX_BG_COLORMODE_16,
            .screenBase = GX_BG_SCRBASE_0x3000,
            .charBase = GX_BG_CHARBASE_0x10000,
            .bgExtPltt = GX_BG_EXTPLTT_01,
            .priority = 3,
            .areaOver = 0,
            .mosaic = FALSE,
        },
    };

    Bg_InitFromTemplate(bgConfig, BG_LAYER_MAIN_1, &bgTemplates[0], BG_TYPE_STATIC);
    Bg_ClearTilemap(bgConfig, BG_LAYER_MAIN_1);
    Bg_InitFromTemplate(bgConfig, BG_LAYER_MAIN_2, &bgTemplates[1], BG_TYPE_STATIC);
    Bg_ClearTilemap(bgConfig, BG_LAYER_MAIN_2);
    Bg_InitFromTemplate(bgConfig, BG_LAYER_MAIN_3, &bgTemplates[2], BG_TYPE_STATIC);
    Bg_ClearTilemap(bgConfig, BG_LAYER_MAIN_3);

    G2_SetBG0Priority(1);
    GXLayers_EngineAToggleLayers(GX_PLANEMASK_BG0, 1);

    BgTemplate bgTemplate[] = {
        {
            .x = 0,
            .y = 0,
            .bufferSize = 0x800,
            .baseTile = 0,
            .screenSize = BG_SCREEN_SIZE_256x256,
            .colorMode = GX_BG_COLORMODE_16,
            .screenBase = GX_BG_SCRBASE_0x6800,
            .charBase = GX_BG_CHARBASE_0x00000,
            .bgExtPltt = GX_BG_EXTPLTT_01,
            .priority = 0,
            .areaOver = 0,
            .mosaic = FALSE,
        },
    };

    Bg_InitFromTemplate(bgConfig, BG_LAYER_SUB_0, &bgTemplate[0], BG_TYPE_STATIC);
    Bg_ClearTilemap(bgConfig, BG_LAYER_SUB_0);

    int frame = Options_Frame(evolutionData->options);

    ReplaceTransparentTiles(bgConfig, BG_LAYER_MAIN_1, 1, 10, frame, evolutionData->heapID);
    Graphics_LoadTilesToBgLayer(NARC_INDEX_DEMO__EGG__DATA__EGG_DATA, sinnoh_document_NCGR, bgConfig, BG_LAYER_MAIN_3, 0, 0, TRUE, evolutionData->heapID);
    GfGfxLoader_LoadScrnData(NARC_INDEX_DEMO__EGG__DATA__EGG_DATA, national_dex_document_NCGR, bgConfig, BG_LAYER_MAIN_3, 0, 0, TRUE, evolutionData->heapID);
    PaletteData_LoadBufferFromFileStart(evolutionData->paletteData, NARC_INDEX_DEMO__EGG__DATA__EGG_DATA, sinnoh_document_NSCR, evolutionData->heapID, PLTTBUF_MAIN_BG, PALETTE_SIZE_BYTES * 2, PLTT_DEST(0));
    PaletteData_LoadBufferFromFileStart(evolutionData->paletteData, NARC_INDEX_GRAPHIC__PL_WINFRAME, GetMessageBoxPaletteNARCMember(frame), evolutionData->heapID, PLTTBUF_MAIN_BG, PALETTE_SIZE_BYTES, PLTT_DEST(10));
    PaletteData_LoadBufferFromFileStart(evolutionData->paletteData, NARC_INDEX_GRAPHIC__PL_FONT, national_dex_blank_NCLR, evolutionData->heapID, PLTTBUF_MAIN_BG, PALETTE_SIZE_BYTES, PLTT_DEST(11));
    LoadStandardWindowTiles(evolutionData->bgConfig, BG_LAYER_MAIN_2, 1, 0, evolutionData->heapID);
    PaletteData_LoadBufferFromFileStart(evolutionData->paletteData, NARC_INDEX_GRAPHIC__PL_WINFRAME, GetStandardWindowPaletteNARCMember(), evolutionData->heapID, PLTTBUF_MAIN_BG, PALETTE_SIZE_BYTES, PLTT_DEST(8));

    Graphics_LoadTilesToBgLayer(NARC_INDEX_GRAPHIC__POKETCH, sinnoh_blank_NSCR, bgConfig, BG_LAYER_SUB_0, 0, 0, TRUE, evolutionData->heapID);
    GfGfxLoader_LoadScrnData(NARC_INDEX_GRAPHIC__POKETCH, national_dex_blank_NSCR, bgConfig, BG_LAYER_SUB_0, 0, 0, TRUE, evolutionData->heapID);
    PaletteData_LoadBufferFromFileStart(evolutionData->paletteData, NARC_INDEX_GRAPHIC__POKETCH, 12, evolutionData->heapID, PLTTBUF_SUB_BG, PALETTE_SIZE_BYTES, PLTT_DEST(0));

    GX_SetVisibleWnd(GX_WNDMASK_W0);
    GXS_SetVisibleWnd(GX_WNDMASK_NONE);
    G2_SetWnd0InsidePlane(GX_WND_PLANEMASK_BG0 | GX_WND_PLANEMASK_BG1 | GX_WND_PLANEMASK_BG2 | GX_WND_PLANEMASK_BG3 | GX_WND_PLANEMASK_OBJ, NULL);
    G2_SetWndOutsidePlane(GX_WND_PLANEMASK_BG1 | GX_WND_PLANEMASK_OBJ, NULL);

    evolutionData->windowLeft = 0;
    evolutionData->windowTop = 0;
    evolutionData->windowRight = HW_LCD_WIDTH - 1;
    evolutionData->windowBottom = 160;

    GXLayers_TurnBothDispOn();
    GXLayers_EngineAToggleLayers(GX_PLANEMASK_OBJ, 1);
    SetVBlankCallback(Evolution_VBlankCallback, evolutionData);
}

void Evolution_FreeBgs(BgConfig *bgConfig);

void Evolution_CreateSprites(EvolutionData *evolutionData);

void Evolution_VBlankCallback(void *data);

u8 Evolution_PrintString(EvolutionData *evolutionData, int entryID);

BOOL Evolution_TextPrinterCallback(TextPrinterTemplate *template, u16 param1);

void Evolution_NewSummaryScreenApplicationManager(EvolutionData *evolutionData);
