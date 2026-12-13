/* ov80_02234668: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c+permute), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/ov80_022345D0.h"

extern UnkStruct_ov80_02234668 ov80_02237494[];

s32 ov80_02234668(s32 arg0, s32 arg1)
{
  s32 var_r5;
  UnkStruct_ov80_02234668 *var_r6;
  var_r6 = ov80_02237494;
  var_r5 = 0;
  loop_1:
  if ((arg0 == var_r6->unk_04) && (arg1 == var_r6->unk_06))
  {
    return var_r5;
  }

  var_r5 += 1;
  var_r6 += 1;
  if (var_r5 >= 0xD)
  {
    return 0;
  }
  goto loop_1;
}
