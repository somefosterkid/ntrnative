#include "global.h"
#include "bg_window.h"
#include "sys_task.h"
#include "overlay_102_unk_struct_ov20_021d4210.h"

// The DS build compiled this against a u8 op parameter: the op is narrowed to a byte at the call.
#if defined(SDK_PORT) || defined(NONMATCHING)
#define BG_OP(op) (op)
#else
#define BG_OP(op) ((enum BgPosAdjustOp)(u8)(op))
#endif

void ov102_021EC338(SysTask *param0, void *param1);

void ov102_021EC338(SysTask *param0, void *param1) {
    UnkStruct_ov20_021D4E8C *v0 = param1;

    if (v0->unk_18) {
        v0->unk_0C += v0->unk_14;
        BgSetPosTextAndCommit(v0->unk_00, v0->unk_04, BG_OP(v0->unk_08), (v0->unk_0C >> 12));
        v0->unk_18--;
    } else {
        BgSetPosTextAndCommit(v0->unk_00, v0->unk_04, BG_OP(v0->unk_08), v0->unk_10);
    }
}
