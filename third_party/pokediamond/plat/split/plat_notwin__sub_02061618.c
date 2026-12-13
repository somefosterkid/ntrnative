/* sub_02061618: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "struct_defs/tv.h"
#include "unk_0202E2CC.h"

#include "../notwin/sub_02061618.h"

void TVSegment_CopyPokemonValues(void *arg0, u16 *arg1, u8 *arg2, u8 *arg3, u16 *arg4);

void sub_02061618(TVBroadcast *broadcast, void *arg1, u16 arg2)
{
    UnkStack_sub_02061618 sp;
    TVSegment_CopyPokemonValues(arg1, &sp.unk_00, &sp.unk_02, &sp.unk_03, &sp.unk_04);
    sp.unk_06 = arg2;
    TVBroadcast_SaveSegmentData(broadcast, 2, 17, (u8 *)&sp);
}
