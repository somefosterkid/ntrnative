/* sub_02053104: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c+ccfix+permute), matched to the D/P asm by tools/dp/dpmatch.py */
#include "error_handling.h"

#include "../notwin/sub_02053104.h"

extern UnkStruct_sub_02053104 *UNK_021C5ABC;

void sub_02053104(u8 *arg0, s32 arg1, s8 arg2)
{
  u8 *new_var;
  s32 new_var2;
  new_var = arg0;
  new_var2 = UNK_021C5ABC->unk_4D4;
  *((s8 *) (new_var + (0x18 * arg1))) = arg2;
  if (new_var2 != UNK_021C5ABC->unk_4D4)
  {
    ErrorHandling_AssertFail();
  }
}
