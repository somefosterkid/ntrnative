/* WifiBattleTower_State_InitSave: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "savedata.h"

#include "../notwin/ov82_0222F0C8.h"

s32 WifiBattleTower_State_InitSave(UnkStruct_ov82_0222F1D8 *arg0) {
    SaveData_SaveStateInit(arg0->unk_00->unk_0C, 2);
    arg0->unk_1C = 0x26;
    return 3;
}
