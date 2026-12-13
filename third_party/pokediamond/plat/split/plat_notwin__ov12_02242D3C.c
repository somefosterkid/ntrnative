#include <nitro.h>
#include "heap.h"
#include "math.h"
#include "sprite.h"
#include "sprite_system.h"
#include "sys_task.h"
#include "../notwin/ov12_02233A8C.h"
#include "../notwin/ov12_02242D3C.h"

u16 Contest_GetRNGNext(struct Contest *contest);

extern const SpriteTemplate ov12_02246668;
void ov12_02242DF8(SysTask *param0, void *param1);

void ov12_02242D3C(UnkStruct_ov12_02242D3C *param0)
{
    UnkStruct_ov12_02242D3C_1 *v1;
    s32 v2, v3;

    v1 = Heap_Alloc(HEAP_ID_24, sizeof(UnkStruct_ov12_02242D3C_1));
    MI_CpuClear8(v1, sizeof(UnkStruct_ov12_02242D3C_1));

    v1->unk_00 = param0;
    v1->unk_04 = SpriteSystem_NewSprite(param0->unk_10.unk_18, param0->unk_10.unk_1C, &ov12_02246668);

    v2 = (Contest_GetRNGNext(param0->unk_00) & 0xff) + 20;
    v3 = -16 + (Contest_GetRNGNext(param0->unk_00) % 64);

    v1->unk_08 = v2 * 0x100;
    v1->unk_0C = v3 * 0x100;

    ManagedSprite_SetPositionXY(v1->unk_04, v2, v3);

    v1->unk_14 = (Contest_GetRNGNext(param0->unk_00) % 0x100) + 0x30;
    v1->unk_18 = Contest_GetRNGNext(param0->unk_00) % 0x300;
    v1->unk_12 = (Contest_GetRNGNext(param0->unk_00) % 24) + 16;

    ManagedSprite_TickFrame(v1->unk_04);
    SysTask_Start(ov12_02242DF8, v1, ((50000 + 10) + 1));

    param0->unk_127E++;
}
