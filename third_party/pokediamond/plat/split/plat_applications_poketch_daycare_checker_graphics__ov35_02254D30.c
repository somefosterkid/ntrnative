#include "applications/poketch/daycare_checker/graphics.h"

#include <nitro.h>

#include "constants/graphics.h"

#include "applications/poketch/poketch_animation.h"
#include "applications/poketch/poketch_graphics.h"
#include "applications/poketch/poketch_system.h"
#include "applications/poketch/poketch_task.h"

#include "bg_window.h"
#include "graphics.h"
#include "heap.h"
#include "pokemon.h"
#include "pokemon_icon.h"
#include "sys_task.h"
#include "sys_task_manager.h"

#include "res/graphics/poketch/poketch.naix"
#include "res/sound/pl_sound_data.naix"
#include "dpcall/GfGfxLoader_LoadScrnData.h"

void SetupSprites(DaycareCheckerGraphics *graphics, const DaycareStatus *daycareStatus);
void UnloadSprites(DaycareCheckerGraphics *graphics);

void EndTask(PoketchTaskManager *taskMan);
void Task_DrawAppBackground(SysTask *task, void *taskMan);
void Task_FreeBackground(SysTask *task, void *taskMan);
void Task_ReloadDaycareState(SysTask *task, void *taskMan);
void Task_UpdateMosaicSize(SysTask *task, void *taskMan);

void TriggerMosaicUpdate(DaycareCheckerGraphics *graphics);
void LoadDaycareMonIcons(u32 offset, const DaycareStatus *daycareStatus);
void DrawSprites(DaycareCheckerGraphics *graphics, const DaycareStatus *daycareStatus);
void SetLevelSprites(PoketchAnimation_AnimatedSpriteData **digitSprites, u32 level);
void SetGenderSprites(PoketchAnimation_AnimatedSpriteData *genderSymbol, enum Gender gender);

BOOL PoketchDaycareCheckerGraphics_New(DaycareCheckerGraphics **dest, const DaycareStatus *daycareStatus, BgConfig *bgConfig);

void PoketchDaycareCheckerGraphics_Free(DaycareCheckerGraphics *graphics);

void SetupSprites(DaycareCheckerGraphics *graphics, const DaycareStatus *daycareStatus);

void UnloadSprites(DaycareCheckerGraphics *graphics);

extern const PoketchTask daycareTasks[4];

void PoketchDaycareCheckerGraphics_StartTask(DaycareCheckerGraphics *graphics, enum DaycareGraphicsTask taskID);

BOOL PoketchDaycareCheckerGraphics_TaskIsNotActive(DaycareCheckerGraphics *graphics, enum DaycareGraphicsTask taskID);

BOOL PoketchDaycareCheckerGraphics_NoActiveTasks(DaycareCheckerGraphics *graphics);

void EndTask(PoketchTaskManager *taskMan);

void Task_DrawAppBackground(SysTask *task, void *taskMan);

void Task_FreeBackground(SysTask *task, void *taskMan)
{
    DaycareCheckerGraphics *graphics = PoketchTask_GetTaskData(taskMan);

    switch (PoketchTask_GetState(taskMan)) {
    case 0:
        graphics->clearMosaicSize = TRUE;
        PoketchTask_IncrementState(taskMan);
        break;
    case 1:
        if (PoketchDaycareCheckerGraphics_TaskIsNotActive(graphics, DAYCARE_CHECKER_GRAPHICS_RELOAD)) {
            G2S_SetBGMosaicSize(0, 0);
            G2S_SetOBJMosaicSize(0, 0);
            Bg_FreeTilemapBuffer(graphics->bgConfig, BG_LAYER_SUB_2);
            EndTask(taskMan);
        }
        break;
    }
}

void Task_ReloadDaycareState(SysTask *task, void *taskMan)
{
    DaycareCheckerGraphics *graphics = PoketchTask_GetTaskData(taskMan);
    const DaycareStatus *daycareSummary = PoketchTask_GetConstTaskData(taskMan);

    switch (PoketchTask_GetState(taskMan)) {
    case 0:
        graphics->clearMosaicSize = FALSE;
        graphics->mosaicProgress = 0;
        graphics->mosaicSize = 10;
        TriggerMosaicUpdate(graphics);
        PoketchSystem_PlaySoundEffect(SEQ_SE_DP_DENSI12_sseq);
        PoketchTask_IncrementState(taskMan);
        break;
    case 1:
        LoadDaycareMonIcons(graphics->monIconOffset, daycareSummary);
        DrawSprites(graphics, daycareSummary);
        PoketchTask_IncrementState(taskMan);
        break;
    case 2:
        if (graphics->clearMosaicSize) {
            graphics->mosaicSize = 0;
            TriggerMosaicUpdate(graphics);
            PoketchTask_IncrementState(taskMan);
            break;
        }

        if (++graphics->mosaicProgress >= 4) {
            graphics->mosaicProgress = 0;
            graphics->mosaicSize--;

            TriggerMosaicUpdate(graphics);

            if (graphics->mosaicSize == 0) {
                PoketchTask_IncrementState(taskMan);
            }
        }
        break;
    case 3:
        EndTask(taskMan);
        break;
    }
}

void TriggerMosaicUpdate(DaycareCheckerGraphics *graphics)
{
    graphics->updateMosaic = TRUE;
}

void Task_UpdateMosaicSize(SysTask *task, void *taskMan)
{
    DaycareCheckerGraphics *graphics = taskMan;

    if (graphics->updateMosaic) {
        G2S_SetBGMosaicSize(graphics->mosaicSize, graphics->mosaicSize);
        G2S_SetOBJMosaicSize(graphics->mosaicSize, graphics->mosaicSize);
        graphics->updateMosaic = FALSE;
    }
}

void LoadDaycareMonIcons(u32 offset, const DaycareStatus *daycareStatus)
{
    u32 eggIcon;
    u32 iconIdxList[3];

    eggIcon = PokeIconSpriteIndex(1, TRUE, 0);

    iconIdxList[0] = (daycareStatus->numMons > 0) ? daycareStatus->iconSpriteIndices[0] : eggIcon;
    iconIdxList[1] = (daycareStatus->numMons > 1) ? daycareStatus->iconSpriteIndices[1] : eggIcon;
    iconIdxList[2] = eggIcon;

    PoketchTask_LoadPokemonIcons(offset, iconIdxList, NELEMS(iconIdxList), TRUE);
}

void DrawSprites(DaycareCheckerGraphics *graphics, const DaycareStatus *daycareStatus);

void SetLevelSprites(PoketchAnimation_AnimatedSpriteData **digitSprites, u32 level);

void SetGenderSprites(PoketchAnimation_AnimatedSpriteData *genderSymbol, enum Gender gender);
