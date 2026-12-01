#include "global.h"

#include "error_handling.h"
#include "heap.h"
#include "sprite.h"
#include "sprite_system.h"
#include "unk_struct_ov96_0220b148.h"

void ov96_0220AF30(UnkStruct_ov96_0220B148 *param_1);

void ov96_0220AF30(UnkStruct_ov96_0220B148 *param_1) {
    if (param_1 == NULL) {
        GF_AssertFail();
    }
    if (param_1->unk_0 == NULL) {
        GF_AssertFail();
    }
    if (param_1->unk_4 == NULL) {
        GF_AssertFail();
    }
    Sprite_DeleteAndFreeResources(param_1->unk_0);
    Sprite_DeleteAndFreeResources(param_1->unk_4);
    Heap_Free(param_1);
    return;
}
