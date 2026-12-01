#include "global.h"

#include "heap.h"
#include "pm_string.h"
#include "overlay_99_pokeathlon_event_record.h"

s32 ov99_021E92EC(PokeathlonEventRecord *, void *, void *);

void ov99_021E93DC(PokeathlonEventRecord *arg0, PokeathlonEventRecordArgs *arg1);

void ov99_021E93DC(PokeathlonEventRecord *arg0, PokeathlonEventRecordArgs *arg1) {
    PokeathlonEventRecordData *dest;

    dest = Heap_Alloc(arg0->heapId, sizeof(PokeathlonEventRecordData));
    MI_CpuFill8(dest, 0U, sizeof(PokeathlonEventRecordData));
    dest->args = arg1;
    ov99_021E92EC(arg0, arg1->recordsSolo, dest->records);
    dest->name = String_New(8U, arg0->heapId);
    arg0->data = dest;
}

void ov99_021E9418(PokeathlonEventRecordData *arg0);

void ov99_021E9418(PokeathlonEventRecordData *ptr) {
    String_Delete(ptr->name);
    Heap_Free(ptr);
}
