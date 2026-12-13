#include <nitro.h>
#include "heap.h"
#include "math.h"
#include "sprite.h"
#include "sprite_system.h"
#include "sys_task.h"
#include "../notwin/ov12_02233A8C.h"
#include "../notwin/ov12_02242D3C.h"

extern const SpriteTemplate ov12_022466D0;
extern const UnkStruct_ov12_02242D3C_2 ov12_02246624[4];

void ov12_02242EE0(UnkStruct_ov12_02242D3C *param0)
{
    SpriteSystem_LoadCharResObj(param0->unk_10.unk_18, param0->unk_10.unk_1C, 46, 84, TRUE, NNS_G2D_VRAM_TYPE_2DMAIN, 33006);
    SpriteSystem_LoadCellResObj(param0->unk_10.unk_18, param0->unk_10.unk_1C, 46, 83, TRUE, 33003);
    SpriteSystem_LoadAnimResObj(param0->unk_10.unk_18, param0->unk_10.unk_1C, 46, 82, TRUE, 33003);

    {
        int v0, v1;

        for (v0 = 0; v0 < 4; v0++) {
            param0->unk_10.unk_138[v0] = SpriteSystem_NewSprite(param0->unk_10.unk_18, param0->unk_10.unk_1C, &ov12_022466D0);
            ManagedSprite_TickFrame(param0->unk_10.unk_138[v0]);
            ManagedSprite_SetDrawFlag(param0->unk_10.unk_138[v0], 0);
        }

        for (v0 = 0; v0 < 4; v0++) {
            v1 = param0->unk_39C.unk_30[v0];
            ManagedSprite_SetPositionXY(param0->unk_10.unk_138[v1], ov12_02246624[v0].unk_00, ov12_02246624[v0].unk_02);
        }
    }
}
