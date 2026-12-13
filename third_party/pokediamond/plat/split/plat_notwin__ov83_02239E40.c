/* ov83_02239E40: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c+permute), matched to the D/P asm by tools/dp/dpmatch.py */
#include "network_icon.h"

#include "../notwin/ov83_02239E40.h"

s32 ov04_021DDC1C(void);
extern UnkStruct_ov83_02239E40_1 ov83_0223CADC;

s32 ov83_02239E40(UnkStruct_ov83_02239E40 *arg0)
{
  int new_var;
  s32 temp_r0;
  int new_var2;
  temp_r0 = arg0->unk_2618;
  new_var2 = 6;
  new_var = temp_r0 == 5;
  if (new_var || (temp_r0 == new_var2))
  {
    ov04_021DDC1C();
    ov83_0223CADC.unk_0C = 1;
  }
  else
  {
    ov83_0223CADC.unk_0C = 1;
  }
  NetworkIcon_Destroy();
  arg0->unk_260C = 0;
  return 0x100F;
}
