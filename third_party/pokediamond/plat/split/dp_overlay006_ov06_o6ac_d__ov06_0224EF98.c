#include <nitro.h>
#include <string.h>

#include "constants/narc.h"

#include "overlay005/struct_ov5_021D1BEC_decl.h"

#include "easy3d_object.h"
#include "field/field_system.h"
#include "graphics.h"
#include "heap.h"
#include "notwin/ov06_0224E8C4.h"
#include "player_avatar.h"

void ov06_0224EF98(UnkStruct_ov5_021D1BEC *param0, FieldSystem *fieldSystem, void *param2)
{
    UnkStruct_ov6_022487F8 *v0 = param2;
    int v1;

    memset(v0, 0, sizeof(UnkStruct_ov6_022487F8));
    HeapExp_FndInitAllocator(&v0->unk_CFC, HEAP_ID_FIELD1, 32);

    Easy3DModel_Load(&v0->unk_00, NARC_INDEX_GRAPHIC__HIDEN_EFFECT, 8, HEAP_ID_FIELD1);

    for (v1 = 0; v1 < 4; v1++) {
        v0->unk_CD0[v1] = LoadMemberFromNARC(NARC_INDEX_GRAPHIC__HIDEN_EFFECT, 4 + v1, FALSE, HEAP_ID_FIELD1, FALSE);
    }

    for (v1 = 0; v1 < 16; v1++) {
        ov06_0224EE54(&v0->unk_10[v1], &v0->unk_00, &v0->unk_CFC, v0->unk_CD0);
    }

    v0->fieldSystem = fieldSystem;
    PlayerAvatar_GetPosPtr(v0->fieldSystem->playerAvatar, &v0->unk_CF0);
    v0->unk_D0C = 0;
}
