#include "global.h"

#include "sys_task.h"
#include "unk_02078DD8.h"

void Heap_Free(void *ptr);

void sub_02078E28(void *ptr) {
    Heap_Free(ptr);
}
