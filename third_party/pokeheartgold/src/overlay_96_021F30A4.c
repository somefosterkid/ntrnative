#include "global.h"

#include "heap.h"
#include "overlay_96_ov96_sprite_mgr.h"

void *ov96_021F30A4(enum HeapID arg0);

void *ov96_021F30A4(enum HeapID heapID) {
    void *dest;

    dest = Heap_Alloc(heapID, sizeof(Ov96ArenaItemSlots));
    MI_CpuFill8(dest, 0U, sizeof(Ov96ArenaItemSlots));
    return dest;
}
