#include <nitro.h>

#include "billboard.h"
#include "map_object.h"

typedef struct UnkStruct_ov05_021F0880 {
    s16 unk_00;
    s16 unk_02;
    int unk_04;
    Billboard *unk_08;
} UnkStruct_ov05_021F0880;

int ov05_021F2FAC(int param0);
void ov05_021F194C(Billboard *param0);

void ov05_021F0A78(MapObject *mapObj, Billboard *param1, UnkStruct_ov05_021F0880 *param2, int param3)
{
    if ((param3 != param2->unk_00) || (param2->unk_04 == 9)) {
        int v0 = ov05_021F2FAC(param3);

        Billboard_SetAnimNum(param1, v0);
        Billboard_SetAnimFrameNum(param1, 0);
    } else {
        ov05_021F194C(param1);
    }

    Billboard_AdvanceAnim(param1, 0);
}
