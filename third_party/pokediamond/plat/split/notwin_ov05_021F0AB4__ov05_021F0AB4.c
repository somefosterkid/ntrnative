#include <nitro.h>

#include "overlay005/ov5_021ECE40.h"

#include "billboard.h"
#include "map_object.h"
#include "math_util.h"

typedef struct UnkStruct_ov05_021F0AB4 {
    u8 unk_00[0x4];
    int unk_04;
} UnkStruct_ov05_021F0AB4;

typedef struct UnkStruct_ov05_021F0ADC {
    s8 unk_00;
    u8 unk_01;
    s8 unk_02;
    u8 unk_03;
    Billboard *unk_04;
    u8 unk_08[0xC];
} UnkStruct_ov05_021F0ADC;

void ov05_021F0AB4(MapObject *mapObj, Billboard *param1, UnkStruct_ov05_021F0AB4 *param2, int param3)
{
    if (param2->unk_04 != 9) {
        Billboard_SetAnimNum(param1, 4);
        Billboard_SetAnimFrameNum(param1, 0);
    }

    Billboard_AdvanceAnim(param1, FX32_ONE);
}

void ov05_021F0ADC(MapObject *mapObj)
{
    UnkStruct_ov05_021F0ADC *v0 = sub_02062ACC(mapObj, sizeof(UnkStruct_ov05_021F0ADC));

    v0->unk_00 = -1;
    v0->unk_02 = LCRNG_Next() % 16;
    ov5_021ECF04(mapObj, &v0->unk_04);

    if (v0->unk_04 != NULL) {
        sub_02062B68(mapObj);
    }
}
