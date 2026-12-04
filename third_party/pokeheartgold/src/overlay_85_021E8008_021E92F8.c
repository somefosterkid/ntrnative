#include "global.h"

#include "overlay_85.h"
#include "unk_02035900.h"

void ov85_021E9324(struct UnkStruct_ov109_021D5140_t *param0);

s32 ov85_021E9EA4(void);

void ov85_021E9FCC(void *);

s32 ov85_021E92F8(struct UnkStruct_ov109_021D5140_t *arg0, s32 arg1) {
    ov85_021E9324(arg0);
    if (sub_0203769C() == 0) {
        if (ov85_021E9EA4() != 1) {
            ov85_021E9FCC(arg0);
        }
    } else {
        ov85_021E9FCC(arg0);
    }
    return arg1;
}
