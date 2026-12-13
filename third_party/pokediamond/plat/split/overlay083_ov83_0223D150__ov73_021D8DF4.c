#include "overlay083/ov83_0223D150.h"

#include <nitro.h>
#include <string.h>

#include "overlay083/ov83_0223B5A0.h"
#include "overlay083/ov83_0223D144.h"
#include "overlay083/ov83_0223D4CC.h"
#include "overlay083/ov83_0223F7F4.h"
#include "overlay083/struct_ov83_0223B784.h"
#include "overlay083/struct_ov83_0223D2E8.h"
#include "overlay083/struct_ov83_0223DB4C.h"
#include "overlay083/struct_ov83_0223DB4C_sub1.h"
#include "overlay083/struct_ov83_0223F88C.h"
#include "overlay083/struct_ov83_0223FCE8.h"
#include "overlay083/struct_ov83_022401AC.h"

#include "communication_information.h"
#include "communication_system.h"
#include "trainer_info.h"

void ov83_0223D150(UnkStruct_ov83_0223B784 *param0, TrainerInfo *param1);

void ov83_0223D1EC(UnkStruct_ov83_0223B784 *param0);

void ov73_021D8DF4(UnkStruct_ov83_0223B784 *param0, TrainerInfo *param1)
{
    int v0;
    int v1;

    if (param0->unk_1490 == 1) {
        param0->unk_1488 = CommSys_ConnectedCount();
    } else {
        param0->unk_1488 = 1;
    }

    param0->unk_148C = ov83_0223D4CC(ov83_0223D144(), ov83_0223D14C(), param0, param0->unk_1490, param0->heapID);
    memset(param0->unk_1494.unk_130, 4, sizeof(u8) * 4);

    if (param0->unk_1490 == 1) {
        v0 = 0;

        for (v1 = 0; v1 < 4; v1++) {
            param0->unk_1494.unk_134[v1] = CommInfo_TrainerInfo(v1);

            if (param0->unk_1494.unk_134[v1] != NULL) {
                param0->unk_1494.unk_130[v0] = v1;
                v0++;
            }
        }
    } else {
        param0->unk_1494.unk_130[0] = 0;
        param0->unk_1494.unk_134[0] = param1;
    }
}

void ov73_021D8E90(UnkStruct_ov83_0223B784 *param0)
{
    ov83_0223D558(param0->unk_148C);
    param0->unk_148C = NULL;
}
