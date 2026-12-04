#include "global.h"

#include "constants/heap.h"

#include "heap.h"
#include "save.h"
#include "player_data.h"
#include "unk_02034354.h"
#include "tv_broadcast.h"

struct TVBroadcast;

typedef u16 charcode_t;

u32 ov73_021E7A74(const SaveData *saveData);

TVBroadcast *sub_020270C4(SaveData *saveData);

void ov73_021E7AC0(SaveData *saveData, TVWifiEpisode *param1, TVSegmentInstance *param2, int param3, int param4, int param5);

TVWifiEpisode *ov73_021E7B3C(SaveData *saveData, enum HeapID heapID, u32 param2);

const void **ov73_021E7D54(u32 arg0, const void **arg1, const void **arg2);

TVWifiEpisode *ov73_021E7B3C(SaveData *saveData, enum HeapID heapID, u32 param2) {
    TVWifiEpisode *v0 = Heap_AllocAtEnd(heapID, param2);
    TVBroadcast *broadcast = sub_020270C4(saveData);

    ((param2 == ov73_021E7A74(saveData)) ? (void)0 : GF_AssertFail());
    ov73_021E7AC0(saveData, v0, broadcast->unk_18C, 4, 1, 3);

    return v0;
}

u32 ov73_021E7A7C(const SaveData *saveData);

TVWifiEpisode *ov73_021E7B84(SaveData *saveData, enum HeapID heapID, u32 param2);

TVWifiEpisode *ov73_021E7B84(SaveData *saveData, enum HeapID heapID, u32 param2) {
    TVWifiEpisode *v0 = Heap_AllocAtEnd(heapID, param2);
    TVBroadcast *broadcast = sub_020270C4(saveData);

    ((param2 == ov73_021E7A7C(saveData)) ? (void)0 : GF_AssertFail());
    ov73_021E7AC0(saveData, v0, broadcast->unk_0C, 4, 1, 4);

    return v0;
}

u32 ov73_021E7A84(const SaveData *saveData);

TVWifiEpisode *ov73_021E7BC8(SaveData *saveData, enum HeapID heapID, u32 param2);

TVWifiEpisode *ov73_021E7BC8(SaveData *saveData, enum HeapID heapID, u32 param2) {
    TVWifiEpisode *v0 = Heap_AllocAtEnd(heapID, param2);
    TVBroadcast *broadcast = sub_020270C4(saveData);

    ((param2 == ov73_021E7A84(saveData)) ? (void)0 : GF_AssertFail());
    ov73_021E7AC0(saveData, v0, broadcast->unk_CC, 4, 1, 5);

    return v0;
}

TVWifiEpisode *ov73_021E7C0C(SaveData *saveData, enum HeapID heapID, u32 param2);

TVWifiEpisode *ov73_021E7C0C(SaveData *saveData, enum HeapID heapID, u32 param2) {
    TVWifiEpisode *v0 = Heap_AllocAtEnd(heapID, param2);
    TVBroadcast *broadcast = sub_020270C4(saveData);

    ((param2 == ov73_021E7A74(saveData)) ? (void)0 : GF_AssertFail());
    ov73_021E7AC0(saveData, v0, broadcast->unk_18C, 4, 0, 0);

    return v0;
}

TVWifiEpisode *ov73_021E7C50(SaveData *saveData, enum HeapID heapID, u32 param2);

TVWifiEpisode *ov73_021E7C50(SaveData *saveData, enum HeapID heapID, u32 param2) {
    TVWifiEpisode *v0 = Heap_AllocAtEnd(heapID, param2);
    TVBroadcast *broadcast = sub_020270C4(saveData);

    ((param2 == ov73_021E7A7C(saveData)) ? (void)0 : GF_AssertFail());
    ov73_021E7AC0(saveData, v0, broadcast->unk_0C, 4, 0, 1);

    return v0;
}

TVWifiEpisode *ov73_021E7C94(SaveData *saveData, enum HeapID heapID, u32 param2);

TVWifiEpisode *ov73_021E7C94(SaveData *saveData, enum HeapID heapID, u32 param2) {
    TVWifiEpisode *v0 = Heap_AllocAtEnd(heapID, param2);
    TVBroadcast *broadcast = sub_020270C4(saveData);

    ((param2 == ov73_021E7A84(saveData)) ? (void)0 : GF_AssertFail());
    ov73_021E7AC0(saveData, v0, broadcast->unk_CC, 4, 0, 2);

    return v0;
}

BOOL ov73_021E7A8C(int param0, int param1);

BOOL ov73_021E7CD8(TVWifiEpisode *param0, int param1, const TVWifiEpisode *param2, int param3);

BOOL ov73_021E7CD8(TVWifiEpisode *param0, int param1, const TVWifiEpisode *param2, int param3) {
    int v0;

    if (param2->details.segmentID == 0) {
        return 0;
    }

    if (ov73_021E7A8C(param3, param2->details.segmentID) == 0) {
        return -1;
    }

    for (v0 = 0; v0 < param1; v0++) {
        if (param0[v0].details.segmentID == 0) {
            param0[v0] = *param2;
            return 1;
        }
    }

    for (v0 = 0; v0 < param1; v0++) {
        if (param0[v0].details.timesPlayed >= 3) {
            param0[v0] = *param2;
            return 1;
        }
    }

    return 0;
}

const void **ov73_021E7D54(u32 a0, const void **arg1, const void **arg2) {
    PlayerProfile *profile;
    const void **v0;

    v0 = arg2;
    profile = sub_02034818(a0);
    if (profile == NULL) {
        return NULL;
    }
    if (PlayerProfile_GetVersion(profile) != 0) {
        v0 = arg1;
    }
    return v0;
}
