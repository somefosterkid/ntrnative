/* ov80_022353B4: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c+prune), matched to the D/P asm by tools/dp/dpmatch.py */
#include "error_handling.h"
#include "math_util.h"
#include "savedata.h"

#include "../notwin/ov80_022353B4.h"

s32 ov80_022353B4(UnkStruct_ov80_022353B4 *arg0)
{
  u16 temp_r5;
  SaveData_SetFullSaveRequired();
  SaveData_SaveStateInit(arg0->unk_00->unk_20, 2);
  arg0->unk_2C = 0x1F;
  temp_r5 = (u16) (((s32) LCRNG_Next()) / 1093);
  if (((u32) temp_r5) >= 0x3CU)
  {
    ErrorHandling_AssertFail();
  }
  arg0->unk_FDC = (s32) (temp_r5 + 2);
  return 3;
}
