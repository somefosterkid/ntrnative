/* ov84_021DA3D8: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "../notwin/ov84_end_credits.h"
#include "nitro/fx/fx.h"
#include "nitro/fx/fx_const.h"
#include "nitro/fx/fx_vec.h"
#include "sprite.h"
#include "sys_task.h"
#include "sys_task_manager.h"

void ov84_021DA3D8(SysTask *task, void *data)
{
    DpEndCreditsPetalAnim *anim = data;
    DpEndCreditsPetalScene *scene = anim->scene;
    VecFx32 dir;
    fx32 x, y;

    switch (anim->unk_00) {
    case 0:
        x = ov84_021DAD84[anim->unk_04].startX << FX32_SHIFT;
        y = ov84_021DAD84[anim->unk_04].startY << FX32_SHIFT;
        anim->pos.x = x;
        anim->pos.y = y;
        anim->pos.z = 0;
        anim->counter = ov84_021DAD84[anim->unk_04].frames;
        anim->wait = ov84_021DAD84[anim->unk_04].wait;
        anim->velocity.x = ((ov84_021DAD84[anim->unk_04].endX << FX32_SHIFT) - x) / anim->counter;
        anim->velocity.y = ((ov84_021DAD84[anim->unk_04].endY << FX32_SHIFT) - y) / anim->counter;
        anim->velocity.z = 0;
        Sprite_SetPosition(scene->unk_14, &anim->pos);
        Sprite_SetDrawFlag(scene->unk_14, TRUE);
        Sprite_SetAnim(scene->unk_14, 1);
        VEC_Normalize(&anim->velocity, &dir);
        VEC_MultAdd(-40 * FX32_ONE, &dir, &anim->pos, &anim->pos2);
        Sprite_SetPosition(scene->unk_18, &anim->pos2);
        Sprite_SetDrawFlag(scene->unk_18, TRUE);
        anim->unk_74 = 0;
        anim->unk_00++;
        break;
    case 1:
        if (anim->counter != 0) {
            VEC_Add(&anim->pos, &anim->velocity, &anim->pos);
            VEC_Add(&anim->pos2, &anim->velocity, &anim->pos2);
            Sprite_SetPosition(scene->unk_14, &anim->pos);
            Sprite_SetPosition(scene->unk_18, &anim->pos2);
            anim->counter--;
            break;
        }

        anim->counter = 20;
        Sprite_SetDrawFlag(scene->unk_14, FALSE);
        anim->unk_00++;
    case 2:
        if (anim->counter != 0) {
            VEC_Add(&anim->pos2, &anim->velocity, &anim->pos2);
            Sprite_SetPosition(scene->unk_18, &anim->pos2);
            anim->counter--;
            break;
        }

        Sprite_SetDrawFlag(scene->unk_18, FALSE);
        anim->unk_00++;
        break;
    case 3:
        if (anim->wait != 0) {
            anim->wait--;
            break;
        }

        anim->unk_04++;

        if (anim->unk_04 < 4) {
            anim->unk_00 = 0;
        } else {
            SysTask_Done(task);
            anim->task = NULL;
        }
        break;
    }
}
