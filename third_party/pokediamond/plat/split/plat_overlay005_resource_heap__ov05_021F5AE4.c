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

void ResourceHeap_FreeItem(ResourceHeap *resHeap, u32 id);

void *ResourceHeap_GetItemData(ResourceHeap *resHeap, u32 id);

BOOL ResourceHeap_HasItem(ResourceHeap *resHeap, u32 id);

void *ResourceHeap_LoadMemberFromNARC(ResourceHeap *resHeap, u32 id, NARC *narc, u32 memberIndex, BOOL allocAtEnd)
{
    u32 memberSize = NARC_GetMemberSize(narc, memberIndex);
    void *buffer = ResourceHeap_AllocItem(resHeap, id, memberSize, allocAtEnd);

    NARC_ReadWholeMember(narc, memberIndex, buffer);
    return buffer;
}

void *ResourceHeap_AllocItemData(ResourceHeap *resHeap, u32 size, BOOL allocAtEnd)
{
    void *data;

    if (allocAtEnd == FALSE) {
        data = Heap_Alloc(resHeap->heapID, size);
    } else {
        data = Heap_AllocAtEnd(resHeap->heapID, size);
    }

    GF_ASSERT(data != NULL);
    return data;
}

void FreeHeapItemData(void *itemData)
{
    Heap_Free(itemData);
}

ResourceHeapItemHeader *ResourceHeap_FindItem(ResourceHeap *resHeap, u32 id)
{
    u32 i = resHeap->itemCount;
    ResourceHeapItemHeader *iter = resHeap->items;

    while (i) {
        if (iter->data != NULL && iter->id == id) {
            return iter;
        }

        iter++;
        i--;
    }

    return NULL;
}

ResourceHeapItemHeader *ResourceHeap_FindFreeItem(ResourceHeap *resHeap)
{
    u32 i = resHeap->itemCount;
    ResourceHeapItemHeader *iter = resHeap->items;

    while (i) {
        if (iter->data == NULL) {
            return iter;
        }

        iter++;
        i--;
    }

    return NULL;
}

void ResourceHeapItemHeader_Init(ResourceHeapItemHeader *item, u32 id, void *data);

void ResourceHeapItemHeader_Reset(ResourceHeapItemHeader *item);
