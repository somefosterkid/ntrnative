#include "global.h"

#include "friend_group.h"
#include "record_mixed_rng.h"

u32 Save_FriendGroup_sizeof(void) {
    return sizeof(SAV_FRIEND_GRP);
}

void sub_0202C738(SAV_FRIEND_GRP *savFriendGrp, int srcEntry, int destEntry) {
    savFriendGrp->groups[destEntry] = savFriendGrp->groups[srcEntry];
}
