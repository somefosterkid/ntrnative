#include "overlay005/resource_heap.h"

#include <nitro.h>
#include <string.h>

#include "constants/heap.h"

#include "heap.h"
#include "narc.h"

#define RESOURCE_HEAP_ITEM_HEADER_INVALID_ID 0

void *ResourceHeap_AllocItemData(ResourceHeap *resHeap, u32 size, BOOL allocAtEnd);
void FreeHeapItemData(void *itemData);
ResourceHeapItemHeader *ResourceHeap_FindItem(ResourceHeap *resHeap, u32 id);
ResourceHeapItemHeader *ResourceHeap_FindFreeItem(ResourceHeap *resHeap);
void ResourceHeapItemHeader_Init(ResourceHeapItemHeader *item, u32 id, void *data);
void ResourceHeapItemHeader_Reset(ResourceHeapItemHeader *item);

ResourceHeap *ResourceHeap_New(enum HeapID parentHeapID, enum HeapID heapID, u32 itemPoolSize, u32 itemCount)
{
    u32 itemHeadersSize = sizeof(ResourceHeapItemHeader) * itemCount;
    u32 heapSize = itemPoolSize + itemHeadersSize + sizeof(ResourceHeap);

    BOOL heapCreated = Heap_Create(parentHeapID, heapID, heapSize);
    GF_ASSERT(heapCreated == TRUE);

    itemPoolSize = heapSize - itemPoolSize;
    ResourceHeap *resHeap = Heap_Alloc(heapID, itemPoolSize);

    GF_ASSERT(resHeap != NULL);
    memset(resHeap, 0, itemPoolSize);

    resHeap->parentHeapID = parentHeapID;
    resHeap->heapID = heapID;
    resHeap->itemCount = itemCount;
    resHeap->heapSize = heapSize;
    resHeap->itemHeadersSize = itemHeadersSize;
    resHeap->items = (void *)((u8 *)resHeap + sizeof(ResourceHeap));

    return resHeap;
}

void ResourceHeap_Free(ResourceHeap *resHeap)
{
    u32 i = resHeap->itemCount;
    ResourceHeapItemHeader *iter = resHeap->items;

    while (i) {
        if (iter->data != NULL) {
            ResourceHeap_FreeItem(resHeap, iter->id);
        }

        i--;
        iter++;
    }

    enum HeapID heapID = resHeap->heapID;

    Heap_Free(resHeap);
    Heap_Destroy(heapID);
}

void *ResourceHeap_AllocItem(ResourceHeap *resHeap, u32 id, u32 dataSize, BOOL allocAtEnd);

void ResourceHeap_FreeItem(ResourceHeap *resHeap, u32 id);

void *ResourceHeap_GetItemData(ResourceHeap *resHeap, u32 id);

BOOL ResourceHeap_HasItem(ResourceHeap *resHeap, u32 id);

void *ResourceHeap_LoadMemberFromNARC(ResourceHeap *resHeap, u32 id, NARC *narc, u32 memberIndex, BOOL allocAtEnd);

void *ResourceHeap_AllocItemData(ResourceHeap *resHeap, u32 size, BOOL allocAtEnd);

void FreeHeapItemData(void *itemData);

ResourceHeapItemHeader *ResourceHeap_FindItem(ResourceHeap *resHeap, u32 id);

ResourceHeapItemHeader *ResourceHeap_FindFreeItem(ResourceHeap *resHeap);

void ResourceHeapItemHeader_Init(ResourceHeapItemHeader *item, u32 id, void *data);

void ResourceHeapItemHeader_Reset(ResourceHeapItemHeader *item);
