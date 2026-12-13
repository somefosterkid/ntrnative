/* BattleTower_GetPartySizeForChallengeMode: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */

s32 BattleTower_GetPartySizeForChallengeMode(u32 arg0) {
    switch (arg0) {
    case 0:
    case 4:
    case 5:
        return 3;
    case 1:
        return 4;
    case 2:
    case 3:
        return 2;
    default:
        return 0;
    }
}
