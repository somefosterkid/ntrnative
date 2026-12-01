#include "global.h"

typedef struct {
    VecFx32 v[8][24];
} UnkStruct_ov07_02231A70_Table;

extern UnkStruct_ov07_02231A70_Table ov07_0223687C;

void ov07_02231A70(u32 param_1, VecFx32 *param_2, u32 param_3, s32 param_4, s32 param_5);

void ov07_02231A70(u32 param_1, VecFx32 *param_2, u32 param_3, s32 param_4, s32 param_5) {
    UnkStruct_ov07_02231A70_Table tbl = ov07_0223687C;
    VecFx32 *row = tbl.v[param_1];
    fx32 a, b, c;
    param_4 += param_5 * 2;
    c = row[param_4].z;
    b = row[param_4].y;
    a = row[param_4].x;
    param_2->x = a;
    param_2->y = b;
    param_2->z = c;
}
