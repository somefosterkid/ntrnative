#include <nitro.h>
#include "heap.h"
#include "math.h"
#include "math_util.h"
#include "sprite.h"
#include "sprite_system.h"
#include "sys_task.h"
#include "../notwin/ov12_02233A8C.h"
#include "../notwin/ov12_02242D3C.h"

void SysTask_Destroy(void *task);

void ov12_02242DF8(SysTask *param0, void *param1)
{
    UnkStruct_ov12_02242D3C_1 *v0 = param1;

    if ((v0->unk_00->unk_127D == 1) || ((v0->unk_0C / 0x100) > (192 + 16)) || (((v0->unk_08 + v0->unk_10) / 0x100) < -16)) {
        v0->unk_00->unk_127E--;
        Sprite_DeleteAndFreeResources(v0->unk_04);
        Heap_Free(param1);
        SysTask_Destroy(param0);
        return;
    }

    v0->unk_1C += v0->unk_18;

    if (v0->unk_1C >= (360 << 8)) {
        v0->unk_1C -= 360 << 8;
    }

    v0->unk_10 = FX_Mul(CalcSineDegrees((u16)(v0->unk_1C / 0x100)), v0->unk_12 << FX32_SHIFT) / FX32_ONE;
    v0->unk_08 -= v0->unk_14;
    v0->unk_0C += 0x200;

    ManagedSprite_SetPositionXY(v0->unk_04, (v0->unk_08 / 0x100) + v0->unk_10, v0->unk_0C / 0x100);
    ManagedSprite_TickFrame(v0->unk_04);
}
