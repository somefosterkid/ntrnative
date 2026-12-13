/* ov54_021D94D0: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c+prune), matched to the D/P asm by tools/dp/dpmatch.py */
#include "savedata/save_table.h"

#include "../notwin/ov54_021D94D0.h"

s32 ov54_021D93DC(s32, s32, s32, s32);

void ov54_021D94D0(UnkStruct_ov54_021D94D0 *arg0)
{
  ov54_021D93DC(SaveData_GetTVBroadcast(arg0->unk_04), arg0->unk_08, arg0->unk_0C, arg0->unk_10);
}
