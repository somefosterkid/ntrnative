
#include "nitro/fx/fx.h"
#include <nitro.h>
#include <string.h>

#include "constants/battle.h"
#include "constants/graphics.h"
#include "constants/heap.h"

#include "field/field_system.h"
#include "field/field_system_sub2_t.h"
#include "overlay005/encounter_effect_core.h"
#include "overlay005/fieldmap.h"
#include "overlay005/hblank_system.h"
#include "overlay005/linear_interpolation_task_fx32.h"
#include "overlay005/linear_interpolation_task_s32.h"
#include "overlay005/quadratic_interpolation_task_fx32.h"
#include "overlay005/struct_ov5_021DDF24.h"
#include "overlay005/struct_ov5_021DE47C.h"
#include "overlay005/struct_ov5_021DE5A4.h"

#include "bg_window.h"
#include "camera.h"
#include "enc_effects.h"
#include "field_battle_data_transfer.h"
#include "graphics.h"
#include "gx_layers.h"
#include "heap.h"
#include "narc.h"
#include "palette.h"
#include "particle_system.h"
#include "pokemon.h"
#include "sprite.h"
#include "sprite_resource.h"
#include "sprite_transfer.h"
#include "sprite_util.h"
#include "sys_task.h"
#include "sys_task_extensions.h"
#include "sys_task_manager.h"
#include "unk_02054884.h"

extern const SysTaskFunc sEncounterEffectTaskFuncs[];

typedef struct EncounterEffectDP {
    int state;
    BOOL effectComplete;
    int unk_08;
    void *param;
    FieldSystem *fieldSystem;
    BOOL *done;
    BOOL hBlankFlag;
    BOOL unk_1C;
} EncounterEffectDP;

/* Platinum EncounterEffect_Start; D/P symbol name kept */
void EncounterEffect_Start(int effect, FieldSystem *fieldSystem, BOOL *done)
{
    SysTask *effectTask = SysTask_StartAndAllocateParam(sEncounterEffectTaskFuncs[effect], sizeof(EncounterEffectDP), 5, HEAP_ID_FIELD1);
    EncounterEffectDP *encEffect = SysTask_GetParam(effectTask);
    encEffect->fieldSystem = fieldSystem;
    encEffect->done = done;

    if (encEffect->done != NULL) {
        *(encEffect->done) = FALSE;
    }

    encEffect->hBlankFlag = FALSE;
}
