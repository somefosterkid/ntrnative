// Black's code at main 0x020097bc-0x02009ed4. Placed by tools/gap_files.py from 28 asserts, 20 pokebw2, 3 name.

#include "types.h"
#include "dwc/dwc.h"
#include "gfl/dwc_rapcommon.h"
#include "gfl/heap.h"
#include "gfl/std.h"
#include "gfl/overlay.h"
#include "gfl/rtc_cache.h"
#include "gfl/str.h"
#include "nitro/mi.h"
#include "nitro/rtc.h"
#include "save/player_info.h"
#include "save/save_control.h"
#include "save/wifi_list.h"
#include "struct_decls.h"
// Declarations from the references' headers that the functions below need (tools/ref_decls.py): they
// belong in the library's header
#define WIFI_LIST_RECORD_MAX 9999


struct StrBuf {
    u16 size;
    u16 length;
    u32 magic;
    u16 chars[1];
};

extern u32 OVERLAY_10_ID[];
extern u32 OVERLAY_11_ID[];
extern u32 OVERLAY_13_ID[];
extern u32 OVERLAY_9_ID[];

u32 func_020097bc(void);

WifiList *populateWifiList(u32 heapId);

void copyWifilist(const WifiList *src, WifiList *dest);

void initWifi(WifiList *wifiList);

DWCUserData *func_02009860(WifiList *wifiList);

u32 func_02009864(WifiList *wifiList, u32 index, u32 param);


void func_02009918(WifiList *wifiList, u32 index, u32 param, u32 value);


DWCFriendData *func_020099c8(WifiList *wifiList, u32 index);

u16 *func_020099d4(WifiList *wifiList, u32 index);

void func_020099e4(WifiList *wifiList, u32 index, StrBuf *dest);

void func_02009a00(WifiList *wifiList, u32 index, const StrBuf *src);

BOOL func_02009a1c(WifiList *wifiList, u32 index);

BOOL func_02009a34(WifiList *wifiList);

u32 func_02009a54(WifiList *wifiList);

void func_02009a74(WifiList *wifiList, u32 index);


void func_02009ae4(WifiList *wifiList, u32 dest, u32 src);

void func_02009b3c(WifiList *wifiList);

void func_02009b80(WifiList *wifiList, u32 index) {
    RTCDate date;

    RTC_GetCachedDate(&date);
    wifiList->friends[index].lastYear = date.year + 2000;
    wifiList->friends[index].lastMonth = date.month;
    wifiList->friends[index].lastDay = date.day;
}

void func_02009bb8(WifiList *wifiList, s32 index, u32 wins, u32 losses, u32 draws);

void func_02009c24(WifiList *wifiList, s32 srcIndex, s32 destIndex);

void func_02009ca8(const DWCUserData *userData, DWCFriendData *token);

void func_02009cb0(WifiList *wifiList, DWCFriendData *token);

s32 func_02009cc0(WifiList *wifiList);

BOOL func_02009ce4(WifiList *wifiList);

WifiList *func_02009d08(SaveControl *save);

BOOL func_02009d1c(WifiList *wifiList, PlayerInfo *info, u32 *friendIndex);

BOOL func_02009d50(WifiList *wifiList, const u16 *name, u32 id, u32 gender, u32 *friendIndex);


u32 PalPadFriendList_GetSize(void);

void PalPadFriendList_Init(PalPadFriendList *list);

s32 func_02009db8(PalPadFriendList *list, u32 id);

void func_02009de8(PalPadFriendList *list, PlayerInfo *info);

u32 func_02009e40(PalPadFriendList *list, u32 index);

PlayerInfo *func_02009e54(PalPadFriendList *list, u32 index);

BOOL func_02009e74(PalPadFriendList *list, u32 id);

u32 func_02009e8c(PalPadFriendList *list);

u32 func_02009ea8(PalPadFriendList *list);

void func_02009eb0(PalPadFriendList *list);

PalPadFriendList *getPalPadFriendListAddress(SaveControl *save);
