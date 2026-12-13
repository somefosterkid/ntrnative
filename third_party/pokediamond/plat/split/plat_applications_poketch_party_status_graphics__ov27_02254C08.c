#include "applications/poketch/party_status/graphics.h"

#include <nitro.h>

#include "constants/graphics.h"
#include "generated/items.h"

#include "applications/poketch/poketch_animation.h"
#include "applications/poketch/poketch_graphics.h"
#include "applications/poketch/poketch_system.h"
#include "applications/poketch/poketch_task.h"

#include "graphics.h"
#include "heap.h"
#include "item.h"
#include "narc.h"
#include "pokemon_icon.h"
#include "sys_task.h"
#include "sys_task_manager.h"

#include "res/graphics/poketch/poketch.naix"
#include "res/sound/pl_sound_data.naix"

#define POKE_ICON_TILE_COUNT 16
#define POKE_ICON_SIZE_BYTES (POKE_ICON_TILE_COUNT * TILE_SIZE_4BPP)

#define HEALTHBAR_WIDTH_TILES 8
#define HEALTHBAR_SEGMENTS    ((HEALTHBAR_WIDTH_TILES * TILE_WIDTH_PIXELS) / 2)

void DrawHealthbars(PartyStatusGraphics *graphics, const PartyStatus *partyData, u32 offset);
void DrawHealthbarBorders(Window *window, PartyStatusGraphics *graphics);
void FillHealthbars(Window *hpBar, u32 hpBarFill);
u32 GetHealthbarFillAmount(u32 currentHp, u32 maxHp);
static void UnloadSprites(PartyStatusGraphics *graphics);
void SetupItemSprites(PartyStatusGraphics *graphics, const PartyStatus *partyData);
void SetupMonIconSprites(PartyStatusGraphics *graphics, const PartyStatus *partyData);
void StartMonIconBounceTask(PartyStatusGraphics *graphics);

void EndTask(PoketchTaskManager *taskMan);
void Task_DrawAppScreen(SysTask *task, void *taskMan);
static void Task_HandleMonIconBounce(SysTask *task, void *bounceAnimData);
static void Task_RedrawAppScreen(SysTask *task, void *taskMan);
static void Task_FreeBackground(SysTask *task, void *taskMan);

static const struct {
    u16 x;
    u16 y;
} sMonPosition[] = {
    { 64, 36 },
    { 160, 36 },
    { 64, 84 },
    { 160, 84 },
    { 64, 132 },
    { 160, 132 }
};

BOOL PartyStatusGraphics_New(PartyStatusGraphics **dest, const PartyStatus *partyData, BgConfig *bgConfig);

void PartyStatusGraphics_Free(PartyStatusGraphics *graphics);

extern const PoketchTask sPartyStatusTasks[4];

void PartyStatusGraphics_StartTask(PartyStatusGraphics *appData, enum PartyStatusTask taskID);

BOOL PartyStatusGraphics_TaskIsNotActive(PartyStatusGraphics *appData, enum PartyStatusTask taskID);

BOOL PartyStatusGraphics_NoActiveTasks(PartyStatusGraphics *graphicsData);

void EndTask(PoketchTaskManager *poketchTaskMan);

void Task_DrawAppScreen(SysTask *task, void *taskMan)
{
    static const BgTemplate bgTemplate = {
        .x = 0,
        .y = 0,
        .bufferSize = 0x800,
        .baseTile = 0,
        .screenSize = BG_SCREEN_SIZE_256x256,
        .colorMode = GX_BG_COLORMODE_16,
        .screenBase = GX_BG_SCRBASE_0x7000,
        .charBase = GX_BG_CHARBASE_0x00000,
        .bgExtPltt = GX_BG_EXTPLTT_01,
        .priority = 2,
        .areaOver = 0,
        .mosaic = FALSE,
    };
    GXSDispCnt dispCnt;
    PartyStatusGraphics *graphics;
    u32 bgTileCount;

    graphics = PoketchTask_GetTaskData(taskMan);
    Bg_InitFromTemplate(graphics->bgConfig, BG_LAYER_SUB_2, &bgTemplate, BG_TYPE_STATIC);

    bgTileCount = Graphics_LoadTilesToBgLayer(NARC_INDEX_GRAPHIC__POKETCH, party_status_bg_tiles_NCGR_lz, graphics->bgConfig, BG_LAYER_SUB_2, 0, 0, TRUE, HEAP_ID_POKETCH_APP);
    bgTileCount /= TILE_SIZE_4BPP;

    Bg_FillTilemapRect(graphics->bgConfig, BG_LAYER_SUB_2, 5, 0, 0, POKETCH_WIDTH_TILES, POKETCH_HEIGHT_TILES, 0);
    PoketchGraphics_LoadActivePalette(0, 0);

    graphics->hpBarBaseTile = bgTileCount;
    DrawHealthbars(graphics, graphics->partyData, bgTileCount);
    Bg_CopyTilemapBufferToVRAM(graphics->bgConfig, BG_LAYER_SUB_2);

    PoketchTask_FillPaletteFromActivePaletteSlot(15, 1);
    PoketchTask_LoadPokemonIconLuminancePalette(2);
    SetupItemSprites(graphics, graphics->partyData);
    SetupMonIconSprites(graphics, graphics->partyData);
    StartMonIconBounceTask(graphics);

    dispCnt = GXS_GetDispCnt();
    GXS_SetVisiblePlane(dispCnt.visiblePlane | GX_PLANEMASK_BG2 | GX_PLANEMASK_OBJ);
    EndTask(taskMan);
}

void DrawHealthbars(PartyStatusGraphics *graphics, const PartyStatus *partyData, u32 offset)
{
    static const struct {
        u16 x;
        u16 y;
    } hpBarCorners[] = {
        { 4, 8 },
        { 16, 8 },
        { 4, 14 },
        { 16, 14 },
        { 4, 20 },
        { 16, 20 }
    };

    for (int slot = 0; slot < partyData->partyCount; slot++) {
        Window_Init(&graphics->hpBarWindows[slot]);
        Window_Add(graphics->bgConfig, &graphics->hpBarWindows[slot], BG_LAYER_SUB_2, hpBarCorners[slot].x, hpBarCorners[slot].y, HEALTHBAR_WIDTH_TILES, 1, 0, offset + slot * HEALTHBAR_WIDTH_TILES);
        Window_PutToTilemap(&graphics->hpBarWindows[slot]);

        DrawHealthbarBorders(&graphics->hpBarWindows[slot], graphics);
        FillHealthbars(&graphics->hpBarWindows[slot], GetHealthbarFillAmount(partyData->mons[slot].currentHp, partyData->mons[slot].maxHp));
    }

    graphics->partyCount = partyData->partyCount;
}

void DrawHealthbarBorders(Window *window, PartyStatusGraphics *graphics);

void FillHealthbars(Window *hpBar, u32 hpBarFill);

u32 GetHealthbarFillAmount(u32 currentHp, u32 maxHp);

void SetupItemSprites(PartyStatusGraphics *graphics, const PartyStatus *partyData);

void SetupMonIconSprites(PartyStatusGraphics *graphics, const PartyStatus *partyData);

void StartMonIconBounceTask(PartyStatusGraphics *graphics);

void Task_HandleMonIconBounce(SysTask *task, void *taskData);

u32 PoketchPartyStatusGraphics_CheckTouchingMon(u32 x, u32 y, u32 partyCount);

void UnloadSprites(PartyStatusGraphics *graphics);

void Task_FreeBackground(SysTask *task, void *taskMan);

void Task_RedrawAppScreen(SysTask *task, void *taskMan);
