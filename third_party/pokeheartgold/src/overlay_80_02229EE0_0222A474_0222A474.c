#include "global.h"

#include "frontier/overlay_80_02229EE0.h"

#include "heap.h"

void *ov80_02229F04(FrontierTrainerData *trainer, s32 trainerID, u32 heapID, u32 narcID);

void ov80_0222A474(FrontierTrainerData *a0, u16 a1, u32 a2, u32 a3) {
    Heap_Free(ov80_02229F04(a0, a1, a2, a3));
}
