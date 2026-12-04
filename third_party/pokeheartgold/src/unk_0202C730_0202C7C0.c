#include "global.h"

#include "friend_group.h"
#include "math_util.h"
#include "pm_string.h"
#include "record_mixed_rng.h"
#include "save.h"

void sub_0202C7C0(SAV_FRIEND_GRP *savFriendGrp, int entry, u32 seed) {
    savFriendGrp->groups[entry].seed = seed;
    savFriendGrp->groups[entry].rand = PRandom(seed);
}

u32 sub_0202C7DC(const SAV_FRIEND_GRP *savFriendGrp) {
    return savFriendGrp->groups[RECORD_MIXED_RNG_PLAYER_OVERRIDE].rand;
}

u16 *sub_0202C7E0(SAV_FRIEND_GRP *savFriendGrp, int entry, int nameChoice) {
    if (nameChoice == RECORD_MIXED_RNG_GROUP_NAME) {
        return savFriendGrp->groups[entry].groupName;
    }
    return savFriendGrp->groups[entry].playerName;
}

void sub_0202C7F8(SAV_FRIEND_GRP *savFriendGrp, int entry, int nameChoice, String *outString) {
    u16 *name;
    if (nameChoice == RECORD_MIXED_RNG_GROUP_NAME) {
        name = savFriendGrp->groups[entry].groupName;
        CopyStringToU16Array(outString, name, NELEMS(savFriendGrp->groups[entry].groupName));
    } else {
        name = savFriendGrp->groups[entry].playerName;
        CopyStringToU16Array(outString, name, NELEMS(savFriendGrp->groups[entry].playerName));
    }
}

void sub_0202C824(SAV_FRIEND_GRP *savFriendGrp, int entry, int gender) {
    savFriendGrp->groups[entry].gender = gender;
}

u8 sub_0202C830(const SAV_FRIEND_GRP *savFriendGrp, int entry) {
    return savFriendGrp->groups[entry].gender;
}

u8 sub_0202C83C(const SAV_FRIEND_GRP *savFriendGrp, int entry) {
    return savFriendGrp->groups[entry].language;
}

void sub_0202C848(SAV_FRIEND_GRP *savFriendGrp, int entry, int language) {
    savFriendGrp->groups[entry].language = language;
}

SAV_FRIEND_GRP *Save_FriendGroup_Get(SaveData *saveData) {
    return SaveArray_Get(saveData, SAVE_FRIEND_GROUP);
}
