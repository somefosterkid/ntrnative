#include <nitro.h>

#include "billboard.h"
#include "map_object.h"
#include "sys_task.h"
#include "notwin/ov06_0223A7DC.h"

#include "assert.h"

void ov06_0223A7DC(UnkStruct_ov06_0223A7DC *param0);

void ov06_0223ACD8(UnkStruct_ov06_0223ACD8 *param0, u32 param1);

void ov06_0223A868(UnkStruct_ov06_0223A7DC *param0)
{
    BOOL done;

    if (param0->state == 0 || param0->state == 4 || param0->state == 5) {
        return;
    }

    done = ov06_0223AAB0(&param0->unk_40);

    if (param0->state == 1 && param0->unk_116 == 1) {
        param0->state = 2;
    }

    if (done == TRUE) {
        ov06_0223A800(param0);
    }
}

void ov06_0223A944(SysTask *task, void *data);

Billboard *ov06_0223AEE8(UnkStruct_ov06_0223ADD4 *param0);
void ov06_0223AEF8(Billboard *billboard, fx32 scaleX);

void ov06_0223ADD4(UnkStruct_ov06_0223ADD4 *param0);
