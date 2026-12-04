#include "global.h"

#include "frontier/frontier_script_manager.h"

#include "frontier_launch.h"
#include "frontier_graphics.h"

#include "frontier/frontier_script_context.h"
#include "frontier/overlay_80_0222BDF4.h"

#include "error_handling.h"
#include "sys_task.h"
#include "sys_task_api.h"

void ov80_0222F53C(SysTask *task, void *data);


s32 FrtCmd_078(FrontierScriptContext *ctx);

#if defined(SDK_PORT) || defined(NONMATCHING)
s32 FrtCmd_078(FrontierScriptContext *ctx) {
    FrontierScriptContext *new_var2;
    FrontierGraphics *v0;
    void (*new_var)(SysTask *task, void *data);
    FrontierGraphics *new_var3;
    v0 = sub_0209680C(ctx->frontierSystem->frontier);
    new_var2 = ctx;
    new_var3 = v0;
    if (new_var3->unk_B0.unk_00 != 0L) {
        GF_AssertFail();
        SysTask_Destroy(new_var3->unk_B0.unk_00);
    }
    MI_CpuFill8(&v0->unk_B0, 0U, sizeof(UnkStruct_ov104_022331E8));
    v0->unk_B0.unk_04 = (s8)FrontierScript_ReadVar(new_var2);
    v0->unk_B0.unk_05 = (s8)FrontierScript_ReadVar(new_var2);
    v0->unk_B0.unk_06 = (s8)FrontierScript_ReadVar(ctx);
    v0->unk_B0.unk_07 = (s8)FrontierScript_ReadVar(new_var2);
    v0->unk_B0.unk_08 = (s16)FrontierScript_ReadVar(ctx);
    v0->unk_B0.unk_0A = (s8)FrontierScript_ReadVar(new_var2);
    new_var = ov80_0222F53C;
    new_var3->unk_B0.unk_00 = SysTask_CreateOnMainQueue(new_var, &v0->unk_B0, 0x12CU);
    return 0;
}
#else
s32 FrtCmd_078(FrontierScriptContext *ctx) {
    FrontierScriptContext *new_var2;
    void *v0;
    u8 *new_var3;
    void (*new_var)(SysTask *task, void *data);
    void *v1;
    v0 = sub_0209680C(ctx->frontierSystem->frontier);
    new_var2 = ctx;
    new_var3 = ((u8 *)v0) + 0xB0;
    v1 = v0 + 0xB0;
    if ((*((SysTask **)new_var3)) != 0L) {
        GF_AssertFail();
        SysTask_Destroy(*((SysTask **)new_var3));
    }
    MI_CpuFill8(v1, 0U, 0xCU);
    *((s8 *)(((u8 *)v1) + 4)) = (s8)FrontierScript_ReadVar(new_var2);
    *((s8 *)(((u8 *)v1) + 5)) = (s8)FrontierScript_ReadVar(new_var2);
    *((s8 *)(((u8 *)v1) + 6)) = (s8)FrontierScript_ReadVar(ctx);
    *((s8 *)(((u8 *)v1) + 7)) = (s8)FrontierScript_ReadVar(new_var2);
    *((s16 *)(((u8 *)v1) + 8)) = (s16)FrontierScript_ReadVar(ctx);
    *((s8 *)(((u8 *)v1) + 0xA)) = (s8)FrontierScript_ReadVar(new_var2);
    new_var = ov80_0222F53C;
    *((SysTask **)new_var3) = SysTask_CreateOnMainQueue(new_var, v1, 0x12CU);
    return 0;
}
#endif
