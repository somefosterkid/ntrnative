/* sub_0205A67C: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "map_object.h"
#include "map_object_move.h"
#include "struct_decls/map_object.h"
#include "unk_020655F4.h"

#include "../notwin/sub_0205A67C.h"

int sub_0205ACE0(MapObject *mapObj);
void sub_0205AD0C(MapObject *mapObj, UnkStruct_02065550 *param1);

int sub_0205A67C(MapObject *mapObj, UnkStruct_02064C28 *param1)
{
    if (param1->unk_02) {
        int v0, v1, v2, v3;

        v0 = MapObject_GetXInitial(mapObj);
        v1 = MapObject_GetZInitial(mapObj);
        v2 = MapObject_GetX(mapObj);
        v3 = MapObject_GetZ(mapObj);

        if ((v0 == v2) && (v1 == v3)) {
            int v4 = Direction_GetOpposite(MapObject_GetMovingDir(mapObj));

            MapObject_Turn(mapObj, v4);

            if (sub_0205ACE0(mapObj) == 0) {
                MapObject_TryFace(mapObj, v4);
            }

            param1->unk_02 = 0;
        }
    }

    {
        int v5, v6;
        u32 v7;

        v5 = MapObject_GetMovingDir(mapObj);
        v7 = sub_02063EBC(mapObj, v5);

        if (v7 & (1 << 0)) {
            param1->unk_02 = 1;
            v5 = Direction_GetOpposite(v5);
            v7 = sub_02063EBC(mapObj, v5);
        }

        v6 = 0xc;

        if (v7 != 0) {
            v6 = 0x20;
        }

        v6 = MovementAction_TurnActionTowardsDir(v5, v6);
        sub_02065668(mapObj, v6);

        if (sub_0205ACE0(mapObj) == 1) {
            sub_0205AD0C(mapObj, &param1->unk_04);
        }
    }

    sub_02062D04(mapObj);
    param1->unk_00 = 2;

    return 1;
}
