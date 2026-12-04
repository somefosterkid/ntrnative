#include "global.h"

#include "constants/heap.h"

#include "struct_defs/resdat_narc_structs.h"

#include "bg_window.h"
#include "filesystem.h"
#include "gf_3d_loader.h"
#include "obj_char_transfer.h"
#include "palette.h"
#include "sprite.h"
#include "sprite_system.h"
#include "sys_task.h"
#include "unk_02009D48.h"
#include "unk_0200A090.h"
#include "overlay_93_unk_struct_ov117_02261280_t.h"
#include "linear_interpolation_task.h"
#include "overlay_80_frontier_brain_encounter.h"

struct TextOBJ;

struct UnkStruct_02012744_t;

enum AffineOverwriteMode {
    AFFINE_OVERWRITE_MODE_NONE = 0,
    AFFINE_OVERWRITE_MODE_NORMAL,
    AFFINE_OVERWRITE_MODE_DOUBLE,
};

void ov80_0223A8C4(LinearInterpolationTaskFX32 *task, fx32 startValue, fx32 endValue, int numSteps);

extern const ManagedSpriteTemplate ov80_0223DB64;

void ov80_0223A78C(FrontierBrainEncounterEffect *encEffect, FrontierBrainVsSpriteAnimation *vsSpriteAnimation, fx32 x, fx32 y, enum HeapID heapID);

void ov80_0223A78C(FrontierBrainEncounterEffect *encEffect, FrontierBrainVsSpriteAnimation *vsSpriteAnimation, fx32 x, fx32 y, enum HeapID heapID) {
    ManagedSpriteTemplate vsTemplate = ov80_0223DB64;

    vsTemplate.x = x >> FX32_SHIFT;
    vsTemplate.y = y >> FX32_SHIFT;

    vsSpriteAnimation->taskStartDelay = 0;
    vsSpriteAnimation->tasksStarted = 0;

    for (int i = 0; i < 4; i++) {
        vsSpriteAnimation->vsSprites[i] = SpriteSystem_NewSprite(encEffect->spriteSys, encEffect->spriteMan, &vsTemplate);
        ManagedSprite_SetDrawFlag(vsSpriteAnimation->vsSprites[i], FALSE);

        if (i != 3) {
            Sprite_SetAffineOverwriteMode(vsSpriteAnimation->vsSprites[i]->sprite, AFFINE_OVERWRITE_MODE_DOUBLE);
            Sprite_SetAnimCtrlSeq(vsSpriteAnimation->vsSprites[i]->sprite, 1);
            ov80_0223A8C4(&vsSpriteAnimation->tasks[i], FX32_CONST(2), FX32_CONST(1), 6);
        } else {
            ov80_0223A8C4(&vsSpriteAnimation->tasks[i], FX32_CONST(1), FX32_CONST(1), 6);
        }
    }
}
