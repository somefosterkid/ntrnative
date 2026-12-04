#include "global.h"

#include "sys_task.h"
#include "unk_02078DD8.h"

void Heap_Free(void *ptr);

void WifiStatusData_Free(WifiStatusData *statusData) {
    Heap_Free(statusData);
}
