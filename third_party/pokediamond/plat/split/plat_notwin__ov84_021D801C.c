/* ov84_021D801C: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "heap.h"
#include "spl_resource.h"
#include "sys_task.h"
#include "sys_task_manager.h"

#include "../notwin/overlay_84_thumb2.h"

extern const s32 ov84_021DA6B4[][2][4];
extern const s32 ov84_021DA6B8[][2][4];
extern const s32 ov84_021DA6BC[][2][4];
extern const s32 ov84_021DA6C0[][2][4];
void func_ov121_021dd9cc(int plane1, int plane2, int ev1, int ev2);
void func_ov121_021ddc30(int eva, int evb);
void func_ov121_021ddc44(int eva, int evb);
void ov84_021D8104(int plane1, int plane2, int ev1, int ev2);
void ov84_021D8150(SysTask *task, void *param);

UnkStruct_ov84_021D8150 *ov84_021D801C(struct DpEndCreditsApp *app, int arg1, int arg2, int arg3) {
    void (*var_r0)(int, int);
    UnkStruct_ov84_021D8150 *temp_r0;

    temp_r0 = Heap_Alloc(0x4B, sizeof(UnkStruct_ov84_021D8150));
    if (temp_r0 != NULL) {
        temp_r0->app = app;
        temp_r0->unk_24 = arg3;
        temp_r0->bgLayer0 = ov84_021DA6B4[arg1][arg2][0];
        temp_r0->bgLayer1 = ov84_021DA6B8[arg1][arg2][0];
        temp_r0->plane2 = ov84_021DA6BC[arg1][arg2][0];
        temp_r0->plane1 = ov84_021DA6C0[arg1][arg2][0];
        if (arg1 == 0) {
            temp_r0->blendFn = func_ov121_021dd9cc;
            var_r0 = func_ov121_021ddc30;
        } else {
            temp_r0->blendFn = ov84_021D8104;
            var_r0 = func_ov121_021ddc44;
        }
        temp_r0->evFn = var_r0;
        temp_r0->ev = 0;
        temp_r0->evSpeed = 0x10000 / arg3;
        temp_r0->state = 0;
        temp_r0->task = SysTask_ExecuteAfterVBlank(ov84_021D8150, temp_r0, 1);
    }
    return temp_r0;
}
