#include "global.h"

#include "heap.h"
#include "math_util.h"
#include "sprite_system.h"
#include "sys_task_api.h"
#include "unk_02005D10.h"
#include "overlay_85_ov109_021D0F70.h"

void ov85_021E7D78(UnkStruct_ov109_021D0F70 *param0);

BOOL ov85_021E7DA8(UnkStruct_ov109_021D0F70 *param0);

void ov85_021E8008(UnkStruct_ov109_021D0F70 *param0, UnkStruct_ov109_021D34A8 *param1);

void ov85_021E8008(UnkStruct_ov109_021D0F70 *param0, UnkStruct_ov109_021D34A8 *param1) {
    UnkStruct_ov109_021D2AE4 *v0 = &param0->unk_D4;

    switch (param1->unk_00) {
    case 0:
        break;
    case 1:
        param1->unk_10 = 0x4000;
        param1->unk_0C = 0;
        param1->unk_00++;
    case 2:
        v0->unk_30.y -= 0x1000;

        if (v0->unk_30.y <= -0x8000) {
            param1->unk_00++;
        }
        break;
    case 3:
        v0->unk_30.y += 0x2000;

        if (v0->unk_30.y >= 0) {
            v0->unk_30.y = 0;
            ov85_021E7D78(param0);
            param1->unk_04 = 1;
            param1->unk_00++;
            PlaySE(0x656);
        }
        break;
    case 4:
        v0->unk_24.y = param1->unk_10;
        param1->unk_10 = -param1->unk_10;
        param1->unk_0C++;

        if ((param1->unk_0C & 0x3) == 0) {
            if (param1->unk_10 <= 0x1000) {
                v0->unk_24.y = 0;
                param1->unk_00++;
            } else {
                param1->unk_10 >>= 1;
            }
        }
        break;
    case 5:
        if (ov85_021E7DA8(param0) == 0) {
            param1->unk_08 = 0;
            param1->unk_04 = 0;
            param1->unk_00 = 0;
            PlaySE(0x630);
        }
        break;
    }
}
