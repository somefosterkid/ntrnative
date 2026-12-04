#include "global.h"

#include "friend_group.h"
#include "string_util.h"
#include "unk_0202C730.h"
#include "record_mixed_rng.h"


BOOL sub_0202C88C(const SAV_FRIEND_GRP *savFriendGrp, const u16 *groupName) {
    s32 i;
    
    if (*groupName == 0xFFFF) {
        return FALSE;
    }
    i = 0;
    do {
        if (StringNotEqualN(groupName, savFriendGrp->groups[i].groupName, NELEMS(savFriendGrp->groups[i].groupName)) == FALSE) {
            return TRUE;
        }
        i++;
    } while (i < RECORD_MIXED_RNG_MAX);
    return FALSE;
}

BOOL sub_0202C8C4(const RecordMixedRNG *entry) {
    if (entry->groupName[0] == 0xFFFF) {
        return 1;
    }
    if (entry->playerName[0] == 0xFFFF) {
        return 1;
    }
    return 0;
}

BOOL sub_0202C8E4(const RecordMixedRNG *entry1, const RecordMixedRNG *entry2) {
    if (StringNotEqualN(entry1->playerName, entry2->playerName, NELEMS(entry1->playerName))) {
        return 0;
    }

    if (StringNotEqualN(entry1->groupName, entry2->groupName, NELEMS(entry1->groupName))) {
        return 0;
    }

    if (entry1->gender != entry2->gender) {
        return 0;
    }

    if (entry1->language != entry2->language) {
        return 0;
    }

    if (entry1->seed != entry2->seed) {
        return 0;
    }

    return 1;
}
