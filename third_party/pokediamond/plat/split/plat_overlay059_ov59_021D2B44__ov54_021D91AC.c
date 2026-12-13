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

u32 ov59_021D2B44(const SaveData *saveData)
{
    return sizeof(TVWifiEpisode) * 4;
}

u32 ov59_021D2B4C(const SaveData *saveData)
{
    return sizeof(TVWifiEpisode) * 4;
}

u32 ov59_021D2B54(const SaveData *saveData)
{
    return sizeof(TVWifiEpisode) * 4;
}

BOOL ov59_021D2B5C(int param0, int param1);

void ov59_021D2B90(SaveData *saveData, TVWifiEpisode *param1, TVSegmentInstance *param2, int param3, int param4, int param5);

TVWifiEpisode *ov59_021D2C28(SaveData *saveData, enum HeapID heapID, u32 param2);

TVWifiEpisode *ov59_021D2C70(SaveData *saveData, enum HeapID heapID, u32 param2);

TVWifiEpisode *ov59_021D2CB4(SaveData *saveData, enum HeapID heapID, u32 param2);

TVWifiEpisode *ov59_021D2CF8(SaveData *saveData, enum HeapID heapID, u32 param2);

TVWifiEpisode *ov59_021D2D3C(SaveData *saveData, enum HeapID heapID, u32 param2);

TVWifiEpisode *ov59_021D2D80(SaveData *saveData, enum HeapID heapID, u32 param2);

BOOL ov59_021D2DC4(TVWifiEpisode *param0, int param1, const TVWifiEpisode *param2, int param3);

const void **ov59_021D2E40(int param0, const void **param1, const void **param2);

void ov59_021D2E60(TVWifiEpisode *param0, int param1, int param2, int param3, const void **param4, const void **param5, int param6);

void ov59_021D2F10(TVBroadcast *broadcast, int param1, int param2, const void **param3, const void **param4);

void ov59_021D2F38(TVBroadcast *broadcast, int param1, int param2, const void **param3, const void **param4);

void ov59_021D2F60(TVBroadcast *broadcast, int param1, int param2, const void **param3, const void **param4);
