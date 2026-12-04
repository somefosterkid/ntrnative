#include "global.h"

#include "friend_group.h"
#include "math_util.h"
#include "pm_string.h"
#include "record_mixed_rng.h"

extern SAV_FRIEND_GRP *_021D2AF0;


void Save_FriendGroup_Init(void *ptr) {
    SAV_FRIEND_GRP *savFriendGrp = ptr;
    s32 iVar1;
    RecordMixedRNG *pFVar2;

    MIi_CpuClearFast(0, savFriendGrp, sizeof(SAV_FRIEND_GRP));
    iVar1 = 0;
    pFVar2 = savFriendGrp->groups;
    do {
        pFVar2->groupName[0] = 0xffff;
        pFVar2->playerName[0] = 0xffff;
        iVar1 = iVar1 + 1;
        pFVar2 = pFVar2 + 1;
    } while (iVar1 < RECORD_MIXED_RNG_MAX);
    _021D2AF0 = savFriendGrp;
    return;
}

void sub_0202C78C(SAV_FRIEND_GRP *savFriendGrp, u32 stepCount) {
    for (u32 i = 0; i < RECORD_MIXED_RNG_MAX; i++) {
        for (u32 j = 0; j < stepCount; j++) {
            savFriendGrp->groups[i].rand = PRandom(savFriendGrp->groups[i].rand);
        }
    }
}
