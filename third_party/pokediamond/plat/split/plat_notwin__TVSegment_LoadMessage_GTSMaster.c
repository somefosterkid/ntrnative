/* TVSegment_LoadMessage_GTSMaster: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "overlay006/tv_episode.h"
#include "string_template.h"
#include "struct_defs/tv.h"

void sub_02060DCC(StringTemplate *arg0, int arg1, int arg2);

int TVSegment_LoadMessage_GTSMaster(void *arg0, StringTemplate *arg1, int arg3)
{
    u16 *seg = TVEpisode_GetSegment((TVEpisode *)arg3);
    sub_02060DCC(arg1, 0, arg3);
    StringTemplate_SetNumber(arg1, 1, *seg, 3, 0, 1);
    return 8;
}
