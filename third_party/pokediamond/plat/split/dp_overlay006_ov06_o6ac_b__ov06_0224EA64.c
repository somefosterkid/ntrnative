#include <nitro.h>
#include <string.h>

#include "overlay005/struct_ov5_021D1BEC_decl.h"

#include "easy3d_object.h"
#include "field/field_system.h"
#include "heap.h"
#include "notwin/ov06_0224E8C4.h"
#include "player_avatar.h"

u32 PlaySE(u16 param0);

void ov06_0224EA64(UnkStruct_ov5_021D1BEC *param0, FieldSystem *fieldSystem, void *param2)
{
    UnkStruct_ov6_0224825C *v0 = param2;

    memset(v0, 0, sizeof(UnkStruct_ov6_0224825C));
    HeapExp_FndInitAllocator(&v0->unk_DC, HEAP_ID_FIELD1, 32);

    ov06_0224E948(&v0->unk_00, 3, 0, 3, &v0->unk_DC);
    ov06_0224E8C4(fieldSystem->playerAvatar, &v0->unk_00.unk_00);
    PlaySE(1611);

    v0->unk_EC = 0;
}

void ov06_0224ED14(UnkStruct_ov5_021D1BEC *param0, FieldSystem *fieldSystem, void *param2);
