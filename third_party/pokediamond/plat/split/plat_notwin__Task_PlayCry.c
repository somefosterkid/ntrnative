/* Task_PlayCry: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/poketch/poketch_animation.h"
#include "applications/poketch/poketch_task.h"
#include "applications/poketch/trainer_counter/graphics.h"
#include "generated/species.h"
#include "nitro/fx/fx.h"
#include "nitro/fx/fx_const.h"
#include "nitro_wl/ARM7/WlParam.h"
#include "sys_task_manager.h"

void EndTask(PoketchTaskManager *taskMan);
void ov20_02252B48(enum Species species);
extern const s32 gSineTable[];

void Task_PlayCry(SysTask *task, void *taskMan)
{
    TrainerCounterGraphics *graphics = PoketchTask_GetTaskData(taskMan);
    const TrainerCounterData *chainData = PoketchTask_GetConstTaskData(taskMan);
    int cryState = PoketchTask_GetState(taskMan);

    switch (cryState) {
    case 0:
        graphics->cryingIcon = graphics->sprites[1 + chainData->pressedIcon];
        PoketchAnimation_GetSpritePosition(graphics->cryingIcon, &graphics->cryingIconX, &graphics->cryingIconY);

        ov20_02252B48(chainData->bestChainSpecies[chainData->pressedIcon]);
        PoketchAnimation_UpdateAnimationIdx(graphics->cryingIcon, 6);
        PoketchTask_IncrementState(taskMan);
        cryState++;
    default: {
        int jumpProgress;
        fx32 offset;

        jumpProgress = (((FX32_CONST(180) / 16) * cryState) + FX32_HALF) >> FX32_SHIFT;
        offset = gSineTable[jumpProgress] * 24;
        PoketchAnimation_SetSpritePosition(graphics->cryingIcon, graphics->cryingIconX, graphics->cryingIconY - offset);
    }
        PoketchTask_IncrementState(taskMan);
        break;
    case 16:
        PoketchAnimation_SetSpritePosition(graphics->cryingIcon, graphics->cryingIconX, graphics->cryingIconY);
        PoketchAnimation_UpdateAnimationIdx(graphics->cryingIcon, 4);
        EndTask(taskMan);
        break;
    }
}
