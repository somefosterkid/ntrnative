#include "global.h"

#include "constants/heap.h"

#include "heap.h"
#include "sys_task.h"
#include "sys_task_api.h"
#include "screen_fade_fx.h"
#include "screen_fade_internal.h"

BOOL sub_02012F54(CircleWipe *effect) {
    effect->unk_2C++;
    if (effect->unk_2C >= effect->unk_28) {
        effect->unk_2C = 0;
        if (effect->unk_24 - 1 > 0) {
            effect->unk_1C += effect->unk_20;
            effect->unk_24--;
            while (effect->unk_1C >= 0x0000FFFF) {
                effect->unk_1C -= 0x0000FFFF;
            }
            while (effect->unk_1C < 0) {
                effect->unk_1C += 0x0000FFFF;
            }
            if (effect->unk_1C >= 0x00007FFF && effect->unk_1C < effect->unk_18 && effect->unk_40 == 1) {
                sub_02010FEC(effect->unk_44, effect->windowID, effect->screen, effect->unk_34);
                effect->unk_40 = 0;
            }
            sub_020131AC(effect);
            SysTask_CreateOnVWaitQueue(sub_02010F00, &effect->unk_00, 0x3FF);
        } else {
            sub_0200FFB4(effect->unk_48, effect->unk_00.screen, effect->heapID);
            return TRUE;
        }
    }
    return FALSE;
}
