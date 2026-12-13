/* sub_0203598C: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "comm_manager.h"
#include "struct_defs/struct_0205C22C.h"
#include "union_room.h"
#include "unk_02033200.h"
#include "unk_0205C22C.h"

#include "../notwin/sub_020358E4.h"

void sub_0203598C(UnkStruct_sub_0203598C *arg0, UnkStruct_sub_0203598C_1 *arg1) {
    if ((CommServerClient_IsInitialized() != 0) && (arg0->unk_1C4 != 0)) {
        sub_0205C2B0(arg1->unk_7C);
        CommManager_UnionRestartSearch();
        UnionRoom_SetStatus(UR_STATUS_NONE);
    }
}
