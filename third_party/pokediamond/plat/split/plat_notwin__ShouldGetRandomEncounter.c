/* ShouldGetRandomEncounter: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "field/field_system.h"

BOOL GracePeriodStepsUsed(FieldSystem *fieldSystem, u32 param1);
BOOL CheckEncounterRateSuccess(FieldSystem *fieldSystem, u32 encounterRate);
BOOL sub_02054798(u8 tileBehavior);
u32 LCRandom(void);
BOOL sub_0204B33C(FieldSystem *fieldSystem);
u32 SpecialDates_ModifyEncounterRate(u8 rate, BOOL penalty);

BOOL ShouldGetRandomEncounter(FieldSystem *fieldSystem, const u32 encounterRate, const u8 tileBehavior)
{
    u16 rand;
    u8 flatEncounterRate;

    if (!GracePeriodStepsUsed(fieldSystem, encounterRate << 8)) {
        fieldSystem->unk74++;
        rand = (s32)LCRandom() / 656;

        if (rand >= 100) {
            GF_AssertFail();
        }

        if (rand >= 5) {
            return FALSE;
        }
    }

    flatEncounterRate = 40;

    if (sub_02054798(tileBehavior)) {
        flatEncounterRate += 30;
    } else if (PlayerAvatar_GetState(fieldSystem->playerAvatar) == 1) {
        flatEncounterRate += 30;
    }

    flatEncounterRate = SpecialDates_ModifyEncounterRate(flatEncounterRate, sub_0204B33C(fieldSystem));

    if (flatEncounterRate > 100) {
        flatEncounterRate = 100;
    }

    rand = (s32)LCRandom() / 656;

    if (rand >= 100) {
        GF_AssertFail();
    }

    return rand < flatEncounterRate && CheckEncounterRateSuccess(fieldSystem, encounterRate);
}
