/* SystemVars_SetUndergroundItemsGivenAway: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */

s32 TrySetVarToValue(s32, s32, s32);

void SystemVars_SetUndergroundItemsGivenAway(s32 arg0, s32 arg1) {
    TrySetVarToValue(arg0, 0x4046, arg1);
}
