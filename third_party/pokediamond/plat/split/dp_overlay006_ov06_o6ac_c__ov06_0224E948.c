#include <nitro.h>
#include <string.h>

#include "overlay005/struct_ov5_021D1BEC_decl.h"

#include "easy3d_object.h"
#include "field/field_system.h"
#include "constants/narc.h"
#include "heap.h"
#include "notwin/ov06_0224E8C4.h"
#include "player_avatar.h"

u32 PlaySE(u16 param0);

void ov06_0224EB30(UnkStruct_ov5_021D1BEC *param0, FieldSystem *fieldSystem, void *param2);

void ov06_0224EB78(UnkStruct_ov5_021D1BEC *param0, FieldSystem *fieldSystem, void *param2);

void ov06_0224E948(UnkStruct_ov6_02248140 *param0, u32 param1, u32 param2, int param3, NNSFndAllocator *param4)
{
    int v0;

    memset(param0, 0, sizeof(UnkStruct_ov6_02248140));

    Easy3DModel_Load(&param0->unk_78, NARC_INDEX_GRAPHIC__HIDEN_EFFECT, param1, HEAP_ID_FIELD1);
    Easy3DObject_Init(&param0->unk_00, &param0->unk_78);

    param0->unk_D8 = param3;

    for (v0 = 0; v0 < param0->unk_D8; v0++) {
        ov05_021F531C(&param0->unk_88[v0], &param0->unk_78, NARC_INDEX_GRAPHIC__HIDEN_EFFECT, param2 + v0, HEAP_ID_FIELD1, param4);
        Easy3DObject_AddAnim(&param0->unk_00, &param0->unk_88[v0]);
    }
}
