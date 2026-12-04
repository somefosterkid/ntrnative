#include "global.h"
#include "overlay_91_unk_struct_ov115_02260be4.h"

#include "constants/heap.h"

#include "sys_task.h"
#include "player_data.h"

struct PlayerProfile;
struct UnkStruct_ov115_02260BE4_t;
void Heap_Free(void *ptr);

void ov91_0225CCEC(void *ptr);
BOOL ov91_0225CCF4(UnkStruct_ov115_02260BE4 *param0);

void ov91_0225CCEC(void *ptr) {
    Heap_Free(ptr);
}

BOOL ov91_0225CCF4(UnkStruct_ov115_02260BE4 *param0) {
    int v0;

    if ((param0->unk_00 > 0) && (param0->unk_04 == 1)) {
        param0->unk_00--;
    }

    if (param0->unk_00 <= 0) {
        return 0;
    }

    for (v0 = param0->unk_36; v0 < param0->unk_30->unk_00; v0++) {
        if (param0->unk_30->unk_04[v0].unk_00 >= param0->unk_34) {
            break;
        }
    }

    if (v0 == param0->unk_30->unk_00) {
        v0--;
    }

    if (v0 != param0->unk_36) {
        param0->unk_36 = v0;
        param0->unk_37 = 1;
    }

    return 1;
}
