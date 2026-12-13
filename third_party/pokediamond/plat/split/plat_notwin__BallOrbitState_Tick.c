/* BallOrbitState_Tick: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "cutscenes/trade_sequence/3d_scene.h"
#include "nitro/fx/fx.h"
#include "nitro/fx/fx_vec.h"
#include "sys_task_manager.h"

#include "../notwin/ov81_0223AE90.h"

extern const fx32 gSineTable[];

void BallOrbitState_Tick(BallOrbitState *boState)
{
    int angleDegrees = (u16)(boState->angle) / (65536 / 360);

    if (angleDegrees >= 360) {
        angleDegrees -= 360;
    }

    boState->angle += boState->angleSpeed;

    if (boState->transitionFrames) {
        boState->orbitRadiusX += boState->orbitRadiusXStep;
        boState->orbitRadiusY += boState->orbitRadiusYStep;
        boState->scale += boState->scaleStep;
        Trade3DModel_SetScale(boState->model, boState->scale);
        boState->transitionFrames--;
    }

    fx32 radiusX = boState->orbitRadiusX;
    boState->orbitOffset.x = FX_MulInline(gSineTable[angleDegrees + 90], radiusX);
    fx32 radiusY = boState->orbitRadiusY;
    boState->orbitOffset.y = FX_MulInline(gSineTable[angleDegrees], radiusY);
    boState->orbitOffset.z = 0;
    boState->rotation.x += 0x300;

    Trade3DModel_SetRotation(boState->model, &(boState->rotation));
    VEC_Add(&boState->orbitOffset, &boState->center, &boState->currentPos);
}
