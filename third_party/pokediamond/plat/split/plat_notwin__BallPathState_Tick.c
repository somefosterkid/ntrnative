/* BallPathState_Tick: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "cutscenes/trade_sequence/3d_scene.h"
#include "nitro/fx/fx.h"

#include "../notwin/ov81_0223A434.h"

extern const fx32 gSineTable[];

void BallPathState_Tick(BallPathState *bpState)
{
    int angleDegrees;

    if (bpState->rotSpeedTransitionFrames) {
        bpState->rotSpeedTransitionFrames--;

        if (bpState->rotSpeedTransitionFrames) {
            bpState->rotationSpeed += bpState->rotationSpeedStep;
        } else {
            bpState->rotationSpeed = bpState->targetRotationSpeed;
        }
    }

    bpState->angleAccum += bpState->rotationSpeed;
    angleDegrees = (u16)(bpState->angleAccum) / (65536 / 360);

    if (angleDegrees >= 360) {
        angleDegrees -= 360;
    }

    if (bpState->orbitTransitionFrames) {
        bpState->orbitRadiusX += bpState->orbitRadiusXStep;
        bpState->orbitRadiusZ += bpState->orbitRadiusZStep;
        bpState->orbitTransitionFrames--;

        if (bpState->orbitTransitionFrames == 0) {
            bpState->orbitRadiusX = bpState->targetOrbitRadiusX;
            bpState->orbitRadiusZ = bpState->targetOrbitRadiusZ;
        }
    }

    bpState->currentPos.x = bpState->orbitCenter.x + FX_MulInline(gSineTable[angleDegrees + 90], bpState->orbitRadiusX);
    bpState->currentPos.z = bpState->orbitCenter.z + FX_MulInline(gSineTable[angleDegrees], bpState->orbitRadiusZ);
    bpState->rotation.y += bpState->rotationSpeed;

    for (int i = 0; i < 3; i++) {
        if (bpState->axisRotAnimators[i].framesRemaining) {
            bpState->axisRotAnimators[i].framesRemaining--;

            if (bpState->axisRotAnimators[i].framesRemaining == 0) {
                bpState->axisRotAnimators[i].currentValue = bpState->axisRotAnimators[i].targetValue;
            } else {
                bpState->axisRotAnimators[i].currentValue += bpState->axisRotAnimators[i].step;
            }
        }
    }

    bpState->rotation.x += bpState->axisRotAnimators[0].currentValue;
    bpState->rotation.y += bpState->axisRotAnimators[1].currentValue;
    bpState->rotation.z += bpState->axisRotAnimators[2].currentValue;
}
