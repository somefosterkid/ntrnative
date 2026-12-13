/* TrainerCase_HandleBadgeCaseButtonAnimation: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/trainer_case/defs.h"

extern const u8 *ov57_021D973C[];
BOOL TrainerCase_AnimateBadgeCaseButton(TrainerCaseApp *trainerCaseApp, const u8 *buttonAnimData);

void TrainerCase_HandleBadgeCaseButtonAnimation(TrainerCaseApp *trainerCaseApp)
{
    if (trainerCaseApp->badgeCaseButtonState == 1) {
        if (TrainerCase_AnimateBadgeCaseButton(trainerCaseApp, ov57_021D973C[4])) {
            trainerCaseApp->badgeCaseButtonState = 0;
        }
    } else if (trainerCaseApp->badgeCaseButtonState == 2) {
        if (TrainerCase_AnimateBadgeCaseButton(trainerCaseApp, ov57_021D973C[5])) {
            trainerCaseApp->badgeCaseButtonState = 0;
        }
    }
}
