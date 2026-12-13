/* sub_0206C5DC: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "battle/battle_system.h"
#include "heap.h"
#include "nitro/rtc/common/type.h"
#include "struct_defs/battle_system.h"
#include "sys_task_manager.h"

#include "../notwin/sub_0206C5DC.h"

void ov11_022567E0(BattleSystem *battleSys, u8 *msg);
void SysTask_Destroy(SysTask *task);

void sub_0206C5DC(SysTask *task, void *taskParam)
{
    UnkStruct_sub_0206C5DC *env = taskParam;
    u8 *msg = BattleSystem_GetClientMessage(env->battleSys);
    u16 *a = BattleSystem_GetServerWriteIndex(env->battleSys);
    u16 *b = BattleSystem_GetServerEndIndex(env->battleSys);
    u16 *c = BattleSystem_GetClientReadIndex(env->battleSys);

    switch (env->unk_04) {
    case 0:
        if (*a == *b) {
            break;
        }
        if (*a == *c) {
            *a = 0;
            *c = 0;
        }
        ov11_022567E0(env->battleSys, msg + *a);
        *a += (msg[*a + 2] | (msg[*a + 3] << 8)) + 4;
        break;
    case 0xFF:
    default:
        Heap_Free(env);
        SysTask_Destroy(task);
        break;
    }
}
