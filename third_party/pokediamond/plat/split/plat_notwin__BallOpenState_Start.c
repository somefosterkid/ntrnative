/* BallOpenState_Start: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand (Platinum trade_sequence + D/P asm)), matched to the D/P asm by tools/dp/dpmatch.py */
#include "cutscenes/trade_sequence/3d_scene.h"
#include "heap.h"
#include "nitro/fx/fx.h"
#include "spl_resource.h"
#include "sys_task.h"
#include "sys_task_manager.h"

#include "../notwin/ov81_0223CD64.h"

#include "../notwin/ov81_0223C854.h"
void BallOpenState_Task(SysTask *task, void *param);

void BallOpenState_Start(TradeReceivePhase *trPhase, SysTask **task)
{
    BallOpenState *boState = Heap_Alloc(58, sizeof(BallOpenState));

    if (boState) {
        boState->subState = 0;
        boState->taskHandle = task;
        boState->scene = trPhase->scene;
        boState->model = trPhase->model;
        boState->phase = trPhase;
        boState->currentAlpha = 0;
        boState->alphaStep = (31 << 12) / 20;
        boState->alphaFrames = 20;
        boState->rotationSpeed = 4096;
        boState->rotationTransitionFrames = 0;

        Trade3DModel_SetAlpha(boState->model, 0);
        Trade3DModel_SetEnabled(boState->model, 1);
        Trade3DModel_GetPosition(boState->model, &(boState->position));
        Trade3DModel_GetRotation(boState->model, &(boState->rotation));

        *task = SysTask_Start(BallOpenState_Task, boState, 0);

        if (*task == NULL) {
            Heap_Free(boState);
        }
    } else {
        *task = NULL;
    }
}
