#include "global.h"

#include "error_handling.h"
#include "heap.h"
#include "sprite.h"
#include "sprite_system.h"
#include "overlay_96_unk_struct_ov96_0220_be28.h"

void ov96_0220B8A0(UnkStruct_ov96_0220B7F4 *param_1);

void ov96_0220B8A0(UnkStruct_ov96_0220B7F4 *param_1) {
    s32 iVar1;
    s32 iVar4;

    if (param_1 == NULL) {
        GF_AssertFail();
    }
    iVar4 = 0;
    do {
        iVar1 = 0;
        do {
            if (param_1->panels[iVar4].sprites[iVar1] != NULL) {
                Sprite_DeleteAndFreeResources(param_1->panels[iVar4].sprites[iVar1]);
            }
            iVar1 = iVar1 + 1;
        } while (iVar1 < 6);
        iVar4 = iVar4 + 1;
    } while (iVar4 < 3);
    Heap_Free(param_1);
    return;
}

void ov96_0220C40C(UnkStruct_ov96_0220BE28 *arg0);

void ov96_0220B8D8(UnkStruct_ov96_0220B7F4 *arg0);

void ov96_0220B8D8(UnkStruct_ov96_0220B7F4 *arg0) {
    s32 v0;

    v0 = 0;
    do {
        ov96_0220C40C(&arg0->panels[v0]);
        v0 += 1;
    } while (v0 < 3);
}
