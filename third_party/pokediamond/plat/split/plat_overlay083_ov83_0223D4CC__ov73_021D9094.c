#include "overlay083/ov83_0223D4CC.h"

#include <nitro.h>
#include <string.h>

#include "struct_defs/comm_cmd_table.h"

#include "nintendo_wfc/main.h"

#include "comm_manager.h"
#include "communication_system.h"
#include "heap.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "unk_02032798.h"

typedef struct {
    BOOL unk_00;
    int unk_04;
    u8 unk_08[38];
    int unk_30;
} UnkStruct_ov83_0223D5CC;

typedef struct {
    UnkStruct_ov83_0223D5CC unk_00[8];
    const CommCmdTable *unk_190;
    int unk_194;
    void *unk_198;
    SysTask *unk_19C;
} UnkStruct_ov83_0223D584;

typedef struct UnkStruct_ov83_0223D4CC_t {
    int unk_00;
    void *unk_04;
} UnkStruct_ov83_0223D4CC;

UnkStruct_ov83_0223D584 *ov83_0223D584(const CommCmdTable *param0, int param1, void *param2, enum HeapID heapID);
void ov83_0223D5CC(SysTask *param0, void *param1);
void ov83_0223D620(UnkStruct_ov83_0223D584 *param0);
BOOL ov83_0223D638(UnkStruct_ov83_0223D584 *param0, int param1, const void *param2, int param3);

UnkStruct_ov83_0223D4CC *ov83_0223D4CC(const CommCmdTable *param0, int param1, void *param2, int param3, enum HeapID heapID)
{
    UnkStruct_ov83_0223D4CC *v0 = Heap_Alloc(heapID, sizeof(UnkStruct_ov83_0223D4CC));
    v0->unk_00 = param3;
    v0->unk_04 = NULL;

    if (param3 == 1) {
        CommCmd_Init(param0, param1, param2);
    } else {
        v0->unk_04 = ov83_0223D584(param0, param1, param2, heapID);
    }

    return v0;
}

BOOL ov83_0223D508(int param0, const void *param1, int param2, UnkStruct_ov83_0223D4CC *param3);

void ov83_0223D558(UnkStruct_ov83_0223D4CC *param0);

int ov83_0223D570(UnkStruct_ov83_0223D4CC *param0);

UnkStruct_ov83_0223D584 *ov83_0223D584(const CommCmdTable *param0, int param1, void *param2, enum HeapID heapID);

void ov83_0223D5CC(SysTask *param0, void *param1);

void ov83_0223D620(UnkStruct_ov83_0223D584 *param0);

BOOL ov83_0223D638(UnkStruct_ov83_0223D584 *param0, int param1, const void *param2, int param3);
