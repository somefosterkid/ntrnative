#include "global.h"

#include "error_handling.h"
#include "overlay_45_unk_struct_ov66_02231d38.h"

typedef enum {
    UnkEnum_ov66_02231E54_00 = 0,
    UnkEnum_ov66_02231E54_01 = 1 << 0,
    UnkEnum_ov66_02231E54_02 = 1 << 1,
} UnkEnum_ov66_02231E54;

void ov45_0222DE3C(UnkStruct_ov66_02231D38 *param0, u32 param1, u32 param2, UnkEnum_ov66_02231E54 param3);

void ov45_0222DE3C(UnkStruct_ov66_02231D38 *param0, u32 param1, u32 param2, UnkEnum_ov66_02231E54 param3) {
    GF_ASSERT(param1 < 20);
    param0->unk_00[param1].unk_00 = param2;
    param0->unk_00[param1].unk_02 = param3;
}
