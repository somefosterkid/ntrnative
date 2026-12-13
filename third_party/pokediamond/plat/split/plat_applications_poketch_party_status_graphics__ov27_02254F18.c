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
void SetupItemSprites(PartyStatusGraphics *graphics, const PartyStatus *partyData);
void SetupMonIconSprites(PartyStatusGraphics *graphics, const PartyStatus *partyData);
static void StartMonIconBounceTask(PartyStatusGraphics *graphics);

static void EndTask(PoketchTaskManager *taskMan);
static void Task_DrawAppScreen(SysTask *task, void *taskMan);
static void Task_HandleMonIconBounce(SysTask *task, void *bounceAnimData);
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

void SetupItemSprites(PartyStatusGraphics *graphics, const PartyStatus *partyData)
{
    PoketchAnimation_AnimationData animData;

    Graphics_LoadObjectTiles(NARC_INDEX_GRAPHIC__POKETCH, party_status_NCGR_lz, DS_SCREEN_SUB, 0, 0, TRUE, HEAP_ID_POKETCH_APP);

    animData.flip = NNS_G2D_RENDERERFLIP_NONE;
    animData.oamPriority = 2;
    animData.priority = 0;
    animData.hasAffineTransform = FALSE;

    for (int i = 0; i < partyData->partyCount; i++) {
        if (partyData->mons[i].heldItem != ITEM_NONE) {
            animData.animIdx = Item_IsMail(partyData->mons[i].heldItem) ? 1 : 0;
            animData.translation.x = (sMonPosition[i].x + 28) << FX32_SHIFT;
            animData.translation.y = (sMonPosition[i].y + 21) << FX32_SHIFT;

            graphics->itemSprites[i] = PoketchAnimation_SetupNewAnimatedSprite(graphics->animMan, &animData, &graphics->itemSpriteData);
        }
    }
}

void SetupMonIconSprites(PartyStatusGraphics *graphics, const PartyStatus *partyData)
{
    NARC *narc = NARC_ctor(NARC_INDEX_POKETOOL__ICONGRA__PL_POKE_ICON, HEAP_ID_POKETCH_APP);

    if (narc) {
        PoketchAnimation_AnimationData animData;
        NNSG2dCharacterData *charData;

        animData.animIdx = 0;
        animData.flip = NNS_G2D_RENDERERFLIP_NONE;
        animData.oamPriority = 2;
        animData.priority = 1;
        animData.hasAffineTransform = TRUE;

        for (int slot = 0; slot < partyData->partyCount; slot++) {
            NARC_ReadFromMember(narc, partyData->mons[slot].iconSpriteIndex, 0, 640, graphics->iconSpriteBuffer);

            NNS_G2dGetUnpackedCharacterData(graphics->iconSpriteBuffer, &charData);
            DC_FlushRange(charData->pRawData, POKE_ICON_TILE_COUNT * TILE_SIZE_4BPP);
            GXS_LoadOBJ(charData->pRawData, 8 * TILE_SIZE_4BPP + (POKE_ICON_TILE_COUNT * TILE_SIZE_4BPP) * slot, POKE_ICON_TILE_COUNT * TILE_SIZE_4BPP);

            animData.translation.x = sMonPosition[slot].x << FX32_SHIFT;
            animData.translation.y = sMonPosition[slot].y << FX32_SHIFT;

            graphics->monSprites[slot] = PoketchAnimation_SetupNewAnimatedSprite(graphics->animMan, &animData, &graphics->monAnimData);

            PoketchAnimation_SetSpriteCharNo(graphics->monSprites[slot], 8 + POKE_ICON_TILE_COUNT * slot);
            PoketchAnimation_UpdateAnimationIdx(graphics->monSprites[slot], 4);

            if ((partyData->mons[slot].currentHp == 0) || partyData->mons[slot].hasStatus) { // darken sprite if mon is incapacitated
                PoketchAnimation_SetCParam(graphics->monSprites[slot], 1);
            } else {
                u16 plttIdx = PokeIconPaletteIndex(partyData->mons[slot].species, partyData->mons[slot].form, partyData->mons[slot].isEgg);
                PoketchAnimation_SetCParam(graphics->monSprites[slot], 2 + plttIdx);
            }
        }

        NARC_dtor(narc);
    }
}

void StartMonIconBounceTask(PartyStatusGraphics *graphics);

void Task_HandleMonIconBounce(SysTask *task, void *taskData);

u32 PoketchPartyStatusGraphics_CheckTouchingMon(u32 x, u32 y, u32 partyCount);

void UnloadSprites(PartyStatusGraphics *graphics);

void Task_FreeBackground(SysTask *task, void *taskMan);

void Task_RedrawAppScreen(SysTask *task, void *taskMan);
