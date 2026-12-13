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

static void DrawHealthbars(PartyStatusGraphics *graphics, const PartyStatus *partyData, u32 offset);
static void DrawHealthbarBorders(Window *window, PartyStatusGraphics *graphics);
static void FillHealthbars(Window *hpBar, u32 hpBarFill);
static u32 GetHealthbarFillAmount(u32 currentHp, u32 maxHp);
static void UnloadSprites(PartyStatusGraphics *graphics);
static void SetupItemSprites(PartyStatusGraphics *graphics, const PartyStatus *partyData);
static void SetupMonIconSprites(PartyStatusGraphics *graphics, const PartyStatus *partyData);
static void StartMonIconBounceTask(PartyStatusGraphics *graphics);

static void EndTask(PoketchTaskManager *taskMan);
static void Task_DrawAppScreen(SysTask *task, void *taskMan);
void Task_HandleMonIconBounce(SysTask *task, void *bounceAnimData);
static void Task_RedrawAppScreen(SysTask *task, void *taskMan);
static void Task_FreeBackground(SysTask *task, void *taskMan);

extern const struct {
    u16 x;
    u16 y;
} sMonPosition[6];

BOOL PartyStatusGraphics_New(PartyStatusGraphics **dest, const PartyStatus *partyData, BgConfig *bgConfig);

void PartyStatusGraphics_Free(PartyStatusGraphics *graphics);

extern const PoketchTask sPartyStatusTasks[4];

void PartyStatusGraphics_StartTask(PartyStatusGraphics *appData, enum PartyStatusTask taskID);

BOOL PartyStatusGraphics_TaskIsNotActive(PartyStatusGraphics *appData, enum PartyStatusTask taskID);

BOOL PartyStatusGraphics_NoActiveTasks(PartyStatusGraphics *graphicsData);

void EndTask(PoketchTaskManager *poketchTaskMan);

void Task_DrawAppScreen(SysTask *task, void *taskMan);

void DrawHealthbars(PartyStatusGraphics *graphics, const PartyStatus *partyData, u32 offset);

void DrawHealthbarBorders(Window *window, PartyStatusGraphics *graphics);

void FillHealthbars(Window *hpBar, u32 hpBarFill);

u32 GetHealthbarFillAmount(u32 currentHp, u32 maxHp);

void SetupItemSprites(PartyStatusGraphics *graphics, const PartyStatus *partyData);

void SetupMonIconSprites(PartyStatusGraphics *graphics, const PartyStatus *partyData);

void StartMonIconBounceTask(PartyStatusGraphics *graphics);

void Task_HandleMonIconBounce(SysTask *task, void *taskData);

u32 PoketchPartyStatusGraphics_CheckTouchingMon(u32 x, u32 y, u32 partyCount)
{
    u32 top, bottom, left, right;

    for (u32 slot = 0; slot < partyCount; slot++) {
        top = 8 + sMonPosition[slot].y - 16;
        bottom = 8 + sMonPosition[slot].y + 16;
        left = sMonPosition[slot].x - 16;
        right = sMonPosition[slot].x + 16;

        if (x - left < right - left & y - top < bottom - top) {
            return slot;
        }
    }

    return partyCount;
}

void UnloadSprites(PartyStatusGraphics *graphics);

void Task_FreeBackground(SysTask *task, void *taskMan);

void Task_RedrawAppScreen(SysTask *task, void *taskMan);
