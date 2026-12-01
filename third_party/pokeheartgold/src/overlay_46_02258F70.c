#include "global.h"
#include "sys_task.h"

struct SysTask;
struct SysTaskQueue;
enum TaskState {
    TASK_STATE_ACTIVE = 0,
    TASK_STATE_INACTIVE,
};
void ov46_022592E0(void *cursor);

void ov46_02258F70(void *cursor);

void ov46_02258F70(void *cursor) {
    ov46_022592E0(cursor);
}
