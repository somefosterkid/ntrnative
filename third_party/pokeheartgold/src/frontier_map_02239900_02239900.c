#include "global.h"
#include "overlay_80_unk_struct_ov104_0223_c634.h"

#include "error_handling.h"
#include "overlay_42.h"
#include "sys_task.h"
#include "overlay_45_unk_struct_ov66_02234798.h"

struct UnkStruct_ov63_0222BEC0_t;

void ov80_02239900(UnkStruct_ov104_0223C634 *param0, UnkStruct_ov104_0223D570 *param1);

void ov80_02239900(UnkStruct_ov104_0223C634 *param0, UnkStruct_ov104_0223D570 *param1) {
    *param1 = param0->unk_08;
}

struct BattleFrontier;

typedef struct BattleFrontier BattleFrontier;


void ov80_02239914(BattleFrontier *param0, int param1, UnkStruct_ov63_0222BEC0 *param2, UnkStruct_ov42_0222903C *param3, const UnkStruct_ov104_0223D570 *param4);

void ov80_02239914(BattleFrontier *param0, int param1, UnkStruct_ov63_0222BEC0 *param2, UnkStruct_ov42_0222903C *param3, const UnkStruct_ov104_0223D570 *param4) {
    UnkStruct_ov104_0223C634 *v0 = sub_0209686C(param0, param1);

    v0->unk_00 = param2;
    v0->sprite = param3;
    v0->unk_08 = *param4;
}

UnkStruct_ov104_0223C634 *sub_02096868(BattleFrontier *frontier);

UnkStruct_ov104_0223C634 *ov80_02239938(BattleFrontier *param0, int param1);

UnkStruct_ov104_0223C634 *ov80_02239938(BattleFrontier *param0, int param1) {
    int v0;
    UnkStruct_ov104_0223C634 *v1 = sub_02096868(param0);

    for (v0 = 0; v0 < 32; v0++) {
        if ((v1->unk_00 != NULL) && (v1->unk_08.unk_04 == param1)) {
            return v1;
        }

        v1++;
    }

    GF_ASSERT(FALSE);
    return NULL;
}
