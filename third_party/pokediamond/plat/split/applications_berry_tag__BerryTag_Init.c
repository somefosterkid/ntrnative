#include "pch/global_pch.h"
#define ApplicationManager_Args OverlayManager_GetField18
#define ApplicationManager_NewData OverlayManager_CreateAndGetData
#define BerryData_Load LoadNutDataSingle
#define BgConfig_New BgConfig_Alloc
#define GXLayers_DisableEngineALayers GfGfx_DisableEngineAPlanes
#define GXLayers_DisableEngineBLayers GfGfx_DisableEngineBPlanes
#define GXLayers_EngineAToggleLayers GfGfx_EngineATogglePlanes
#define SetAutorepeat SetKeyRepeatTimers
#define SetVBlankCallback Main_SetVBlankIntrCB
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
void BerryTag_FreeBgs(BgConfig *bgConfig);
void BerryTag_LoadGraphics(BerryTag *berryTag, NARC *narc);
void BerryTag_SetAlphaBlending(void);
void BerryTag_InitStrings(BerryTag *berryTag);
void BerryTag_Free(BerryTag *berryTag);
void BerryTag_AddWindows(BerryTag *berryTag);
void BerryTag_RemoveWindows(Window *windows);
void BerryTag_LoadBerryGraphics(BerryTag *berryTag);
void ov68_021D77A4(BerryTag *berryTag);
void BerryTag_PrintString(BerryTag *berryTag, u8 line);
void BerryTag_PrintStrings(BerryTag *berryTag);
int BerryTag_WaitLoading(BerryTag *berryTag);
int BerryTag_HandleInput(BerryTag *berryTag);
int BerryTag_WaitFade(BerryTag *berryTag);
u8 BerryTag_IsScreenFadeDone(BerryTag *berryTag);
u32 BerryTag_FindBerry(u32 *entries, u32 berryID, s32 direction);
void BerryTag_ChangeBerry(BerryTag *berryTag);
void BerryTag_InitG3(void);
void BerryTag_Update3DGfx(BerryTag *berryTag);
void BerryTag_DeleteCamera(BerryTag *berryTag);
void BerryTag_SetupCamera(BerryTag *berryTag);
void BerryTag_InitGraph(BerryTag *berryTag);
void BerryTag_InitMaxAndDeltaRects(BerryTag *berryTag);
void BerryTag_UpdateGraph(BerryTag *berryTag);
void BerryTag_DrawGraph(SpiderGraphRectangle *rects);
void BerryTag_UpdateVec(VecFx16 *currVec, VecFx16 *deltaVec);
void BerryTag_SetVecDifference(VecFx16 *startVec, VecFx16 *endVec, VecFx16 *outVec);
void BerryTag_SetVecFromValue(const SpiderGraphVtxBounds *bounds, VecFx16 *outVec, u8 value);
u32 BerryTag_GetTiles(u32 berryID);
u32 BerryTag_GetPalette(u32 berryID);

extern const WindowTemplate sWindowTemplates[MAX_BERRY_TAG_WINDOW];

extern const SpiderGraphVtxBounds sGraphRectBounds[][MAX_SPIDER_GRAPH_RECT_VTX];

BOOL BerryTag_Init(ApplicationManager *appMan, int *state)
{
    SetVBlankCallback(NULL, NULL);
    DisableHBlank();
    GXLayers_DisableEngineALayers();
    GXLayers_DisableEngineBLayers();

    GX_SetVisiblePlane(0);
    GXS_SetVisiblePlane(0);
    G2_BlendNone();
    G2S_BlendNone();

    Heap_Create(HEAP_ID_APPLICATION, HEAP_ID_BERRY_TAG, 0x20000);

    BerryTag *berryTag = ApplicationManager_NewData(appMan, sizeof(BerryTag), HEAP_ID_BERRY_TAG);
    memset(berryTag, 0, sizeof(BerryTag));
    berryTag->outsideData = ApplicationManager_Args(appMan);
    berryTag->bgConfig = BgConfig_New(HEAP_ID_BERRY_TAG);
    berryTag->berryData = BerryData_Load(berryTag->outsideData->currentBerryID, HEAP_ID_BERRY_TAG);

    App_StartScreenFade(FALSE, HEAP_ID_BERRY_TAG);

    BerryTag_SetVRAMBanks();
    BerryTag_InitBgs(berryTag->bgConfig);
    ov68_021D77A4(berryTag);
    BerryTag_SetAlphaBlending();
    BerryTag_InitStrings(berryTag);

    SetAutorepeat(4, 8);
    EnableTouchPad();
    InitializeTouchPad(4);

    BerryTag_LoadBerryGraphics(berryTag);
    BerryTag_AddWindows(berryTag);
    BerryTag_PrintStrings(berryTag);
    BerryTag_SetupCamera(berryTag);
    BerryTag_InitGraph(berryTag);

    SetVBlankCallback(BerryTag_VBlankCallback, berryTag);
    NetworkIcon_InitIfConnected();
    GXLayers_EngineAToggleLayers(GX_PLANEMASK_OBJ, TRUE);

    return TRUE;
}

BOOL BerryTag_Main(ApplicationManager *appMan, int *state);

BOOL BerryTag_Exit(ApplicationManager *appMan, int *state);

void BerryTag_VBlankCallback(void *data);

void BerryTag_SetVRAMBanks(void);

void BerryTag_InitBgs(BgConfig *bgConfig);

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

void BerryTag_LoadBerryGraphicsNarc(BerryTag *berryTag, NARC *narc);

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
