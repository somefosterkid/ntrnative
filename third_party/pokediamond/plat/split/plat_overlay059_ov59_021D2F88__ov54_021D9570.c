#define ErrorHandling_AssertFail GF_AssertFail
#define Unk_ov59_021D33FC ov54_021D9780
#include "pch/global_pch.h"
#include "overlay059/ov59_021D2F88.h"

#include <nitro.h>
#include <string.h>

#include "struct_decls/tv_broadcast.h"
#include "struct_defs/dress_up_photo.h"
#include "struct_defs/image_clips.h"
#include "struct_defs/wifi_player_profile.h"

#include "overlay059/ov59_021D2A2C.h"
#include "overlay059/ov59_021D2B44.h"
#include "overlay059/struct_ov59_021D30E0.h"
#include "savedata/save_table.h"

#include "battle_tower_save.h"
#include "communication_information.h"
#include "communication_system.h"
#include "heap.h"
#include "rankings.h"
#include "record_mixed_rng.h"
#include "savedata.h"
#include "unk_020298BC.h"
#include "unk_0202E2CC.h"
#include "unk_02073700.h"

typedef struct {
    enum HeapID heapID;
    SaveData *saveData;
    int unk_08;
    int unk_0C;
    const void **unk_10;
    const void **unk_14;
} UnkStruct_ov59_021D2FBC;

typedef u32 (*UnkFuncPtr_ov59_021D33FC)(SaveData *);
typedef void *(*UnkFuncPtr_ov59_021D33FC_1)(SaveData *, enum HeapID heapID, u32);
typedef void (*UnkFuncPtr_ov59_021D33FC_2)(const UnkStruct_ov59_021D2FBC *);

typedef struct {
    UnkFuncPtr_ov59_021D33FC unk_00;
    UnkFuncPtr_ov59_021D33FC_1 unk_04;
    UnkFuncPtr_ov59_021D33FC_2 unk_08;
} UnkStruct_ov59_021D33FC;

u32 ov59_021D2F88(SaveData *saveData);

void *ov59_021D2F94(SaveData *saveData, enum HeapID heapID, u32 param2);

void ov59_021D2FBC(const UnkStruct_ov59_021D2FBC *param0);

u32 ov59_021D2FD4(SaveData *saveData);

void *ov59_021D2FE0(SaveData *saveData, enum HeapID heapID, u32 param2);

void ov59_021D300C(const UnkStruct_ov59_021D2FBC *param0);

void ov59_021D3028(const UnkStruct_ov59_021D2FBC *param0);

void ov59_021D3048(const UnkStruct_ov59_021D2FBC *param0);

void ov59_021D3068(const UnkStruct_ov59_021D2FBC *param0);

void *ov59_021D3088(SaveData *saveData, enum HeapID heapID, u32 param2);

void ov59_021D3090(const UnkStruct_ov59_021D2FBC *param0);

void *ov59_021D30B4(SaveData *saveData, enum HeapID heapID, u32 param2);

void ov59_021D30DC(const UnkStruct_ov59_021D2FBC *param0);

// D/P: no seal/ribbon slots (Platinum rows 2-4), the record-mix rows come first
extern const UnkStruct_ov59_021D33FC Unk_ov59_021D33FC[7];

void ov54_021D9570(SaveData *saveData, UnkStruct_ov59_021D30E0 *param1)
{
    u32 v0;
    void *v1;
    int v2, v3;
    u32 v4 = 3000;
    u8 *v5 = param1->unk_00;
    const UnkStruct_ov59_021D33FC *v6 = Unk_ov59_021D33FC;

    v3 = NELEMS(Unk_ov59_021D33FC);

    for (v2 = 0; v2 < v3; v2++) {
        v0 = v6[v2].unk_00(saveData);
        v1 = v6[v2].unk_04(saveData, HEAP_ID_51, v0);

        GF_ASSERT(v4 > v0);

        MI_CpuCopyFast(v1, v5, v0);
        Heap_Free(v1);

        v5 += v0;
        v4 -= v0;
    }
}

void ov54_021D95CC(SaveData *saveData, const UnkStruct_ov59_021D30E0 *param1);
