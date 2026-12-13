#include "overlay005/resource_heap.h"

void *ov05_021F5A20(ResourceHeap *resHeap, u32 size, BOOL allocAtEnd)
{
    return ResourceHeap_AllocItemData(resHeap, size, allocAtEnd);
}
