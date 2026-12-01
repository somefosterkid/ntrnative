#include "global.h"

#include "error_handling.h"
#include "heap.h"
#include "sprite.h"
#include "sprite_system.h"
#include "overlay_96_unk_struct_ov96_0220_b9_a8.h"

void ov96_0220B500(UnkStruct_ov96_0220B9A8 *param_1);

void ov96_0220B500(UnkStruct_ov96_0220B9A8 *param_1) {
    s32 iVar1;

    if (param_1 == NULL) {
        GF_AssertFail();
    }
    iVar1 = 0;
    do {
        if (param_1->sprites[iVar1] != NULL) {
            Sprite_DeleteAndFreeResources(param_1->sprites[iVar1]);
        }
        iVar1 = iVar1 + 1;
    } while (iVar1 < 9);
    Heap_Free(param_1);
    return;
}
