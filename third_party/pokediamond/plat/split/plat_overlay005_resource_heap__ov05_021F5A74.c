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

void *ResourceHeap_AllocItem(ResourceHeap *resHeap, u32 id, u32 dataSize, BOOL allocAtEnd);

void ResourceHeap_FreeItem(ResourceHeap *resHeap, u32 id)
{
    ResourceHeapItemHeader *item = ResourceHeap_FindItem(resHeap, id);
    GF_ASSERT(item != NULL);

    FreeHeapItemData(item->data);
    ResourceHeapItemHeader_Reset(item);
}

void *ResourceHeap_GetItemData(ResourceHeap *resHeap, u32 id)
{
    ResourceHeapItemHeader *item = ResourceHeap_FindItem(resHeap, id);

    GF_ASSERT(item != NULL);
    return item->data;
}

BOOL ResourceHeap_HasItem(ResourceHeap *resHeap, u32 id)
{
    ResourceHeapItemHeader *item = ResourceHeap_FindItem(resHeap, id);
    return item != NULL;
}

void *ResourceHeap_LoadMemberFromNARC(ResourceHeap *resHeap, u32 id, NARC *narc, u32 memberIndex, BOOL allocAtEnd);

void *ResourceHeap_AllocItemData(ResourceHeap *resHeap, u32 size, BOOL allocAtEnd);

void FreeHeapItemData(void *itemData);

ResourceHeapItemHeader *ResourceHeap_FindItem(ResourceHeap *resHeap, u32 id);

ResourceHeapItemHeader *ResourceHeap_FindFreeItem(ResourceHeap *resHeap);

void ResourceHeapItemHeader_Init(ResourceHeapItemHeader *item, u32 id, void *data);

void ResourceHeapItemHeader_Reset(ResourceHeapItemHeader *item);
