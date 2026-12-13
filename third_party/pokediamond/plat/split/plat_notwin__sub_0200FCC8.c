/* sub_0200FCC8: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c+permute), matched to the D/P asm by tools/dp/dpmatch.py */
#include "heap.h"

#include "../notwin/sub_0200FCC8.h"

s32 sub_0200F6E4(s32, s32, s32, s32);
s32 sub_0200FE20(void *, void *, s32, s32, s32, s32);

void sub_0200FCC8(UnkStruct_sub_0200FCC8 *arg0, UnkStruct_sub_0200FCC8_1 *arg1)
{
  s32 temp_r0_2;
  UnkStruct_sub_0200FCC8_2 *temp_r0;
  temp_r0 = (arg0->unk_14 = Heap_Alloc(arg0->unk_20, 0x4CU));
  sub_0200FE20(temp_r0, arg1, arg0->unk_04, arg0->unk_08, arg0->unk_10, arg0->unk_18);
  ;
  if (arg1->unk_20 == 0)
  {
    sub_0200F6E4(arg0->unk_18, 1, temp_r0->unk_30, temp_r0->unk_44);
  }
  else
  {
    sub_0200F6E4(arg0->unk_18, 2, temp_r0->unk_30, temp_r0->unk_44);
  }
  arg0->unk_0C = (s32) (arg0->unk_0C + 1);
}
