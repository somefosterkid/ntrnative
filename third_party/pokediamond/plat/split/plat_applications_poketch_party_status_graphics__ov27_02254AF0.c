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

BOOL PartyStatusGraphics_New(PartyStatusGraphics **dest, const PartyStatus *partyData, BgConfig *bgConfig)
{
    PartyStatusGraphics *graphics = Heap_Alloc(HEAP_ID_POKETCH_APP, sizeof(PartyStatusGraphics));

    if (graphics != NULL) {
        PoketchTask_InitActiveTaskList(graphics->activeTaskIds, PARTY_STATUS_TASK_SLOTS);

        graphics->partyData = partyData;
        graphics->bgConfig = PoketchGraphics_GetBgConfig();
        graphics->animMan = PoketchGraphics_GetAnimationManager();
        graphics->partyCount = 0;
        graphics->bounceTask = NULL;

        for (int i = 0; i < MAX_PARTY_SIZE; i++) {
            Window_Init(&graphics->hpBarWindows[i]);
            graphics->monSprites[i] = NULL;
            graphics->itemSprites[i] = NULL;
        }

        PoketchAnimation_LoadSpriteFromNARC(&graphics->monAnimData, NARC_INDEX_GRAPHIC__POKETCH, poke_icon_cell_NCER_lz, poke_icon_anim_NANR_lz, HEAP_ID_POKETCH_APP);
        PoketchAnimation_LoadSpriteFromNARC(&graphics->itemSpriteData, NARC_INDEX_GRAPHIC__POKETCH, party_status_cell_NCER_lz, party_status_anim_NANR_lz, HEAP_ID_POKETCH_APP);
        *dest = graphics;
        return TRUE;
    }

    return FALSE;
}

void PartyStatusGraphics_Free(PartyStatusGraphics *graphics)
{
    if (graphics != NULL) {
        UnloadSprites(graphics);
        PoketchAnimation_FreeSpriteData(&graphics->monAnimData);
        PoketchAnimation_FreeSpriteData(&graphics->itemSpriteData);

        if (graphics->bounceTask) {
            SysTask_Done(graphics->bounceTask);
        }

        Heap_Free(graphics);
    }
}

extern const PoketchTask sPartyStatusTasks[4];

void PartyStatusGraphics_StartTask(PartyStatusGraphics *appData, enum PartyStatusTask taskID)
{
    PoketchTask_Start(sPartyStatusTasks, taskID, appData, appData->partyData, appData->activeTaskIds, 2, HEAP_ID_POKETCH_APP);
}

BOOL PartyStatusGraphics_TaskIsNotActive(PartyStatusGraphics *appData, enum PartyStatusTask taskID)
{
    return PoketchTask_TaskIsNotActive(appData->activeTaskIds, taskID);
}

BOOL PartyStatusGraphics_NoActiveTasks(PartyStatusGraphics *graphicsData)
{
    return PoketchTask_NoActiveTasks(graphicsData->activeTaskIds);
}

void EndTask(PoketchTaskManager *poketchTaskMan)
{
    PartyStatusGraphics *taskData = PoketchTask_GetTaskData(poketchTaskMan);
    PoketchTask_EndTask(taskData->activeTaskIds, poketchTaskMan);
}

void Task_DrawAppScreen(SysTask *task, void *taskMan);

void DrawHealthbars(PartyStatusGraphics *graphics, const PartyStatus *partyData, u32 offset);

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
