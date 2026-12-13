/* BallArrivalPathState_Tick: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "cutscenes/trade_sequence/3d_scene.h"
#include "nitro/fx/fx.h"
#include "nitro/fx/fx_vec.h"
#include "sys_task_manager.h"

#include "../notwin/ov81_0223BAD0.h"

extern const fx32 gSineTable[];
extern int ov81_0223D3A0;

void BallArrivalPathState_Tick(BallArrivalPathState *bapState)
{
    if (ov81_0223D3A0) {
        int angleDegrees;

        angleDegrees = (u16)(bapState->rotationAngle) / (65536 / 360);

        if (angleDegrees >= 360) {
            angleDegrees -= 360;
        }

        bapState->rotationAngle -= bapState->rotationSpeed;

        if (bapState->transitionFrames) {
            bapState->transitionFrames--;

            if (bapState->transitionFrames) {
                bapState->orbitRadiusX += bapState->orbitRadiusXStep;
                bapState->orbitRadiusY += bapState->orbitRadiusYStep;
                bapState->scale += bapState->scaleStep;
            } else {
                bapState->orbitRadiusX = bapState->targetOrbitRadiusX;
                bapState->orbitRadiusY = bapState->targetOrbitRadiusY;
                bapState->scale = bapState->targetScale;
            }

            Trade3DModel_SetScale(bapState->model, bapState->scale);
        }

        fx32 radiusX = bapState->orbitRadiusX;
    bapState->orbitOffset.x = FX_MulInline(gSineTable[angleDegrees + 90], radiusX);
        fx32 radiusY = bapState->orbitRadiusY;
    bapState->orbitOffset.y = FX_MulInline(gSineTable[angleDegrees], radiusY);
        bapState->orbitOffset.z = 0;
        bapState->rotation.x -= 0x300;

        Trade3DModel_SetRotation(bapState->model, &(bapState->rotation));
        VEC_Add(&bapState->orbitOffset, &bapState->orbitCenter, &bapState->modelPos);
    } else {
        bapState->modelPos = bapState->orbitCenter;
    }
}
