#include "applications/journal_display/journal_controller.h"

#include <nitro.h>
#include <string.h>

#include "constants/heap.h"
#include "generated/genders.h"

#include "applications/journal_display/journal_printer.h"

#include "bg_window.h"
#include "font.h"
#include "graphics.h"
#include "gx_layers.h"
#include "heap.h"
#include "journal.h"
#include "message.h"
#include "narc.h"
#include "network_icon.h"
#include "overlay_manager.h"
#include "save_player.h"
#include "savedata.h"
#include "screen_fade.h"
#include "sound.h"
#include "sound_playback.h"
#include "string_gf.h"
#include "string_template.h"
#include "system.h"
#include "trainer_info.h"
#include "unk_0208C098.h"

void JournalController_MainCallback(void *data);
void JournalController_SetVRAMBanks(void);
void JournalController_SetupBgs(BgConfig *bgConfig);
static void JournalController_TeardownBgs(BgConfig *bgConfig);
static void JournalController_LoadGraphics(JournalManager *journalManager);
static void JournalController_InitStringUtil(JournalManager *journalManager);
static void JournalController_FreeStringUtil(JournalManager *journalManager);
static int JournalController_IsOpeningTransitionDone(JournalManager *journalManager);
static int JournalController_HandleInput(JournalManager *journalManager);
static int JournalController_TurnPageLeft(JournalManager *journalManager);
static int JournalController_TurnPageRight(JournalManager *journalManager);
static int JournalController_IsClosingTransitionDone(JournalManager *journalManager);
static u8 JournalController_NewDirectionPageExists(JournalManager *journalManager, s8 pageChance);
static void ov81_021D1360(JournalManager *journalManager);
static void JournalController_LoadNewPagePalette(JournalManager *journalManager, u8 bgLayer, u8 palette);
static void ov81_021D1434(JournalManager *journalManager);
static u8 ov81_021D14E0(JournalManager *journalManager);
static u8 ov81_021D156C(JournalManager *journalManager);

extern const u8 Unk_ov81_021D33E8[9][32];

int JournalController_Init(ApplicationManager *appMan, int *state);

int JournalController_Main(ApplicationManager *appMan, int *state);

int JournalController_Exit(ApplicationManager *appMan, int *state);

void JournalController_MainCallback(void *data);

void JournalController_SetVRAMBanks(void)
{
    GXBanks v0 = {
        GX_VRAM_BG_256_AB,
        GX_VRAM_BGEXTPLTT_NONE,
        GX_VRAM_SUB_BG_128_C,
        GX_VRAM_SUB_BGEXTPLTT_NONE,
        GX_VRAM_OBJ_64_E,
        GX_VRAM_OBJEXTPLTT_NONE,
        GX_VRAM_SUB_OBJ_16_I,
        GX_VRAM_SUB_OBJEXTPLTT_NONE,
        GX_VRAM_TEX_NONE,
        GX_VRAM_TEXPLTT_NONE
    };

    GXLayers_SetBanks(&v0);
}

void JournalController_SetupBgs(BgConfig *bgConfig)
{
    GraphicsModes graphicsModes = {
        GX_DISPMODE_GRAPHICS,
        GX_BGMODE_0,
        GX_BGMODE_0,
        GX_BG0_AS_2D,
    };

    SetAllGraphicsModes(&graphicsModes);

    BgTemplate bgTemplate1 = {
        .x = 0,
        .y = 0,
        .bufferSize = 0x800,
        .baseTile = 0,
        .screenSize = BG_SCREEN_SIZE_256x256,
        .colorMode = GX_BG_COLORMODE_16,
        .screenBase = GX_BG_SCRBASE_0xf800,
        .charBase = GX_BG_CHARBASE_0x10000,
        .bgExtPltt = GX_BG_EXTPLTT_01,
        .priority = 0,
        .areaOver = 0,
        .mosaic = FALSE,
    };

    Bg_InitFromTemplate(bgConfig, BG_LAYER_MAIN_0, &bgTemplate1, BG_TYPE_STATIC);
    Bg_ClearTilemap(bgConfig, BG_LAYER_MAIN_0);

    BgTemplate bgTemplate2 = {
        .x = 0,
        .y = 0,
        .bufferSize = 0x800,
        .baseTile = 0,
        .screenSize = BG_SCREEN_SIZE_256x256,
        .colorMode = GX_BG_COLORMODE_16,
        .screenBase = GX_BG_SCRBASE_0xf000,
        .charBase = GX_BG_CHARBASE_0x20000,
        .bgExtPltt = GX_BG_EXTPLTT_01,
        .priority = 2,
        .areaOver = 0,
        .mosaic = FALSE,
    };

    Bg_InitFromTemplate(bgConfig, BG_LAYER_MAIN_1, &bgTemplate2, BG_TYPE_STATIC);
    Bg_ClearTilemap(bgConfig, BG_LAYER_MAIN_1);

    BgTemplate bgTemplate3 = {
        .x = 0,
        .y = 0,
        .bufferSize = 0x800,
        .baseTile = 0,
        .screenSize = BG_SCREEN_SIZE_256x256,
        .colorMode = GX_BG_COLORMODE_16,
        .screenBase = GX_BG_SCRBASE_0xe800,
        .charBase = GX_BG_CHARBASE_0x00000,
        .bgExtPltt = GX_BG_EXTPLTT_01,
        .priority = 1,
        .areaOver = 0,
        .mosaic = FALSE,
    };

    Bg_InitFromTemplate(bgConfig, BG_LAYER_MAIN_2, &bgTemplate3, BG_TYPE_STATIC);

    BgTemplate bgTemplate4 = {
        .x = 0,
        .y = 0,
        .bufferSize = 0x800,
        .baseTile = 0,
        .screenSize = BG_SCREEN_SIZE_256x256,
        .colorMode = GX_BG_COLORMODE_16,
        .screenBase = GX_BG_SCRBASE_0xe000,
        .charBase = GX_BG_CHARBASE_0x00000,
        .bgExtPltt = GX_BG_EXTPLTT_01,
        .priority = 3,
        .areaOver = 0,
        .mosaic = FALSE,
    };

    Bg_InitFromTemplate(bgConfig, BG_LAYER_MAIN_3, &bgTemplate4, BG_TYPE_STATIC);

    Bg_ClearTilesRange(BG_LAYER_MAIN_0, 32, 0, HEAP_ID_JOURNAL);
    Bg_ClearTilesRange(BG_LAYER_MAIN_1, 32, 0, HEAP_ID_JOURNAL);
}

void JournalController_TeardownBgs(BgConfig *bgConfig);

void JournalController_LoadGraphics(JournalManager *journalManager);

void JournalController_InitStringUtil(JournalManager *journalManager);

void JournalController_FreeStringUtil(JournalManager *journalManager);

int JournalController_IsOpeningTransitionDone(JournalManager *journalManager);

int JournalController_HandleInput(JournalManager *journalManager);

int JournalController_TurnPageLeft(JournalManager *journalManager);

int JournalController_TurnPageRight(JournalManager *journalManager);

int JournalController_IsClosingTransitionDone(JournalManager *journalManager);

void ov81_021D1360(JournalManager *journalManager);

u8 JournalController_PageExists(JournalManager *journalManager, u8 page);

u8 JournalController_NewDirectionPageExists(JournalManager *journalManager, s8 pageChange);

void JournalController_LoadNewPagePalette(JournalManager *journalManager, u8 bgLayer, u8 palette);

void ov81_021D1434(JournalManager *journalManager);

void ov81_021D1450(JournalManager *journalManager, u16 *tilemapBufferSrc, u16 bgLayer, u16 param3);

u8 ov81_021D14E0(JournalManager *journalManager);

u8 ov81_021D156C(JournalManager *journalManager);
