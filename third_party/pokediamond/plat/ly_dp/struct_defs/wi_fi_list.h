#ifndef POKEPLATINUM_STRUCT_DEF_WI_FI_LIST_H
#define POKEPLATINUM_STRUCT_DEF_WI_FI_LIST_H

#include <dwc.h>

/* D/P layout (opt-in layer, -I../plat/ly_dp): the friend record is 0x30 bytes; Platinum appends
 * unk_30..unk_36 (0x38). WiFiList is 0x7C0 in D/P (WiFiList_Init clears 0x1F << 6). */
typedef struct {
    u16 unk_00[8];
    u16 unk_10[8];
    u32 unk_20;
    u16 unk_24;
    u16 unk_26;
    u16 unk_28;
    u16 year;
    u8 month;
    u8 day;
    u8 unk_2E;
    u8 unk_2F;
} UnkStruct_0202B370_sub1;

typedef struct WiFiList {
    DWCUserData userData;
    DWCFriendData friendData[32];
    UnkStruct_0202B370_sub1 unk_1C0[32];
} WiFiList;

#endif // POKEPLATINUM_STRUCT_DEF_WI_FI_LIST_H
