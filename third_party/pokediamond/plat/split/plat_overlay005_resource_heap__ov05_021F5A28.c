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

ResourceHeap *ResourceHeap_New(enum HeapID parentHeapID, enum HeapID heapID, u32 itemPoolSize, u32 itemCount);

void ResourceHeap_Free(ResourceHeap *resHeap);

void *ResourceHeap_AllocItem(ResourceHeap *resHeap, u32 id, u32 dataSize, BOOL allocAtEnd)
{
    ResourceHeapItemHeader *item = ResourceHeap_FindFreeItem(resHeap);
    GF_ASSERT(item != NULL);

    void *data = ResourceHeap_AllocItemData(resHeap, dataSize, allocAtEnd);

    ResourceHeapItemHeader_Init(item, id, data);
    return data;
}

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
