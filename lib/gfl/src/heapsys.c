// From pokebw2 (GPL-3.0, https://github.com/fuddlesworth/pokebw2), src/gfl/heapsys.c, which is the same code in Black
// 2/White 2. The data keeps its dsd name; pokebw2 calls it sHeapMgr.
#include "types.h"
#include "gfl/heapsys.h"
#include "nitro/os.h"
#include "nnsys/fnd.h"
#include "work_area.h"

// Heaps past the root heaps, for child heaps
#define CHILD_HEAP_COUNT 24
#define HEAP_INDEX_NONE 0xff

// A heap's bytes: the size the game asks for, twice that on a PC target (work_area.h), where the works with pointers
// that fill it and the expanded heap's block headers are bigger. The root heaps (GFL_MemInit's) and the child heaps
// are scaled alike, so each child still fits its parent; a root heap of the caller's memory (GFL_HeapAddRoot) is the
// caller's to scale
#define HEAP_AREA_SIZE(size) WORK_AREA_SIZE(size)

// A block's alignment on a 64-bit PC target: the DS's 4 (-4: from the heap's end) raised to 8, the sign kept, as the
// blocks hold pointers (HeapBlockHeader's 32 bytes there keep the caller's pointer at the block's alignment). The
// child heaps, GFL_HeapAllocateCore, GFL_HeapCreateAllocatorCore's allocators and the largest-block query; an
// alignment of 8 or more is as given
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 8
#define HEAP_HOST_ALIGN(alignment) ((alignment) >= 0 ? ((alignment) < 8 ? 8 : (alignment)) : ((alignment) > -8 ? -8 : (alignment)))
#else
#define HEAP_HOST_ALIGN(alignment) (alignment)
#endif

typedef struct {
    NNSFndHeapHandle handle;
    // The heap and the memory a child heap is allocated from
    NNSFndHeapHandle parent;
    void *memory;
    u16 allocations;
    // Whether a heap without a parent was made from memory given to GFL_HeapAddRoot, which deleting it does not free
    u8 external;
} HeapEntry;

typedef struct {
    HeapEntry *heaps;
    // The index into heaps of each heap ID, or HEAP_INDEX_NONE
    u8 *indices;
    u16 maxHeapIds;
    u16 rootCount;
    u16 heapCount;
    u16 lastResult;
} HeapMgr;

static HeapMgr data_02146954;

NNSFndHeapHandle GFL_HeapGetBase(HeapID heapId) {
    u8 index = data_02146954.indices[heapId];

    if (index == HEAP_INDEX_NONE) {
        return NULL;
    }
    return data_02146954.heaps[index].handle;
}

NNSFndHeapHandle GFL_HeapGetParentBase(HeapID heapId) {
    u8 index = data_02146954.indices[heapId];

    if (index == HEAP_INDEX_NONE) {
        return NULL;
    }
    return data_02146954.heaps[index].parent;
}

void *GFL_HeapGetRawPtr(HeapID heapId) {
    u8 index = data_02146954.indices[heapId];

    if (index == HEAP_INDEX_NONE) {
        return NULL;
    }
    return data_02146954.heaps[index].memory;
}

u32 GFL_HeapGetAllocationCountCore(HeapID heapId) {
    u8 index = data_02146954.indices[heapId];

    if (index == HEAP_INDEX_NONE) {
        return 0;
    }
    return data_02146954.heaps[index].allocations;
}

#ifdef SDK_PORT
int PortMapLoad_RingHeapWanted(void);   // port/src/map_load.c
static u16 sPortHeapId;                 // the port's heap ID + 1 (GFL_HeapMgrInit), 0: none
#endif

BOOL GFL_HeapMgrInit(const HeapDef *defs, u16 rootCount, u16 maxHeapIds, u32 reserveSize) {
    u32 heapCount = rootCount + CHILD_HEAP_COUNT;
    u32 i;

    if (maxHeapIds < heapCount) {
        maxHeapIds = heapCount;
    }
#ifdef SDK_PORT
    // bw-port: one heap and one heap ID more than the game asks for (GFL_HeapPortID), the port's own heap through this
    // API (the widescreen's extra map blocks, field_g3d_mapper.c), whatever the Widescreen settings (turned on while the
    // game runs, the ring needs no restart; its memory is taken only when used): the game's heaps, IDs and child heap
    // slots are as on the DS. BWPORT_WIDE_RING=0: none, the tables as on the DS
    sPortHeapId = 0;
    if (PortMapLoad_RingHeapWanted()) {
        heapCount++;
        maxHeapIds++;
        sPortHeapId = maxHeapIds;
    }
#endif
    if (reserveSize != 0) {
        while (reserveSize % 4 != 0) {
            reserveSize++;
        }
        OS_AllocFromArenaLo(OS_ARENA_MAIN, reserveSize, 4);
    }
    data_02146954.heaps = OS_AllocFromArenaLo(OS_ARENA_MAIN, heapCount * sizeof(HeapEntry), 4);
    for (i = 0; i < heapCount; i++) {
        data_02146954.heaps[i].handle = NULL;
        data_02146954.heaps[i].parent = NULL;
        data_02146954.heaps[i].memory = NULL;
        data_02146954.heaps[i].allocations = 0;
        data_02146954.heaps[i].external = FALSE;
    }
    data_02146954.indices = OS_AllocFromArenaLo(OS_ARENA_MAIN, maxHeapIds, 4);
    for (i = 0; i < maxHeapIds; i++) {
        data_02146954.indices[i] = HEAP_INDEX_NONE;
    }
    data_02146954.maxHeapIds = maxHeapIds;
    data_02146954.rootCount = rootCount;
    data_02146954.heapCount = heapCount;
    data_02146954.lastResult = HEAP_RESULT_OK;
    for (i = 0; i < rootCount; i++) {
        void *memory = OS_AllocFromArenaLo(OS_ARENA_MAIN, HEAP_AREA_SIZE(defs[i].size), 4);

        if (memory != NULL) {
            data_02146954.heaps[i].handle = NNS_FndCreateExpHeapEx(memory, HEAP_AREA_SIZE(defs[i].size), 0);
            data_02146954.indices[i] = i;
        } else {
            data_02146954.lastResult = i;
            return FALSE;
        }
    }
    return TRUE;
}

#ifdef SDK_PORT
// the heap ID past the game's (GFL_HeapMgrInit), for the port's own heap: FALSE when there is none
BOOL GFL_HeapPortID(HeapID *heapId) {
    *heapId = sPortHeapId - 1;
    return sPortHeapId != 0;
}
#endif

BOOL GFL_HeapAddChild(HeapID parentHeapId, HeapID heapId, u32 size) {
    int alignment;
    NNSFndHeapHandle parent;
    void *memory;

    if (heapId & HEAPID_TAIL_BIT) {
        alignment = -4;
    } else {
        alignment = 4;
    }
    heapId &= HEAPID_TAIL_BIT - 1;
    if (data_02146954.indices[heapId] != HEAP_INDEX_NONE) {
        data_02146954.lastResult = HEAP_RESULT_1;
    } else if ((parent = GFL_HeapGetBase(parentHeapId & (HEAPID_TAIL_BIT - 1))) == NULL) {
        data_02146954.lastResult = HEAP_RESULT_2;
    } else if ((memory = NNS_FndAllocFromExpHeapEx(parent, HEAP_AREA_SIZE(size), HEAP_HOST_ALIGN(alignment))) == NULL) {
        data_02146954.lastResult = HEAP_RESULT_3;
    } else if (GFL_HeapAdd(parent, heapId, memory, HEAP_AREA_SIZE(size))) {
        return TRUE;
    }
    return FALSE;
}

BOOL GFL_HeapAddRoot(void *memory, u32 size, HeapID heapId) {
    heapId &= HEAPID_TAIL_BIT - 1;
    if (data_02146954.indices[heapId] != HEAP_INDEX_NONE) {
        data_02146954.lastResult = HEAP_RESULT_1;
    } else if (GFL_HeapAdd(NULL, heapId, memory, size)) {
        data_02146954.heaps[data_02146954.indices[heapId]].external = TRUE;
        return TRUE;
    }
    return FALSE;
}

BOOL GFL_HeapAdd(NNSFndHeapHandle parent, HeapID heapId, void *memory, u32 size) {
    int i;

    for (i = data_02146954.rootCount; i < data_02146954.heapCount; i++) {
        if (data_02146954.heaps[i].handle == NULL) {
            data_02146954.heaps[i].handle = NNS_FndCreateExpHeapEx(memory, size, 0);
            if (data_02146954.heaps[i].handle == NULL) {
                data_02146954.lastResult = HEAP_RESULT_5;
            } else {
                data_02146954.heaps[i].parent = parent;
                data_02146954.heaps[i].memory = memory;
                data_02146954.indices[heapId] = i;
                data_02146954.lastResult = HEAP_RESULT_OK;
                return TRUE;
            }
        }
    }
    data_02146954.lastResult = HEAP_RESULT_4;
    return FALSE;
}

BOOL GFL_HeapDeleteCore(HeapID heapId) {
    NNSFndHeapHandle heap;
    NNSFndHeapHandle parent;
    void *memory;
    u8 index;

    heapId &= HEAPID_TAIL_BIT - 1;
    heap = GFL_HeapGetBase(heapId);
    if (heap == NULL) {
        data_02146954.lastResult = HEAP_RESULT_1;
    } else {
        parent = GFL_HeapGetParentBase(heapId);
        memory = GFL_HeapGetRawPtr(heapId);
        index = data_02146954.indices[heapId];
        NNS_FndDestroyExpHeap(heap);
        if (parent == NULL || memory == NULL) {
            if (!data_02146954.heaps[index].external) {
                data_02146954.lastResult = HEAP_RESULT_2;
                return FALSE;
            }
        } else {
            NNS_FndFreeToExpHeap(parent, memory);
        }
        data_02146954.heaps[index].handle = NULL;
        data_02146954.heaps[index].parent = NULL;
        data_02146954.heaps[index].memory = NULL;
        data_02146954.heaps[index].allocations = 0;
        data_02146954.heaps[index].external = FALSE;
        data_02146954.indices[heapId] = HEAP_INDEX_NONE;
        return TRUE;
    }
    return FALSE;
}

void *GFL_HeapAllocateCore(HeapID heapId, u32 size) {
    int alignment;
    NNSFndHeapHandle heap;
    u32 interrupts;
    HeapBlockHeader *block;

    if (heapId & HEAPID_TAIL_BIT) {
        alignment = -4;
    } else {
        alignment = 4;
    }
    heapId &= HEAPID_TAIL_BIT - 1;
    if (heapId >= data_02146954.maxHeapIds) {
        data_02146954.lastResult = HEAP_RESULT_1;
    } else if ((heap = GFL_HeapGetBase(heapId)) == NULL) {
        data_02146954.lastResult = HEAP_RESULT_2;
    } else {
        interrupts = OS_DisableInterrupts();
        size += sizeof(HeapBlockHeader);
        block = NNS_FndAllocFromExpHeapEx(heap, size, HEAP_HOST_ALIGN(alignment));
        if (block == NULL) {
            data_02146954.lastResult = HEAP_RESULT_3;
        } else {
            block->magic = HEAP_BLOCK_MAGIC;
            block->heapId = heapId;
            data_02146954.heaps[data_02146954.indices[heapId]].allocations++;
            block++;
            data_02146954.lastResult = HEAP_RESULT_OK;
        }
        OS_RestoreInterrupts(interrupts);
        return block;
    }
    return NULL;
}

BOOL GFL_HeapFreeCore(void *ptr) {
    HeapBlockHeader *block = (HeapBlockHeader *)ptr - 1;
    HeapID heapId = ((HeapBlockHeader *)ptr - 1)->heapId;
    NNSFndHeapHandle heap;
    u32 interrupts;

    if (block->magic != HEAP_BLOCK_MAGIC) {
        data_02146954.lastResult = HEAP_RESULT_1;
    } else if (heapId >= data_02146954.maxHeapIds) {
        data_02146954.lastResult = HEAP_RESULT_2;
    } else if ((heap = GFL_HeapGetBase(heapId)) == NULL) {
        data_02146954.lastResult = HEAP_RESULT_3;
    } else if (GFL_HeapGetAllocationCountCore(heapId) == 0) {
        data_02146954.lastResult = HEAP_RESULT_4;
    } else {
        interrupts = OS_DisableInterrupts();
        data_02146954.heaps[data_02146954.indices[heapId]].allocations--;
        block->magic = HEAP_BLOCK_MAGIC - 1;
        NNS_FndFreeToExpHeap(heap, block);
        OS_RestoreInterrupts(interrupts);
        data_02146954.lastResult = HEAP_RESULT_OK;
        return TRUE;
    }
    return FALSE;
}

BOOL GFL_HeapCreateAllocatorCore(NNSFndAllocator *allocator, HeapID heapId, int alignment) {
    if (alignment < 0) {
        alignment = -alignment;
    }
    if (heapId & HEAPID_TAIL_BIT) {
        alignment = -alignment;
    }
    heapId &= HEAPID_TAIL_BIT - 1;
    if (heapId >= data_02146954.maxHeapIds) {
        data_02146954.lastResult = HEAP_RESULT_1;
    } else {
        NNS_FndInitAllocatorForExpHeap(allocator, GFL_HeapGetBase(heapId), HEAP_HOST_ALIGN(alignment));
        data_02146954.lastResult = HEAP_RESULT_OK;
        return TRUE;
    }
    return FALSE;
}

BOOL GFL_HeapResizeCore(void *ptr, u32 size) {
    HeapBlockHeader *block = (HeapBlockHeader *)ptr - 1;
    NNSFndHeapHandle heap;
    u32 oldSize;
    u32 newSize;
    BOOL result;

    if (block->heapId >= data_02146954.maxHeapIds) {
        data_02146954.lastResult = HEAP_RESULT_2;
    } else if ((heap = GFL_HeapGetBase(block->heapId)) == NULL) {
        data_02146954.lastResult = HEAP_RESULT_3;
    } else {
        oldSize = NNS_FndGetSizeForMBlockExpHeap(block);
        newSize = NNS_FndResizeForMBlockExpHeap(heap, block, size + sizeof(HeapBlockHeader));
        size += sizeof(HeapBlockHeader);
        result = TRUE;
        data_02146954.lastResult = HEAP_RESULT_OK;
        if (oldSize < size) {
            if (newSize == 0) {
                data_02146954.lastResult = HEAP_RESULT_4;
                result = FALSE;
            }
        } else if (newSize == oldSize) {
            data_02146954.lastResult = HEAP_RESULT_5;
            result = FALSE;
        }
        return result;
    }
    return FALSE;
}

u32 GFL_HeapGetFreeSizeCore(HeapID heapId) {
    heapId &= HEAPID_TAIL_BIT - 1;
    if (heapId >= data_02146954.maxHeapIds) {
        data_02146954.lastResult = HEAP_RESULT_1;
    } else {
        data_02146954.lastResult = HEAP_RESULT_OK;
        return NNS_FndGetTotalFreeSizeForExpHeap(GFL_HeapGetBase(heapId));
    }
    return 0;
}

u32 GFL_HeapGetHighestAllocatableSize(HeapID heapId) {
    heapId &= HEAPID_TAIL_BIT - 1;
    if (heapId >= data_02146954.maxHeapIds) {
        data_02146954.lastResult = HEAP_RESULT_1;
    } else {
        data_02146954.lastResult = HEAP_RESULT_OK;
        return NNS_FndGetAllocatableSizeForExpHeapEx(GFL_HeapGetBase(heapId), HEAP_HOST_ALIGN(4));
    }
    return 0;
}

u32 GFL_HeapGetSize(HeapID heapId) {
    NNSiFndHeapHead *heap;

    heapId &= HEAPID_TAIL_BIT - 1;
    if (heapId >= data_02146954.maxHeapIds) {
        data_02146954.lastResult = HEAP_RESULT_1;
    } else {
        heap = GFL_HeapGetBase(heapId);
        if (heap != NULL) {
            void *end = heap->heapEnd;

            data_02146954.lastResult = HEAP_RESULT_OK;
            return (u32)((u8 *)end - (u8 *)heap);
        }
    }
    return 0;
}

NNSFndHeapHandle GFL_HeapGetValidHeapBase(HeapID heapId) {
    heapId &= HEAPID_TAIL_BIT - 1;
    if (heapId >= data_02146954.maxHeapIds) {
        data_02146954.lastResult = HEAP_RESULT_1;
    } else {
        data_02146954.lastResult = HEAP_RESULT_OK;
        return GFL_HeapGetBase(heapId);
    }
    return NULL;
}

u16 GFL_HeapGetAllocationCount(HeapID heapId) {
    heapId &= HEAPID_TAIL_BIT - 1;
    if (heapId >= data_02146954.maxHeapIds) {
        data_02146954.lastResult = HEAP_RESULT_1;
    } else {
        data_02146954.lastResult = HEAP_RESULT_OK;
        return GFL_HeapGetAllocationCountCore(heapId);
    }
    return 0xffff;
}

HeapID GFL_HeapGetBlockHeapID(const void *ptr) {
    return ((const HeapBlockHeader *)ptr - 1)->heapId;
}

HeapDebugInfo *GFL_HeapGetBlockDebugInfoPtr(void *ptr) {
    HeapBlockHeader *block = (HeapBlockHeader *)((u8 *)ptr - sizeof(HeapBlockHeader));

    return &block->debug;
}

BOOL GFL_HeapStatusCheck(HeapID heapId) {
    heapId &= HEAPID_TAIL_BIT - 1;
    if (heapId >= data_02146954.maxHeapIds) {
        data_02146954.lastResult = HEAP_RESULT_1;
    } else if (GFL_HeapGetBase(heapId) == NULL) {
        data_02146954.lastResult = HEAP_RESULT_2;
    } else {
        data_02146954.lastResult = HEAP_RESULT_OK;
        return TRUE;
    }
    return FALSE;
}

u16 GFL_HeapGetLastResult(void) {
    return data_02146954.lastResult;
}
