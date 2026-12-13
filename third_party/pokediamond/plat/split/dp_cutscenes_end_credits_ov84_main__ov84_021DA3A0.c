#include "../notwin/ov84_end_credits.h"
#include "../notwin/ov84_021D821C.h"

#include "bg_window.h"
#include "sys_task_manager.h"

void ov84_021D81D4(void *arg0);
void ov84_021D821C(UnkStruct_ov84_021D821C *arg0);
void sub_0201FFC8(void *arg0);
void ov84_021DA5D8(void *arg0);
void ov84_021DA3D8(SysTask *task, void *param);

void ov84_021DA31C(DpEndCreditsPetalScene *scene);

void ov84_021DA3A0(DpEndCreditsPetalScene *scene)
{
    DpEndCreditsPetalAnim *anim = &scene->anim;

    anim->unk_00 = 0;
    anim->unk_04 = 0;
    anim->unk_08 = 0;
    anim->unk_74 = 0;
    anim->scene = scene;
    anim->task = SysTask_ExecuteOnVBlank(ov84_021DA3D8, anim, 0);
}
