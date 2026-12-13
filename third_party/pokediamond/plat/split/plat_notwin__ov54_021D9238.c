/* ov54_021D9238: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c+permute), matched to the D/P asm by tools/dp/dpmatch.py */
#include "error_handling.h"
#include "heap.h"
#include "overlay059/ov59_021D2B44.h"
#include "savedata/save_table.h"

s32 ov54_021D91C4(SaveData *, void *, void *, s32);

void *ov54_021D9238(SaveData *arg0, u32 arg1, u32 arg2)
{
  void *new_var;
  u8 *temp_r6;
  void *temp_r7;
  new_var = Heap_AllocAtEnd(arg1, arg2);
  temp_r7 = new_var;
  temp_r6 = (u8 *)SaveData_GetTVBroadcast(arg0);
  if ((arg2 != ov59_021D2B44(arg0)) != 0)
  {
    ErrorHandling_AssertFail();
  }
  ov54_021D91C4(arg0, temp_r7, temp_r6 + 0x18C, 4);
  return temp_r7;
}
