/* ov06_0223A328: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c+permute), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/ov06_0223A328.h"

s32 ov06_0223A328(UnkStruct_ov06_0223A328 *arg0, s32 arg1)
{
  s32 var_r1;
  int new_var2;
  s32 var_r4;
  s32 temp_r3;
  unsigned int new_var;
  var_r1 = arg1;
  temp_r3 = arg0->unk_0C;
  if (var_r1 >= arg0->unk_0C)
  {
    var_r1 = temp_r3;
    var_r4 = 1;
  }
  else
  {
    var_r4 = 0;
  }
  new_var2 = ((s32) (arg0->unk_08 * var_r1)) / temp_r3;
  new_var = arg0->unk_04;
  arg0->unk_00 = (s32) (new_var2 + new_var);
  return var_r4;
}
