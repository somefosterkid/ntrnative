#include "applications/pc_hall_of_fame/display.h"

#include <nitro.h>
#include <string.h>

#include "constants/string.h"
#include "generated/genders.h"

#include "struct_defs/pc_hall_of_fame_screen_def.h"

#include "applications/pc_hall_of_fame/manager.h"

#include "bg_window.h"
#include "character_sprite.h"
#include "enums.h"
#include "font.h"
#include "graphics.h"
#include "gx_layers.h"
#include "hall_of_fame_entries.h"
#include "heap.h"
#include "message.h"
#include "pokemon.h"
#include "render_oam.h"
#include "render_window.h"
#include "screen_fade.h"
#include "sound_chatot.h"
#include "sound_playback.h"
#include "sprite.h"
#include "sprite_util.h"
#include "string_gf.h"
#include "string_template.h"
#include "system.h"
#include "text.h"

#include "res/text/bank/pc_hall_of_fame.h"
#include "dpcall/GfGfxLoader_LoadScrnData.h"

typedef struct PCHallOfFameApp {
    PCHallOfFameMan *pcHallOfFameMan;
    const PCHallOfFameScreen *pcHallOfFameScreen;
    int state;
    int transition;
    BgConfig *bgConfig;
    Window windows[2];
    SpriteList *spriteList;
    G2dRenderer g2dRenderer;
    Sprite *sprites[MAX_PARTY_SIZE];
    void *cellBank;
    void *animBank;
    MessageLoader *msgLoaderHallOfFame;
    MessageLoader *msgLoaderSpeciesNames;
    MessageLoader *msgLoaderMoveNames;
    StringTemplate *strTemplate;
    String *unk_1F4;
    String *unk_1F8;
    Pokemon *mon;
    u8 unk_200[3200];
} PCHallOfFameApp;

static void ov87_021D11AC(void *param0);
static BOOL PCHallOfFame_Open(PCHallOfFameApp *pcHallOfFameApp, int *state);
static BOOL PCHallOfFame_Close(PCHallOfFameApp *pcHallOfFameApp, int *state);
static BOOL PCHallOfFame_HighlightCurrentPokemon(PCHallOfFameApp *pcHallOfFameApp, int *state);
static BOOL PCHallOfFame_DrawNewEntry(PCHallOfFameApp *pcHallOfFameApp, int *state);
static BOOL PCHallOfFame_LoadCurrentTextState(PCHallOfFameApp *pcHallOfFameApp, int *state);
void ov87_021D139C(PCHallOfFameApp *pcHallOfFameApp);
static void ov87_021D14B8(PCHallOfFameApp *pcHallOfFameApp);
u32 ov87_021D14D4(PCHallOfFameApp *pcHallOfFameApp, u32 param1);
static void PCHallOfFame_RemoveWindows(PCHallOfFameApp *pcHallOfFameApp);
void PCHallOfFame_PrintAllText(PCHallOfFameApp *pcHallOfFameApp);
static void PCHallOfFame_ClearScreen(PCHallOfFameApp *pcHallOfFameApp);
static void PCHallOfFame_PrintEntryTitleText(PCHallOfFameApp *pcHallOfFameApp);
static void PCHallOfFame_PrintCurrentTextState(PCHallOfFameApp *pcHallOfFameApp);
static void ov87_021D1818(PCHallOfFameApp *pcHallOfFameApp);
static void ov87_021D186C(PCHallOfFameApp *pcHallOfFameApp);
static void ov87_021D18A0(PCHallOfFameApp *pcHallOfFameApp, NNSG2dCellDataBank *cellBank, NNSG2dAnimBankData *animBank);
static void PCHallOfFame_DrawAllPokemon(PCHallOfFameApp *pcHallOfFameApp);
static void PCHallOfFame_SetAllDrawFlagsFalse(PCHallOfFameApp *pcHallOfFameApp);

extern BOOL (*PCHallOfFame_Transitions[5])(PCHallOfFameApp *, int *);

PCHallOfFameApp *PCHallOfFame_InitApp(PCHallOfFameMan *pcHallOfFameMan, const PCHallOfFameScreen *pcHallOfFameScreen);

void PCHallOfFame_FreeApp(PCHallOfFameApp *pcHallOfFameApp);

void ov87_021D11AC(void *param0);

BOOL PCHallOfFame_DoTransition(PCHallOfFameApp *pcHallOfFameApp, int transition);

BOOL PCHallOfFame_IsTransitionDone(PCHallOfFameApp *pcHallOfFameApp);

BOOL PCHallOfFame_Open(PCHallOfFameApp *pcHallOfFameApp, int *state);

BOOL PCHallOfFame_Close(PCHallOfFameApp *pcHallOfFameApp, int *state);

BOOL PCHallOfFame_HighlightCurrentPokemon(PCHallOfFameApp *pcHallOfFameApp, int *state);

BOOL PCHallOfFame_DrawNewEntry(PCHallOfFameApp *pcHallOfFameApp, int *state);

BOOL PCHallOfFame_LoadCurrentTextState(PCHallOfFameApp *pcHallOfFameApp, int *state);

void ov87_021D139C(PCHallOfFameApp *pcHallOfFameApp)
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
        GX_BG0_AS_3D,
    };
    static const BgTemplate v2 = {
        .x = 0,
        .y = 0,
        .bufferSize = 0x800,
        .baseTile = 0,
        .screenSize = BG_SCREEN_SIZE_256x256,
        .colorMode = GX_BG_COLORMODE_16,
        .screenBase = GX_BG_SCRBASE_0xf000,
        .charBase = GX_BG_CHARBASE_0x00000,
        .bgExtPltt = GX_BG_EXTPLTT_01,
        .priority = 0,
        .areaOver = 1,
        .mosaic = FALSE,
    };
    static const BgTemplate v3 = {
        .x = 0,
        .y = 0,
        .bufferSize = 0,
        .baseTile = 0,
        .screenSize = BG_SCREEN_SIZE_256x256,
        .colorMode = GX_BG_COLORMODE_16,
        .screenBase = GX_BG_SCRBASE_0xf800,
        .charBase = GX_BG_CHARBASE_0x04000,
        .bgExtPltt = GX_BG_EXTPLTT_01,
        .priority = 0,
        .areaOver = 2,
        .mosaic = FALSE,
    };
    u32 v4;

    GXLayers_SetBanks(&v0);
    GX_SetDispSelect(GX_DISP_SELECT_MAIN_SUB);

    SetAllGraphicsModes(&v1);
    Bg_InitFromTemplate(pcHallOfFameApp->bgConfig, BG_LAYER_MAIN_1, &v2, 0);
    Bg_InitFromTemplate(pcHallOfFameApp->bgConfig, BG_LAYER_MAIN_2, &v3, 0);
    Graphics_LoadTilesToBgLayer(NARC_INDEX_GRAPHIC__DENDOU_PC, 1, pcHallOfFameApp->bgConfig, BG_LAYER_MAIN_2, 0, 0, 1, HEAP_ID_PC_HALL_OF_FAME);
    GfGfxLoader_LoadScrnData(NARC_INDEX_GRAPHIC__DENDOU_PC, 0, pcHallOfFameApp->bgConfig, BG_LAYER_MAIN_2, 0, 0, 1, HEAP_ID_PC_HALL_OF_FAME);
    Graphics_LoadPalette(NARC_INDEX_GRAPHIC__DENDOU_PC, 2, 0, 0, 0x40, HEAP_ID_PC_HALL_OF_FAME);
    Bg_FillTilesRange(pcHallOfFameApp->bgConfig, 1, 0x0, 1, 0);
    Bg_FillTilemapRect(pcHallOfFameApp->bgConfig, 1, 0x0, 0, 0, 32, 32, 0);

    v4 = ov87_021D14D4(pcHallOfFameApp, 1);

    PCHallOfFame_PrintAllText(pcHallOfFameApp);
    LoadStandardWindowGraphics(pcHallOfFameApp->bgConfig, BG_LAYER_MAIN_1, v4, 2, 0, HEAP_ID_PC_HALL_OF_FAME);
    Window_DrawStandardFrame(&(pcHallOfFameApp->windows[0]), 0, v4, 2);
    Window_DrawStandardFrame(&(pcHallOfFameApp->windows[1]), 0, v4, 2);
    Bg_CopyTilemapBufferToVRAM(pcHallOfFameApp->bgConfig, 1);

    G2_SetBlendAlpha(GX_BLEND_PLANEMASK_NONE, GX_BLEND_PLANEMASK_BG2 | GX_BLEND_PLANEMASK_BG1, 8, 8);
    GXLayers_EngineAToggleLayers(GX_PLANEMASK_OBJ, 1);
}

void ov87_021D14B8(PCHallOfFameApp *pcHallOfFameApp);

u32 ov87_021D14D4(PCHallOfFameApp *pcHallOfFameApp, u32 param1);

void PCHallOfFame_RemoveWindows(PCHallOfFameApp *pcHallOfFameApp);

void PCHallOfFame_PrintAllText(PCHallOfFameApp *pcHallOfFameApp);

void PCHallOfFame_ClearScreen(PCHallOfFameApp *pcHallOfFameApp);

void PCHallOfFame_PrintEntryTitleText(PCHallOfFameApp *pcHallOfFameApp);

void PCHallOfFame_PrintCurrentTextState(PCHallOfFameApp *pcHallOfFameApp);

void ov87_021D1818(PCHallOfFameApp *pcHallOfFameApp);

void ov87_021D186C(PCHallOfFameApp *pcHallOfFameApp);

void ov87_021D18A0(PCHallOfFameApp *pcHallOfFameApp, NNSG2dCellDataBank *cellBank, NNSG2dAnimBankData *animBank);

void PCHallOfFame_DrawAllPokemon(PCHallOfFameApp *pcHallOfFameApp);

void PCHallOfFame_SetAllDrawFlagsFalse(PCHallOfFameApp *pcHallOfFameApp);
