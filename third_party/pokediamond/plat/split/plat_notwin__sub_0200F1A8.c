/* sub_0200F1A8: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c+hand), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/sub_0200F1A8.h"

s32 sub_0200F164(s32, s32, s32);

void sub_0200F1A8(UnkStruct_sub_0200F1A8 *arg0, UnkStruct_sub_0200F1A8 *arg1, UnkStruct_sub_0200F1A8 *arg2, UnkStruct_sub_0200F1A8 *arg3, UnkStruct_sub_0200F1A8 *arg4, s32 arg5)
{
  arg0->unk_00 = arg3->unk_00 * 128;
  arg0->unk_04 = arg3->unk_04 * 128;
  arg0->unk_08 = arg3->unk_08 * 128;
  arg0->unk_0C = arg3->unk_0C * 128;
  *arg1 = *arg4;
  arg2->unk_00 = sub_0200F164(arg3->unk_00, arg4->unk_00, arg5);
  arg2->unk_04 = sub_0200F164(arg3->unk_04, arg4->unk_04, arg5);
  arg2->unk_08 = sub_0200F164(arg3->unk_08, arg4->unk_08, arg5);
  arg2->unk_0C = sub_0200F164(arg3->unk_0C, arg4->unk_0C, arg5);
}
