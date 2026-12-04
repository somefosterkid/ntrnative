#ifndef POKEHEARTGOLD_FRIEND_GROUP_H
#define POKEHEARTGOLD_FRIEND_GROUP_H

#include "pm_string.h"
#include "record_mixed_rng.h"
#include "save.h"



#define FGRP_MAX RECORD_MIXED_RNG_MAX

// Save chunk SAVE_FRIEND_GROUP: one RecordMixedRNG per enum RecordMixedRNGEntry.
typedef struct SaveFriendGroup {
    RecordMixedRNG groups[RECORD_MIXED_RNG_MAX];
} SAV_FRIEND_GRP;

u32 Save_FriendGroup_sizeof(void);
void sub_0202C738(SAV_FRIEND_GRP *savFriendGrp, int srcEntry, int destEntry);
void Save_FriendGroup_Init(void *savFriendGrp);
void sub_0202C78C(SAV_FRIEND_GRP *savFriendGrp, u32 stepCount);
u32 Save_FriendGroup_GetGroupId(SAV_FRIEND_GRP *savFriendGrp, s32 entry);
void sub_0202C7C0(SAV_FRIEND_GRP *savFriendGrp, int entry, u32 seed);
u32 sub_0202C7DC(const SAV_FRIEND_GRP *savFriendGrp);
u16 *sub_0202C7E0(SAV_FRIEND_GRP *savFriendGrp, int entry, int nameChoice);
void sub_0202C7F8(SAV_FRIEND_GRP *savFriendGrp, int entry, int nameChoice, String *outString);
void sub_0202C824(SAV_FRIEND_GRP *savFriendGrp, int entry, int gender);
u8 sub_0202C830(const SAV_FRIEND_GRP *savFriendGrp, int entry);
u8 sub_0202C83C(const SAV_FRIEND_GRP *savFriendGrp, int entry);
void sub_0202C848(SAV_FRIEND_GRP *savFriendGrp, int entry, int language);
BOOL sub_0202C860(SAV_FRIEND_GRP *savFriendGrp, u16 entry);
BOOL sub_0202C878(const SAV_FRIEND_GRP *savFriendGrp, int entry);
BOOL sub_0202C88C(const SAV_FRIEND_GRP *savFriendGrp, const u16 *groupName);
BOOL sub_0202C8C4(const RecordMixedRNG *entry);
BOOL sub_0202C8E4(const RecordMixedRNG *entry1, const RecordMixedRNG *entry2);
SAV_FRIEND_GRP *Save_FriendGroup_Get(SaveData *saveData);

#endif // POKEHEARTGOLD_FRIEND_GROUP_H
