/* ov11_022314B0: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c+permute), matched to the D/P asm by tools/dp/dpmatch.py */
#include "error_handling.h"

#include "../notwin/ov11_022314B0.h"

void ov11_022314B0(UnkStruct_ov11_022314B0 *arg0, u32 arg1)
{
  int new_var;
  if (arg1 >= 0xFU)
  {
    ErrorHandling_AssertFail();
  }
  arg0->unk_23FB = (u8) (((u8) (arg1 << (new_var = 5))) | (arg0->unk_23FB & (~0xE0)));
}
