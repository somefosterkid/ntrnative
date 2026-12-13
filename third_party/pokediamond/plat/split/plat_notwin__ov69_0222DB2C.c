/* ov69_0222DB2C: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c+ccfix), matched to the D/P asm by tools/dp/dpmatch.py */
#include "nitro/gx/g3x.h"
#include "nnsys/g3d/gecom.h"
#include "render_oam.h"
#include "sprite.h"
#include "sys_task_manager.h"

#include "../notwin/ov69_0222DB14.h"

s32 ov69_0222F11C(s32);
s32 ov69_0222F63C(s32);

void ov69_0222DB2C(SysTask *task, UnkStruct_ov69_0222DB2C *data) {
    u32 sp4;
    u32 sp0;

    if (!(0x08000000 & *(s32 *)0x04000600)) {
        G3X_Reset();
        NNS_G3dGeBufferOP_N(0x11U, NULL, 0U);
        ov69_0222F11C(data->unk_1B38);
        sp4 = 1;
        NNS_G3dGeBufferOP_N(0x12U, &sp4, 1U);
        NNS_G3dGeBufferOP_N(0x11U, NULL, 0U);
        ov69_0222F63C(data->unk_1B3C);
        sp0 = 1;
        NNS_G3dGeBufferOP_N(0x12U, &sp0, 1U);
        *(s32 *)0x04000540 = 1;
        SpriteList_Update(data->unk_24);
        RenderOam_Transfer();
    }
}
