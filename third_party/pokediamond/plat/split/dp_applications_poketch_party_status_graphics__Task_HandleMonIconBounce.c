#include "applications/poketch/party_status/graphics.h"

#include <nitro.h>

#include "constants/graphics.h"
#include "generated/items.h"

#include "applications/poketch/poketch_animation.h"
#include "applications/poketch/poketch_graphics.h"
#include "applications/poketch/poketch_system.h"

/* D/P PoketchSystem_PlayCry takes no form */
void ov20_02252B48(u32 species);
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

void DrawHealthbarBorders(Window *window, PartyStatusGraphics *graphics);

void FillHealthbars(Window *hpBar, u32 hpBarFill);

u32 GetHealthbarFillAmount(u32 currentHp, u32 maxHp);

void SetupItemSprites(PartyStatusGraphics *graphics, const PartyStatus *partyData);

void SetupMonIconSprites(PartyStatusGraphics *graphics, const PartyStatus *partyData);

void StartMonIconBounceTask(PartyStatusGraphics *graphics);

void Task_HandleMonIconBounce(SysTask *task, void *taskData)
{
    MonIconBounceAnim *bounces = taskData;
    const PartyStatus *partyData = bounces->partyData;
    PartyStatusGraphics *graphics = bounces->graphics;

    switch (bounces->taskState) {
    case 0:
        if (partyData->screenTapped) {
            u32 slot = PoketchPartyStatusGraphics_CheckTouchingMon(partyData->touchX, partyData->touchY, partyData->partyCount);

            if (slot < partyData->partyCount) {
                if (partyData->mons[slot].currentHp && (partyData->mons[slot].isEgg == FALSE)) {
                    bounces->timer = 0;
                    bounces->numCompleted = 0;
                    bounces->monSlot = slot;
                    bounces->spriteOffset = 2;

                    if (partyData->mons[slot].hasStatus == FALSE) {
                        bounces->bounceWait = 1;
                        bounces->minBounces = 8;
                    } else {
                        bounces->bounceWait = 2;
                        bounces->minBounces = 4;
                    }

                    bounces->taskState = 1;
                    ov20_02252B48(partyData->mons[slot].species);
                }
            }
        }
        break;
    case 1:
        if (bounces->numCompleted == bounces->minBounces) {
            if (!(partyData->screenTouched && (bounces->monSlot == PoketchPartyStatusGraphics_CheckTouchingMon(partyData->touchX, partyData->touchY, partyData->partyCount)))) {
                PoketchAnimation_SetSpritePosition(graphics->monSprites[bounces->monSlot], sMonPosition[bounces->monSlot].x << FX32_SHIFT, sMonPosition[bounces->monSlot].y << FX32_SHIFT);
                bounces->taskState = 0;
                break;
            }
        }

        if (bounces->timer == 0) {
            fx32 targetX, targetY;

            targetX = sMonPosition[bounces->monSlot].x << FX32_SHIFT;
            targetY = (sMonPosition[bounces->monSlot].y + bounces->spriteOffset) << FX32_SHIFT;

            PoketchAnimation_SetSpritePosition(graphics->monSprites[bounces->monSlot], targetX, targetY);

            if (bounces->numCompleted < bounces->minBounces) {
                bounces->numCompleted++;
            }

            bounces->spriteOffset *= -1;
            bounces->timer = bounces->bounceWait;
        } else {
            bounces->timer--;
        }
        break;
    }
}

u32 PoketchPartyStatusGraphics_CheckTouchingMon(u32 x, u32 y, u32 partyCount);

void UnloadSprites(PartyStatusGraphics *graphics);

void Task_FreeBackground(SysTask *task, void *taskMan);

void Task_RedrawAppScreen(SysTask *task, void *taskMan);
