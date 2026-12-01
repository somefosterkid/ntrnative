#include "global.h"

#include "overlay_96_obstacle_shape.h"

u32 ov96_021FF574(VecFx32 *param_1, Ov96ObstacleShape *param_2);

u32 ov96_021FF574(VecFx32 *param_1, Ov96ObstacleShape *param_2) {
    s32 iVar1;
    s32 *new_var2;
    s32 new_var;
    s32 iVar2;
    s32 new_var3;
    new_var = param_1->x;
    new_var2 = &param_2->pt[0].x;
    new_var3 = param_1->y;
    iVar1 = (*new_var2) * 0x1000;
    iVar2 = param_2->pt[0].y * 0x1000;
    if ((((iVar1 < param_1->x) && (new_var < (iVar1 + 0x40000))) && (iVar2 < new_var3)) && (new_var3 < (iVar2 + 0x40000))) {
        return 1;
    }
    return 0;
}
