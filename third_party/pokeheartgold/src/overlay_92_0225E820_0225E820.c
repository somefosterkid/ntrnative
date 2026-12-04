#include "global.h"

#include "constants/heap.h"

#include "bg_window.h"
#include "camera.h"
#include "filesystem.h"
#include "palette.h"
#include "sprite.h"
#include "sprite_system.h"
#include "sys_task.h"
#include "overlay_92_unk_struct_ov116_02262d08.h"
#include "overlay_92_unk_struct_ov116_02265d84.h"
#include "field/overlay_01_021FB878.h"
#include "overlay_92_unk_struct_ov116_022649e4.h"
#include "overlay_92_unk_struct_ov116_02262a8c.h"

typedef struct G3DPipelineBuffers G3DPipelineBuffers;

struct G3DPipelineBuffers {
    enum HeapID heapID;
    void *paletteBuffer;
    void *textureBuffer;
};

enum RotationAxis {
    ROTATION_AXIS_X = 0,
    ROTATION_AXIS_Y,
    ROTATION_AXIS_Z,
    ROTATION_AXIS_COUNT
};

s32 ov92_0225DDD8(ManagedSpriteTemplate *, s16, s16, s32, s32, s32);

void ov92_0225E820(UnkStruct_ov116_02262A8C *param0);

void ov92_0225E820(UnkStruct_ov116_02262A8C *param0) {
    ManagedSpriteTemplate spC;
    int i;
    ManagedSpriteTemplate *template = &spC;
    SpriteSystem *spriteSystem = param0->unk_14->unk_08;
    SpriteManager *spriteManager = param0->unk_14->unk_0C;

    for (i = 0; i < 2; i++) {
        ov92_0225DDD8(template, 0, 0, 1, 4, 0x232A);
        spC.bgPriority = 2;
        spC.drawPriority = 0x14;
        param0->unk_D0[i] = SpriteSystem_NewSprite(spriteSystem, spriteManager, template);
        ManagedSprite_SetAnim(param0->unk_D0[i], 0);
        ManagedSprite_TickFrame(param0->unk_D0[i]);
        ManagedSprite_SetPaletteOverrideOffset(param0->unk_D0[i], 4U);
        ManagedSprite_SetOamMode(param0->unk_D0[i], GX_OAM_MODE_XLU);
        ManagedSprite_SetDrawFlag(param0->unk_D0[i], 0);
        ov92_0225DDD8(template, 0, 0, 2, 0, 0x2328);
        spC.bgPriority = 2;
        spC.drawPriority = 0x14;
        param0->unk_C8[i] = SpriteSystem_NewSprite(spriteSystem, spriteManager, template);
        ManagedSprite_SetAnim(param0->unk_C8[i], 6);
        ManagedSprite_TickFrame(param0->unk_C8[i]);
        ManagedSprite_SetPaletteOverrideOffset(param0->unk_C8[i], 0U);
        ManagedSprite_SetOamMode(param0->unk_C8[i], GX_OAM_MODE_XLU);
        ManagedSprite_SetDrawFlag(param0->unk_C8[i], 0);
    }
}
