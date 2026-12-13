/* PlayPokemonCry: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c+permute), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/ov65_021D923C.h"

s32 sub_020056AC(s32, u16, s32, s32, s32);

s32 PlayPokemonCry(UnkStruct_PlayPokemonCry *arg0)
{
  int temp_r0;
  s32 *new_var;
  ;
  if (1 == arg0->unk_39)
  {
    sub_020056AC(0xB, arg0->unk_34, 0, 0x7F, arg0->unk_00);
  }
  else
  {
    ;
    new_var = &arg0->unk_00;
    temp_r0 = *new_var;
    sub_020056AC(0, arg0->unk_34, 0, 0x7F, temp_r0);
  }
  return 3;
}
