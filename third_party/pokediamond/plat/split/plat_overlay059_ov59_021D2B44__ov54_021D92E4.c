#include "pch/global_pch.h"
#define ErrorHandling_AssertFail GF_AssertFail
#define SaveData_GetTVBroadcast Save_SafariZone_Get
#define ov59_021D2B44 ov54_021D91AC
#define ov59_021D2B4C ov54_021D91B4
#define ov59_021D2B54 ov54_021D91BC
#include "pch/global_pch.h"
#include "overlay059/ov59_021D2B44.h"

#include <nitro.h>
#include <string.h>

#include "struct_defs/tv.h"

#include "savedata/save_table.h"

#include "charcode_util.h"
#include "communication_information.h"
#include "heap.h"
#include "save_player.h"
#include "savedata.h"
#include "trainer_info.h"

extern __attribute__((aligned(4))) const u8 Unk_ov59_021D33B0[15];

extern __attribute__((aligned(4))) const u8 Unk_ov59_021D33D0[20];

extern __attribute__((aligned(4))) const u8 Unk_ov59_021D3398[9];

extern __attribute__((aligned(4))) const u8 Unk_ov59_021D33A4[9];

extern __attribute__((aligned(4))) const u8 Unk_ov59_021D33C0[16];

extern __attribute__((aligned(4))) const u8 Unk_ov59_021D3390[7];

extern const u8 *const Unk_ov59_021D33E4[6];

u32 ov59_021D2B44(const SaveData *saveData);

u32 ov59_021D2B4C(const SaveData *saveData);

u32 ov59_021D2B54(const SaveData *saveData);

BOOL ov59_021D2B5C(int param0, int param1);

void ov54_021D91C4(SaveData *saveData, TVWifiEpisode *param1, TVSegmentInstance *param2, int param3);

TVWifiEpisode *ov59_021D2C28(SaveData *saveData, enum HeapID heapID, u32 param2);

TVWifiEpisode *ov59_021D2C70(SaveData *saveData, enum HeapID heapID, u32 param2);

TVWifiEpisode *ov54_021D9238(SaveData *saveData, enum HeapID heapID, u32 param2);

TVWifiEpisode *ov54_021D9274(SaveData *saveData, enum HeapID heapID, u32 param2);

TVWifiEpisode *ov54_021D92AC(SaveData *saveData, enum HeapID heapID, u32 param2);

TVWifiEpisode *ov59_021D2D80(SaveData *saveData, enum HeapID heapID, u32 param2);

BOOL ov54_021D92E4(TVWifiEpisode *param0, int param1, const TVWifiEpisode *param2)
{
    int v0;

    if (param2->details.segmentID == 0) {
        return 0;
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

const void **ov59_021D2E40(int param0, const void **param1, const void **param2);

void ov54_021D9350(TVWifiEpisode *param0, int param1, int param2, int param3, const void **param4)
{
    u8 v0[16];
    int v1, v2, v3;

    MI_CpuClear8(v0, 16);

    v1 = 0;

    for (v2 = 0; v2 < param2; v2++) {
        if (param4[v2] == NULL) {
            continue;
        }

        for (v3 = 0; v3 < 4; v3++) {
            while (param4[v1] == NULL || v1 == v2 || v0[v1] == 4) {
                v1++;
                v1 %= param2;
            }

            v0[v1]++;

            if (v1 != param3) {
                ov54_021D92E4(param0, param1, &((const TVWifiEpisode *)param4[v1])[v3]);
            }
        }
    }
}

void ov59_021D2F10(TVBroadcast *broadcast, int param1, int param2, const void **param3, const void **param4);

void ov59_021D2F38(TVBroadcast *broadcast, int param1, int param2, const void **param3, const void **param4);

void ov59_021D2F60(TVBroadcast *broadcast, int param1, int param2, const void **param3, const void **param4);
