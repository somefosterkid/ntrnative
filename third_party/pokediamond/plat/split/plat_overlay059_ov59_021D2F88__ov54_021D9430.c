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

u32 ov59_021D2F88(SaveData *saveData)
{
    RecordMixedRNG *v0 = SaveData_GetRecordMixedRNG(saveData);
    return ov59_021D2A2C(v0);
}

void *ov59_021D2F94(SaveData *saveData, enum HeapID heapID, u32 param2)
{
    RecordMixedRNG *v0 = SaveData_GetRecordMixedRNG(saveData);
    void *v1 = Heap_AllocAtEnd(heapID, param2);

    MI_CpuCopyFast(ov59_021D2A30(v0), v1, param2);

    return v1;
}

void ov59_021D2FBC(const UnkStruct_ov59_021D2FBC *param0)
{
    RecordMixedRNG *v0 = SaveData_GetRecordMixedRNG(param0->saveData);
    ov59_021D2AC4(param0->unk_08, param0->unk_0C, v0, param0->unk_10);
}

u32 ov59_021D2FD4(SaveData *saveData)
{
    ImageClips *imageClips = SaveData_GetImageClips(saveData);
    return DressUpPhoto_Size();
}

void *ov59_021D2FE0(SaveData *saveData, enum HeapID heapID, u32 param2)
{
    DressUpPhoto *photo;
    ImageClips *imageClips = SaveData_GetImageClips(saveData);
    void *v2 = Heap_AllocAtEnd(heapID, param2);

    photo = ImageClips_GetDressUpPhoto(imageClips, 0);
    MI_CpuCopyFast(photo, v2, param2);

    return v2;
}

void ov59_021D300C(const UnkStruct_ov59_021D2FBC *param0)
{
    ImageClips *imageClips = SaveData_GetImageClips(param0->saveData);
    sub_0202A6A8(param0->unk_08, param0->unk_0C, imageClips, param0->unk_10);
}

void ov59_021D3028(const UnkStruct_ov59_021D2FBC *param0);

void ov59_021D3048(const UnkStruct_ov59_021D2FBC *param0);

void ov59_021D3068(const UnkStruct_ov59_021D2FBC *param0);

void *ov59_021D3088(SaveData *saveData, enum HeapID heapID, u32 param2);

void ov59_021D3090(const UnkStruct_ov59_021D2FBC *param0);

void *ov59_021D30B4(SaveData *saveData, enum HeapID heapID, u32 param2);

void ov59_021D30DC(const UnkStruct_ov59_021D2FBC *param0);

extern const UnkStruct_ov59_021D33FC Unk_ov59_021D33FC[10];

void ov59_021D30E0(SaveData *saveData, UnkStruct_ov59_021D30E0 *param1);

void ov59_021D313C(SaveData *saveData, const UnkStruct_ov59_021D30E0 *param1);
