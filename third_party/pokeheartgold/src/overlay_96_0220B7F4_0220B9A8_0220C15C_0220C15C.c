#include "global.h"

#include "error_handling.h"
#include "sprite_system.h"
#include "sys_task_api.h"
#include "overlay_96_sprite_res_man.h"
#include "overlay_96_unk_struct_ov96_0220_be28.h"

void ov96_0220C15C(SysTask *arg0, void *param);

void ov96_0220C15C(SysTask *arg0, void *param) {
    UnkStruct_ov96_0220BE28 *w = param;
    s16 sp0[4];
    ManagedSprite *s;
    s32 d;
    s16 v;
    s32 x;

    switch (w->state) {
    case 0:
        s = w->sprites[4];
        ManagedSprite_ResetSpriteAnimCtrlState(s);
        ManagedSprite_SetDrawFlag(s, 1);
        w->state++;
        break;
    case 1:
        w->cnt++;
        if (w->cnt >= 2) {
            s = w->sprites[5];
            ov96_021EAB38(w->elems[w->cur], 0);
            ManagedSprite_SetAnim(s, 0x1B);
            ManagedSprite_SetAnimateFlag(s, 0);
            ManagedSprite_SetDrawFlag(s, 1);
            w->cnt = 0;
            w->state++;
        }
        break;
    case 2:
        ManagedSprite_GetPositionXY(w->sprites[5], &sp0[3], &sp0[2]);
        d = -0x40 - sp0[2];
        x = (s32)((d + ((u32)(d >> 1) >> 30)) << 14) >> 16;
        if (sp0[2] <= -0x40 || x == 0) {
            w->state++;
            break;
        }
        ManagedSprite_SetPositionXYWithSubscreenOffset(w->sprites[5], sp0[3], sp0[2] + x, FX32_CONST(256));
        break;
    case 3:
        w->cnt++;
        if (w->cnt >= 4) {
            w->cnt = 0;
            w->state++;
        }
        break;
    case 4:
        ManagedSprite_GetPositionXY(w->sprites[5], &sp0[1], &sp0[0]);
        d = -0x18 - sp0[0];
        if (d < 0) {
            d = -d;
        }
        v = d;
        if (v != 0) {
            v = v / 2;
        }
        sp0[0] += v + 2;
        if (sp0[0] >= 0x30) {
            sp0[1] = w->b * 64 + 0x48;
            sp0[0] = 0x30;
            ManagedSprite_SetPositionXY(w->sprites[5], sp0[1], 0x30);
            ManagedSprite_SetAnimateFlag(w->sprites[5], 1);
            ManagedSprite_ResetSpriteAnimCtrlState(w->sprites[4]);
            w->state++;
            break;
        }
        ManagedSprite_SetPositionXYWithSubscreenOffset(w->sprites[5], sp0[1], sp0[0], FX32_CONST(256));
        break;
    case 5:
        w->cnt++;
        if (w->cnt >= 2) {
            ManagedSprite_SetDrawFlag(w->sprites[5], 0);
            ov96_021EAB38(w->elems[w->target], 1);
            ov96_021EAB74(w->elems[w->target], 0);
            w->cur = w->target;
            w->cnt = 0;
            w->state++;
        }
        break;
    case 6:
        w->task = NULL;
        w->busy = 0;
        SysTask_Destroy(arg0);
        break;
    default:
        GF_AssertFail();
        break;
    }
}
