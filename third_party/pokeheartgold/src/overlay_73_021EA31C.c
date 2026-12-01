#include "global.h"

#include "constants/heap.h"

#include "save.h"
#include "sys_task.h"
#include "heap.h"
#include "unk_02069528.h"
#include "error_handling.h"
#include "overlay_73_unk_struct_020961_e8_t.h"

SysTask *Save_GetPlayerMixingRankingEntry(SysTaskFunc callback, void *param, u32 priority);

SysTask *ov73_021EA31C(SysTaskFunc callback, void *param, int priority);

UnkStruct_02069528 *ov73_021EA348(SaveData *arg0, enum HeapID arg1, u32 arg2);
void ov73_021EA370(void);

typedef struct OV73_SaveChunk {
    u32 (*getSize)(SaveData *);
    void *(*load)(SaveData *, enum HeapID, u32);
    void *unused;
} OV73_SaveChunk;

extern const OV73_SaveChunk ov73_021EA744[10];
void ov73_021EA374(SaveData *saveData, UnkStruct_ov59_021D30E0 *dest);

SysTask *ov73_021EA31C(SysTaskFunc callback, void *param, int priority) {
    return Save_GetPlayerMixingRankingEntry(callback, param, priority);
}

struct Rankings;

typedef struct Rankings Rankings;

Rankings *Save_Rankings_Get(SaveData *saveData);

#if defined(SDK_PORT) || defined(NONMATCHING)
void Save_UpdateRankingsFromMixing(SaveData *saveData, u8 participantIndex, u8 participantCount, const void **rankingData, enum HeapID heapID);
#else
void Save_UpdateRankingsFromMixing(SaveData *saveData, int participantIndex, u8 participantCount, const void **rankingData, enum HeapID heapID);
#endif

typedef struct {
    enum HeapID heapID;
    SaveData *saveData;
    int unk_08;
    int unk_0C;
    const void **unk_10;
    const void **unk_14;
} UnkStruct_ov59_021D2FBC;

void ov73_021EA324(const UnkStruct_ov59_021D2FBC *param0);

void ov73_021EA324(const UnkStruct_ov59_021D2FBC *param0) {
    Rankings *v0 = Save_Rankings_Get(param0->saveData);

    Save_UpdateRankingsFromMixing(param0->saveData, param0->unk_0C, param0->unk_08, param0->unk_10, param0->heapID);
}

UnkStruct_02069528 *ov73_021EA348(SaveData *saveData, enum HeapID heapID, u32 size) {
    UnkStruct_02069528 *v0;

    v0 = Heap_AllocAtEnd(heapID, size);
    MI_CpuFill8(v0, 0U, size);
    sub_02069528(saveData, 0, v0);
    return v0;
}

void ov73_021EA370(void) {
}

void ov73_021EA374(SaveData *saveData, UnkStruct_ov59_021D30E0 *dest) {
    u32 size;
    void *src;
    const OV73_SaveChunk *chunk;
    u32 remaining;
    u8 *dst;
    s32 i;

    remaining = 3000;
    chunk = ov73_021EA744;
    i = 0;
    dst = dest->unk_00;
    do {
        size = chunk->getSize(saveData);
        src = chunk->load(saveData, HEAP_ID_50, size);
        if (remaining <= size) {
            GF_AssertFail();
        }
        MIi_CpuCopyFast(src, dst, size);
        Heap_Free(src);
        remaining = remaining - size;
        dst = dst + size;
        chunk = chunk + 1;
        i = i + 1;
    } while (i < 10);
}
