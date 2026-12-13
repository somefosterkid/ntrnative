/* LandDataManager_UpdateTrackedTargetValues: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "overlay005/land_data.h"

#include "../notwin/ov05_021EF2AC.h"

s32 ov05_021EEE08(s32, s32, s32);
s32 LandData_CalculateMapMatrixIndexU32(s32, s32, s32);
s8 LandData_GetOppositeQuadrant(u8);

void LandDataManager_UpdateTrackedTargetValues(s32 arg0, s32 arg1, UnkStruct_ov05_021EF2AC *arg2) {
    arg2->unk_A8 = ov05_021EEE08(arg0, arg1, arg2->unk_C8);
    arg2->unk_AD = LandDataManager_CalculateMapQuadrantOfTile(arg2->unk_A8, arg2->unk_C8);
    arg2->unk_AC = LandData_GetOppositeQuadrant(arg2->unk_AD);
    arg2->unk_A4 = LandData_CalculateMapMatrixIndexU32(arg2->unk_A8, arg2->unk_C0, arg2->unk_C8);
}
