/* TVBroadcast_LoadProgramSegmentIDsFromNarc: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/narc.h"
#include "narc.h"

void TVBroadcast_LoadProgramSegmentIDsFromNarc(s32 arg0, void *arg1) {
    NARC_ReadFromMemberByIndexPair(arg1, NARC_INDEX_ARC__TV, 1, ((arg0 - 1) * 9) + 1, 8);
}
