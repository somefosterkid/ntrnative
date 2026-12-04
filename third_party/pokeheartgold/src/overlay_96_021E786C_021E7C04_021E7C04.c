#include "global.h"

#include "overlay_96.h"

BOOL ov96_021E7D18(s32 a, s32 b, u32 c);

void ov96_021E7C04(u32 param0, UnkStruct_ov96_021E7C04 *param1, UnkStruct_ov96_021E7C04_List *param2) {
    int i;
    UnkStruct_ov96_021E7C04 *ptr;
    UnkStruct_ov96_021E7C04 tmp;

    if (!ov96_021E7D18(param2->e[4].key, param1->key, param0)) {
        return;
    }
    param2->e[4] = *param1;
    ptr = &param2->e[4];
    for (i = 4; i > 0; i--) {
        if (!ov96_021E7D18(ptr[-1].key, ptr->key, param0)) {
            return;
        }
        tmp = ptr[-1];
        ptr[-1] = *ptr;
        *ptr = tmp;
        ptr--;
    }
}
