#include <nitro.h>
#include <string.h>

#include "overlay005/struct_ov5_021D1BEC_decl.h"

#include "easy3d_object.h"
#include "field/field_system.h"
#include "heap.h"
#include "notwin/ov06_0224E8C4.h"
#include "player_avatar.h"

u32 PlaySE(u16 param0);

void ov06_0224EA64(UnkStruct_ov5_021D1BEC *param0, FieldSystem *fieldSystem, void *param2);

void ov06_0224ED14(UnkStruct_ov5_021D1BEC *param0, FieldSystem *fieldSystem, void *param2)
{
    UnkStruct_ov6_02248498 *v0 = param2;
    BOOL v1;

    switch (v0->unk_1C8) {
    case 0:
        v1 = ov06_0224E9F8(&v0->unk_00[0]);
        ov06_0224E92C(fieldSystem->playerAvatar, &v0->unk_00[0].unk_00);

        if (v1 == 1) {
            Easy3DObject_SetVisible(&v0->unk_00[1].unk_00, 1);
            Easy3DObject_SetVisible(&v0->unk_00[0].unk_00, 0);
            ov06_0224E92C(fieldSystem->playerAvatar, &v0->unk_00[1].unk_00);
            v0->unk_1C8++;
        }
        break;
    case 1:
        ov06_0224EA2C(&v0->unk_00[1]);
        ov06_0224E92C(fieldSystem->playerAvatar, &v0->unk_00[1].unk_00);
        break;
    }
}
