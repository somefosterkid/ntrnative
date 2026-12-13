#include "applications/berry_tag.h"

#include <nitro.h>
#include <string.h>

#include "constants/items.h"

#include "berry_data.h"
#include "berry_tag_data.h"
#include "bg_window.h"
#include "camera.h"
#include "font.h"
#include "font_special_chars.h"
#include "graphics.h"
#include "gx_layers.h"
#include "heap.h"
#include "message.h"
#include "narc.h"
#include "network_icon.h"
#include "overlay_manager.h"
#include "screen_fade.h"
#include "spider_graph.h"
#include "string_gf.h"
#include "string_template.h"
#include "system.h"
#include "text.h"
#include "touch_pad.h"
#include "unk_0202419C.h"
#include "unk_0208C098.h"

#include "res/graphics/berry_tag/berry_tag.naix"
#include "res/text/bank/berry_tags.h"

enum {
    BERRY_TAG_STATE_WAIT_LOADING = 0,
    BERRY_TAG_STATE_HANDLE_INPUT,
    BERRY_TAG_STATE_WAIT_FADE,
    BERRY_TAG_STATE_EXIT,
};

enum {
    BERRY_TAG_FADE_STATE_FADING_OUT = 0,
    BERRY_TAG_FADE_STATE_FADED_OUT,
    BERRY_TAG_FADE_STATE_FADING_IN,
};

enum BerryTagWindow {
    BERRY_TAG_WINDOW_LABEL_BERRY_TAG = 0,
    BERRY_TAG_WINDOW_NAME,
    BERRY_TAG_WINDOW_LABEL_SPICY,
    BERRY_TAG_WINDOW_LABEL_DRY,
    BERRY_TAG_WINDOW_LABEL_SWEET,
    BERRY_TAG_WINDOW_LABEL_BITTER,
    BERRY_TAG_WINDOW_LABEL_SOUR,
    BERRY_TAG_WINDOW_LABEL_SIZE,
    BERRY_TAG_WINDOW_SIZE,
    BERRY_TAG_WINDOW_LABEL_FIRM,
    BERRY_TAG_WINDOW_FIRMNESS,
    BERRY_TAG_WINDOW_DESCRIPTION,
    MAX_BERRY_TAG_WINDOW,
};

typedef struct BerryTag {
    BgConfig *bgConfig;
    Window windows[MAX_BERRY_TAG_WINDOW];
    MessageLoader *messageLoader;
    StringTemplate *stringTemplate;
    FontSpecialCharsContext *specialChars;
    Camera *camera;
    SpiderGraph graph;
    BerryTagData *outsideData;
    BerryData *berryData;
    u8 fadeState;
    u8 alpha;
} BerryTag;

void BerryTag_VBlankCallback(void *data);
void BerryTag_SetVRAMBanks(void);
void BerryTag_InitBgs(BgConfig *bgConfig);
static void BerryTag_FreeBgs(BgConfig *bgConfig);
static void BerryTag_LoadGraphics(BerryTag *berryTag, NARC *narc);
static void BerryTag_SetAlphaBlending(void);
static void BerryTag_InitStrings(BerryTag *berryTag);
static void BerryTag_Free(BerryTag *berryTag);
static void BerryTag_AddWindows(BerryTag *berryTag);
static void BerryTag_RemoveWindows(Window *windows);
static void BerryTag_LoadBerryGraphics(BerryTag *berryTag, NARC *narc);
static void BerryTag_PrintString(BerryTag *berryTag, u8 line);
static void BerryTag_PrintStrings(BerryTag *berryTag);
static int BerryTag_WaitLoading(BerryTag *berryTag);
static int BerryTag_HandleInput(BerryTag *berryTag);
static int BerryTag_WaitFade(BerryTag *berryTag);
static u8 BerryTag_IsScreenFadeDone(BerryTag *berryTag);
static u32 BerryTag_FindBerry(u32 *entries, u32 berryID, s32 direction);
static void BerryTag_ChangeBerry(BerryTag *berryTag);
void BerryTag_InitG3(void);
static void BerryTag_Update3DGfx(BerryTag *berryTag);
static void BerryTag_DeleteCamera(BerryTag *berryTag);
static void BerryTag_SetupCamera(BerryTag *berryTag);
static void BerryTag_InitGraph(BerryTag *berryTag);
static void BerryTag_InitMaxAndDeltaRects(BerryTag *berryTag);
static void BerryTag_UpdateGraph(BerryTag *berryTag);
static void BerryTag_DrawGraph(SpiderGraphRectangle *rects);
static void BerryTag_UpdateVec(VecFx16 *currVec, VecFx16 *deltaVec);
static void BerryTag_SetVecDifference(VecFx16 *startVec, VecFx16 *endVec, VecFx16 *outVec);
static void BerryTag_SetVecFromValue(const SpiderGraphVtxBounds *bounds, VecFx16 *outVec, u8 value);
static u32 BerryTag_GetTiles(u32 berryID);
static u32 BerryTag_GetPalette(u32 berryID);

extern const WindowTemplate sWindowTemplates[MAX_BERRY_TAG_WINDOW];

extern const SpiderGraphVtxBounds sGraphRectBounds[][MAX_SPIDER_GRAPH_RECT_VTX];

BOOL BerryTag_Init(ApplicationManager *appMan, int *state);

BOOL BerryTag_Main(ApplicationManager *appMan, int *state);

BOOL BerryTag_Exit(ApplicationManager *appMan, int *state);

void BerryTag_VBlankCallback(void *data);

void BerryTag_SetVRAMBanks(void)
{
    GXBanks banks = {
        GX_VRAM_BG_128_A,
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

    GXLayers_SetBanks(&banks);
}

void BerryTag_InitBgs(BgConfig *bgConfig)
{
    GraphicsModes graphicsModes = {
        .displayMode = GX_DISPMODE_GRAPHICS,
        .mainBgMode = GX_BGMODE_0,
        .subBgMode = GX_BGMODE_0,
        .bg0As2DOr3D = GX_BG0_AS_3D,
    };

    SetAllGraphicsModes(&graphicsModes);

    BerryTag_InitG3();

    BgTemplate template1 = {
        .x = 0,
        .y = 0,
        .bufferSize = 0x800,
        .baseTile = 0,
        .screenSize = BG_SCREEN_SIZE_256x256,
        .colorMode = GX_BG_COLORMODE_16,
        .screenBase = GX_BG_SCRBASE_0xf800,
        .charBase = GX_BG_CHARBASE_0x10000,
        .bgExtPltt = GX_BG_EXTPLTT_01,
        .priority = 2,
        .areaOver = 0,
        .mosaic = FALSE,
    };

    Bg_InitFromTemplate(bgConfig, BG_LAYER_MAIN_1, &template1, BG_TYPE_STATIC);
    Bg_ClearTilemap(bgConfig, BG_LAYER_MAIN_1);

    BgTemplate template2 = {
        .x = 0,
        .y = 0,
        .bufferSize = 0x800,
        .baseTile = 0,
        .screenSize = BG_SCREEN_SIZE_256x256,
        .colorMode = GX_BG_COLORMODE_16,
        .screenBase = GX_BG_SCRBASE_0xf000,
        .charBase = GX_BG_CHARBASE_0x00000,
        .bgExtPltt = GX_BG_EXTPLTT_01,
        .priority = 3,
        .areaOver = 0,
        .mosaic = FALSE,
    };

    Bg_InitFromTemplate(bgConfig, BG_LAYER_MAIN_2, &template2, BG_TYPE_STATIC);
    Bg_ScheduleScroll(bgConfig, BG_LAYER_MAIN_2, BG_OFFSET_UPDATE_SET_Y, 8);

    BgTemplate template3 = {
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

    Bg_InitFromTemplate(bgConfig, BG_LAYER_MAIN_3, &template3, BG_TYPE_STATIC);

    Bg_ClearTilesRange(BG_LAYER_MAIN_1, 32, 0, HEAP_ID_BERRY_TAG);
}

void BerryTag_FreeBgs(BgConfig *bgConfig);

void BerryTag_LoadGraphics(BerryTag *berryTag, NARC *narc);

void BerryTag_SetAlphaBlending(void);

void BerryTag_InitStrings(BerryTag *berryTag);

void BerryTag_Free(BerryTag *berryTag);

void BerryTag_AddWindows(BerryTag *berryTag);

void BerryTag_RemoveWindows(Window *windows);

void BerryTag_PrintLabel(BerryTag *berryTag, enum BerryTagWindow windowID, u32 entryID, u32 color);

void BerryTag_PrintLabelBerryTag(BerryTag *berryTag);

void BerryTag_PrintLabelSpicy(BerryTag *berryTag);

void BerryTag_PrintLabelDry(BerryTag *berryTag);

void BerryTag_PrintLabelSweet(BerryTag *berryTag);

void BerryTag_PrintLabelBitter(BerryTag *berryTag);

void BerryTag_PrintLabelSour(BerryTag *berryTag);

void BerryTag_PrintName(BerryTag *berryTag);

void BerryTag_PrintDescription(BerryTag *berryTag);

void BerryTag_PrintLabelFirm(BerryTag *berryTag);

void BerryTag_PrintFirmness(BerryTag *berryTag);

void BerryTag_PrintLabelSize(BerryTag *berryTag);

void BerryTag_PrintSize(BerryTag *berryTag);

void BerryTag_PrintString(BerryTag *berryTag, u8 line);

void BerryTag_PrintStrings(BerryTag *berryTag);

int BerryTag_WaitLoading(BerryTag *berryTag);

int BerryTag_HandleInput(BerryTag *berryTag);

u8 BerryTag_IsScreenFadeDone(BerryTag *berryTag);

int BerryTag_WaitFade(BerryTag *berryTag);

void BerryTag_LoadBerryGraphics(BerryTag *berryTag, NARC *narc);

u32 BerryTag_GetTiles(u32 berryID);

u32 BerryTag_GetPalette(u32 berryID);

// this assumes that direction is only ever -1 or 1
u32 BerryTag_FindBerry(u32 *entries, u32 berryID, s32 direction);

void BerryTag_ChangeBerry(BerryTag *berryTag);

void BerryTag_InitG3(void);

void BerryTag_Update3DGfx(BerryTag *berryTag);

void BerryTag_DeleteCamera(BerryTag *berryTag);

void BerryTag_SetupCamera(BerryTag *berryTag);

void BerryTag_DrawGraph(SpiderGraphRectangle *rects);

void BerryTag_UpdateVec(VecFx16 *currVec, VecFx16 *deltaVec);

void BerryTag_UpdateGraph(BerryTag *berryTag);

void BerryTag_InitGraph(BerryTag *berryTag);

void BerryTag_SetVecFromValue(const SpiderGraphVtxBounds *bounds, VecFx16 *outVec, u8 value);

void BerryTag_SetVecDifference(VecFx16 *startVec, VecFx16 *endVec, VecFx16 *outVec);

void BerryTag_InitMaxAndDeltaRects(BerryTag *berryTag);
