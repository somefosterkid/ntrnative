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
void UnloadSprites(PartyStatusGraphics *graphics);
void SetupItemSprites(PartyStatusGraphics *graphics, const PartyStatus *partyData);
void SetupMonIconSprites(PartyStatusGraphics *graphics, const PartyStatus *partyData);
void StartMonIconBounceTask(PartyStatusGraphics *graphics);

void EndTask(PoketchTaskManager *taskMan);
void Task_DrawAppScreen(SysTask *task, void *taskMan);
void Task_HandleMonIconBounce(SysTask *task, void *bounceAnimData);
void Task_RedrawAppScreen(SysTask *task, void *taskMan);
void Task_FreeBackground(SysTask *task, void *taskMan);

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

void Task_DrawAppScreen(SysTask *task, void *taskMan);

void DrawHealthbars(PartyStatusGraphics *graphics, const PartyStatus *partyData, u32 offset);

void DrawHealthbarBorders(Window *window, PartyStatusGraphics *graphics)
{
    Bg_FillTilemapRect(graphics->bgConfig, BG_LAYER_SUB_2, 1, window->tilemapLeft - 1, window->tilemapTop - 1, 1, 1, 0);
    Bg_FillTilemapRect(graphics->bgConfig, BG_LAYER_SUB_2, 2, window->tilemapLeft, window->tilemapTop - 1, window->width, 1, 0);
    Bg_FillTilemapRect(graphics->bgConfig, BG_LAYER_SUB_2, BG_TILE_FLIP_H | 1, window->tilemapLeft + window->width, window->tilemapTop - 1, 1, 1, 0);

    Bg_FillTilemapRect(graphics->bgConfig, BG_LAYER_SUB_2, 6, window->tilemapLeft - 1, window->tilemapTop, 1, window->height, 0);
    Bg_FillTilemapRect(graphics->bgConfig, BG_LAYER_SUB_2, BG_TILE_FLIP_H | 6, window->tilemapLeft + window->width, window->tilemapTop, 1, window->height, 0);

    Bg_FillTilemapRect(graphics->bgConfig, BG_LAYER_SUB_2, BG_TILE_FLIP_V | 1, window->tilemapLeft - 1, window->tilemapTop + window->height, 1, 1, 0);
    Bg_FillTilemapRect(graphics->bgConfig, BG_LAYER_SUB_2, BG_TILE_FLIP_V | 2, window->tilemapLeft, window->tilemapTop + window->height, window->width, 1, 0);
    Bg_FillTilemapRect(graphics->bgConfig, BG_LAYER_SUB_2, BG_TILE_FLIP_V | BG_TILE_FLIP_H | 1, window->tilemapLeft + window->width, window->tilemapTop + window->height, 1, 1, 0);
}

void FillHealthbars(Window *hpBar, u32 hpBarFill)
{
    Window_FillRectWithColor(hpBar, 4, 0, 0, HEALTHBAR_WIDTH_TILES * TILE_WIDTH_PIXELS, TILE_HEIGHT_PIXELS);

    if (hpBarFill) {
        Window_FillRectWithColor(hpBar, 15, 0, 0, hpBarFill, TILE_HEIGHT_PIXELS);
    }

    Window_LoadTiles(hpBar);
}

u32 GetHealthbarFillAmount(u32 currentHp, u32 maxHp)
{
    u32 width;

    if (currentHp == 0) {
        return 0;
    }

    if (currentHp == maxHp) {
        return HEALTHBAR_WIDTH_TILES * TILE_WIDTH_PIXELS;
    }

    width = (((currentHp << FX32_SHIFT) / maxHp) * HEALTHBAR_SEGMENTS) >> FX32_SHIFT;

    if (width == 0) { // if HP isn't 0, add a pixel to the bar even if calculated width is 0
        width = 1;
    } else if (width == HEALTHBAR_SEGMENTS) { // if HP isn't full, remove a pixel from the bar even if calculated with is max
        width = HEALTHBAR_SEGMENTS - 1;
    }

    return width * 2;
}

void SetupItemSprites(PartyStatusGraphics *graphics, const PartyStatus *partyData);

void SetupMonIconSprites(PartyStatusGraphics *graphics, const PartyStatus *partyData);

void StartMonIconBounceTask(PartyStatusGraphics *graphics);

void Task_HandleMonIconBounce(SysTask *task, void *taskData);

u32 PoketchPartyStatusGraphics_CheckTouchingMon(u32 x, u32 y, u32 partyCount);

void UnloadSprites(PartyStatusGraphics *graphics);

void Task_FreeBackground(SysTask *task, void *taskMan);

void Task_RedrawAppScreen(SysTask *task, void *taskMan);
