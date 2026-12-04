#include "global.h"

#include "friend_group.h"
#include "record_mixed_rng.h"

BOOL sub_0202C878(const SAV_FRIEND_GRP *savFriendGrp, int entry) {
    return sub_0202C8E4(&savFriendGrp->groups[RECORD_MIXED_RNG_PLAYER_OVERRIDE], &savFriendGrp->groups[entry]);
}
