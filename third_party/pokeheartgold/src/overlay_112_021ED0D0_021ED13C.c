#include "global.h"

#include "sys_task.h"
#include "sys_task_api.h"
#include "overlay_112_pokewalker_app.h"

void ov112_021ED13C(SysTask *param_1, void *param);

void ov112_021ED13C(SysTask *param_1, void *param) {
    Ov112PokewalkerApp *param_2 = param;
    param_2->unk_1F2D6 = param_2->unk_1F2D6 + 2;
    if ((0x1E + 1) <= param_2->unk_1F2D6) {
        param_2->unk_1F2D6 = 0x1f;
    }
    G2_SetBlendAlpha(0, 8, (u32)param_2->unk_1F2D6, 0x1f - ((u32)param_2->unk_1F2D6));
    if (param_2->unk_1F2D6 == 0x1f) {
        SysTask_Destroy(param_1);
    }
    return;
}
