/* BallBounceState_Start: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "../notwin/ov81_022393A4.h"
#include "cutscenes/trade_sequence/3d_scene.h"
#include "heap.h"
#include "nitro/fx/fx.h"
#include "sys_task.h"
#include "sys_task_manager.h"

#include "../notwin/ov81_02239578.h"

void BallBounceState_Task(SysTask *task, void *param);

void BallBounceState_Start(TradeSendPhase *tsPhase)
{
    BallBounceState *bbState = Heap_Alloc(58, sizeof(BallBounceState));

    if (bbState) {
        bbState->phase = tsPhase;
        bbState->model = tsPhase->model;

        Trade3DModel_GetPosition(bbState->model, &(bbState->position));
        Trade3DModel_GetRotation(bbState->model, &(bbState->rotation));

        bbState->velocityY = 12128;
        bbState->bounceCount = 0;
        bbState->spinSpeed = 0;
        bbState->settled = 0;
        bbState->settleTimer = 0;

        tsPhase->task1 = SysTask_Start(BallBounceState_Task, bbState, 0);
    }
}
