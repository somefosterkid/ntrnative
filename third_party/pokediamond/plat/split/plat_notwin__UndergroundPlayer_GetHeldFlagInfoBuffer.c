/* UndergroundPlayer_GetHeldFlagInfoBuffer: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c+permute), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/sub_0204F90C.h"

extern s32 UNK_021C5A68;

void UndergroundPlayer_GetHeldFlagInfoBuffer(void)
{
  s32 var_r4;
  s32 var_r5;
  UnkStruct_UndergroundPlayer_GetHeldFlagInfoBuffer *temp_r2;
  var_r4 = 0;
  var_r5 = 8 * 0;
  do
  {
    var_r4 += 1;
    temp_r2 = UNK_021C5A68 + var_r5;
    temp_r2->unk_16A = 0xFF;
    var_r5 += 0x22;
  }
  while (var_r4 < 8);
}
