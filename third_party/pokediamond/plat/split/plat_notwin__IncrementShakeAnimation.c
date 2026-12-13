/* IncrementShakeAnimation: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand (Platinum source)), matched to the D/P asm by tools/dp/dpmatch.py */
#include "cutscenes/egg_hatch/graphics.h"
#include "sprite_system.h"

extern const s16 sXOffsets[][10];
extern const s16 sYOffsets[][10];
extern const f32 sXScales[][10];
extern const f32 sYScales[][10];

BOOL IncrementShakeAnimation(EggHatchCutscene *eggHatch, enum EggHatchShakeAnimID idx)
{
    EggHatchShakeAnimation *anim = &eggHatch->shake;

    switch (anim->isAnimFinished) {
    case FALSE:
        if (anim->shakeProgress >= 10) {
            anim->isAnimFinished++;
            anim->shakeProgress = 0;
        } else {
            int finishedPieces = 0;

            s16 x = sXOffsets[idx][anim->shakeProgress];
            s16 y = sYOffsets[idx][anim->shakeProgress];
            f32 xScale = sXScales[idx][anim->shakeProgress];
            f32 yScale = sYScales[idx][anim->shakeProgress];

            if (x == 0xFF) {
                x = 0;
                finishedPieces++;
            }

            if (y == 0xFF) {
                y = 0;
                finishedPieces++;
            }

            ManagedSprite_OffsetPositionXY(eggHatch->eggSprite, x, y);

            if (xScale != 0.0f) {
                ManagedSprite_SetAffineScale(eggHatch->eggSprite, xScale, yScale);
            } else {
                finishedPieces++;
            }

            if (finishedPieces != 3) {
                anim->shakeProgress++;
                break;
            } else {
                anim->isAnimFinished++;
            }
        }
    default:
        anim->isAnimFinished = FALSE;
        anim->shakeProgress = 0;
        return FALSE;
    }

    return TRUE;
}
