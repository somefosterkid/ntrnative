#include "global.h"
struct FrontierGraphics;

#include "error_handling.h"
#include "frontier_map.h"
#include "gf_3d_vramman.h"
#include "overlay_42.h"
#include "frontier_graphics.h"
#include "overlay_80_unk_struct_ov104_0223_c634.h"

UnkStruct_ov104_0223C634 *sub_02096868(struct BattleFrontier *frontier);

void ov80_0223927C(struct FrontierGraphics *arg0);

void ov80_0223927C(FrontierGraphics *arg0) {
    UnkStruct_ov42_022293B8 *v1;
    UnkStruct_ov42_022293B8 *v2;
    UnkStruct_ov104_0223C634 *v4;
    s32 i;

    v4 = sub_02096868(arg0->frontier);
    for (i = 0; i < 0x20; i++) {
        if (v4[i].unk_00 != NULL) {
            ov42_02228100(v4[i].unk_00);
            if (v4[i].movementTask != NULL) {
                GF_AssertFail();
            }
        }
    }
    ov42_02228050(*((UnkStruct_ov42_022280A8 * *)&arg0->unk_14));
    ov42_02227F28(*((UnkStruct_ov42_02227F68 * *)&arg0->unk_18));
    ov42_02228F94(*((UnkStruct_ov42_02228EDC * *)&arg0->unk_20));
    v1 = *((UnkStruct_ov42_022293B8 * *)&arg0->unk_24);
    if (v1 != NULL) {
        ov42_0222940C(v1);
    }
    v2 = *((UnkStruct_ov42_022293B8 * *)&arg0->unk_28);
    if (v2 != NULL) {
        ov42_0222940C(v2);
    }
    ov42_02229A78(*((UnkStruct_ov42_02229A40 * *)&arg0->unk_2C));
    ov42_022299AC(arg0->unk_30);
}

void ov80_022392F8(void);

GF3DVramMan *ov80_022392DC(enum HeapID heapID) {
    return GF_3DVramMan_Create(heapID, 0, 1, 0, 1, ov80_022392F8);
}
