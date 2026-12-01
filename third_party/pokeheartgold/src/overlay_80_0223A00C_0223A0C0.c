#include "global.h"
struct FrontierBrainEncounterEffect;

#include "filesystem.h"
#include "heap.h"
#include "sys_task_api.h"
#include "systask_environment.h"
#include "bg_window.h"
#include "overlay_80_0223A00C.h"
#include "palette.h"
#include "sprite_system.h"
#include "sys_task.h"
#include "overlay_93_unk_struct_ov117_02261280_t.h"
#include "overlay_80_frontier_brain_encounter.h"

void ov80_0223A0C0(struct FrontierBrainEncounterEffect *arg0, SysTask *arg1);

struct FrontierBrainEncounterEffectAnimations;
struct UnkStruct_02012744_t;

void ov80_0223A0C0(FrontierBrainEncounterEffect *arg0, SysTask *task) {
    SysTask_Destroy(arg0->bannerPaletteTask);
    SysTask_Destroy(arg0->vBlankCallback);
    NARC_Delete(arg0->narc);
    Heap_FreeExplicit(HEAP_ID_101, *((void * *)&arg0->anims));
    DestroySysTaskAndEnvironment(task);
}

void ov80_0223A0EC(SysTask *task, void *data) {
    FrontierBrainEncounterEffect *encEffect = data;

    G2_SetWnd0Position(encEffect->bannerAnim.left0, encEffect->bannerAnim.top0, encEffect->bannerAnim.right0, encEffect->bannerAnim.bottom0);
    G2_SetWnd1Position(encEffect->bannerAnim.left1, encEffect->bannerAnim.top1, encEffect->bannerAnim.right1, encEffect->bannerAnim.bottom1);
}
