#include "overlay005/ov5_021EB1A0.h"

#include <nitro.h>
#include <string.h>

#include "generated/object_events_gfx.h"

#include "struct_decls/map_object.h"

#include "overlay005/field_effect_manager.h"
#include "overlay005/object_event_gfx_data.h"
#include "overlay005/ov5_021ECA70.h"
#include "overlay005/ov5_021ECC20.h"
#include "overlay005/ov5_021ECE40.h"
#include "overlay005/ov5_021F10E8.h"
#include "overlay005/ov5_021F23D0.h"
#include "overlay005/struct_ov5_021ED01C.h"

#include "billboard.h"
#include "map_object.h"
#include "math_util.h"
#include "overworld_anim_manager.h"

typedef struct {
    s16 unk_00;
    s8 unk_02;
    s8 unk_03;
    Billboard *unk_04;
    UnkStruct_ov5_021ED01C unk_08;
} UnkStruct_ov5_021EB2EC;

typedef struct {
    s8 unk_00;
    s8 unk_01;
    s8 unk_02;
    s8 unk_03;
    Billboard *unk_04;
    UnkStruct_ov5_021ED01C unk_08;
} UnkStruct_ov5_021EB7F8;

typedef struct {
    s8 unk_00;
    s8 unk_01;
    s8 unk_02;
    u8 unk_03_0 : 1;
    u8 unk_03_1 : 7;
    Billboard *unk_04;
    UnkStruct_ov5_021ED01C unk_08;
} UnkStruct_ov5_021EBA0C;

typedef struct {
    OverworldAnimManager *unk_00;
} UnkStruct_ov5_021EC760;

typedef struct {
    s16 unk_00;
    s8 unk_02;
    s8 unk_03;
    Billboard *unk_04;
    UnkStruct_ov5_021ED01C unk_08;
    u32 unk_10;
} UnkStruct_ov5_021EC804;

typedef struct {
    int unk_00;
    fx32 unk_04;
    Billboard *unk_08;
    UnkStruct_ov5_021ED01C unk_0C;
} UnkStruct_ov5_021EC938;

void ov5_021EB2EC(MapObject *mapObj);
void ov5_021EB314(MapObject *mapObj);
void ov5_021EB328(MapObject *mapObj);
void ov5_021EB354(MapObject *mapObj);
void ov5_021EB398(MapObject *mapObj);
void ov5_021EB40C(MapObject *mapObj);
void ov5_021EB478(MapObject *mapObj, Billboard *param1, UnkStruct_ov5_021EB2EC *param2, int param3);
void ov5_021EB4AC(MapObject *mapObj, Billboard *param1, UnkStruct_ov5_021EB2EC *param2, int param3);
void ov5_021EB4E8(MapObject *mapObj, Billboard *param1, UnkStruct_ov5_021EB2EC *param2, int param3);
void ov5_021EB524(MapObject *mapObj, Billboard *param1, UnkStruct_ov5_021EB2EC *param2, int param3);
void ov5_021EB560(MapObject *mapObj, Billboard *param1, UnkStruct_ov5_021EB2EC *param2, int param3);
static void ov5_021EB59C(MapObject *mapObj, Billboard *param1, UnkStruct_ov5_021EB2EC *param2, int param3);
static void ov5_021EB620(MapObject *mapObj, Billboard *param1, UnkStruct_ov5_021EB2EC *param2, int param3);
void ov5_021EC068(MapObject *mapObj, Billboard *param1, UnkStruct_ov5_021EBA0C *param2, int param3);
void ov5_021EC0E4(MapObject *mapObj, Billboard *param1, UnkStruct_ov5_021EBA0C *param2, int param3);
void ov5_021EC734(MapObject *mapObj);
void ov5_021EC75C(MapObject *mapObj);
void ov5_021EC760(MapObject *mapObj);
void ov5_021EC778(MapObject *mapObj);
void ov5_021EC790(MapObject *mapObj);
void ov5_021EC638(Billboard *param0, int param1);
void ov5_021EC668(Billboard *param0);
void ov5_021EC674(Billboard *param0, int param1, int param2);
void ov5_021EC69C(Billboard *param0, int param1);
void ov5_021EC6C0(MapObject *mapObj, Billboard *param1);
void ov5_021EC374(MapObject *mapObj, Billboard *param1, int param2);

extern void (*const Unk_ov5_021FF3D4[])(MapObject *, Billboard *, UnkStruct_ov5_021EB2EC *, int);
extern void (*const Unk_ov5_021FF420[])(MapObject *, Billboard *, UnkStruct_ov5_021EB2EC *, int);
extern void (*const Unk_ov5_021FF3F8[])(MapObject *, Billboard *, UnkStruct_ov5_021EBA0C *, int);
extern void (*const Unk_ov5_021FF448[11])(MapObject *, Billboard *, UnkStruct_ov5_021EBA0C *, int);

Billboard *ov5_021EB1A0(MapObject *mapObj);

void ov5_021EB2EC(MapObject *mapObj);

void ov5_021EB314(MapObject *mapObj);

void ov5_021EB328(MapObject *mapObj);

void ov5_021EB354(MapObject *mapObj);

void ov5_021EB398(MapObject *mapObj);

void ov5_021EB40C(MapObject *mapObj);

void ov5_021EB438(MapObject *mapObj);

void ov5_021EB478(MapObject *mapObj, Billboard *param1, UnkStruct_ov5_021EB2EC *param2, int param3);

void ov5_021EB4AC(MapObject *mapObj, Billboard *param1, UnkStruct_ov5_021EB2EC *param2, int param3);

void ov5_021EB4E8(MapObject *mapObj, Billboard *param1, UnkStruct_ov5_021EB2EC *param2, int param3);

void ov5_021EB524(MapObject *mapObj, Billboard *param1, UnkStruct_ov5_021EB2EC *param2, int param3);

void ov5_021EB560(MapObject *mapObj, Billboard *param1, UnkStruct_ov5_021EB2EC *param2, int param3);

void ov5_021EB59C(MapObject *mapObj, Billboard *param1, UnkStruct_ov5_021EB2EC *param2, int param3);

void ov5_021EB620(MapObject *mapObj, Billboard *param1, UnkStruct_ov5_021EB2EC *param2, int param3);

void ov5_021EB69C(MapObject *mapObj, Billboard *param1, UnkStruct_ov5_021EB2EC *param2, int param3);

extern void (*const Unk_ov5_021FF3D4[9])(
    MapObject *, Billboard *, UnkStruct_ov5_021EB2EC *, int);

void ov5_021EB720(MapObject *mapObj);

void ov5_021EB794(MapObject *mapObj, Billboard *param1, UnkStruct_ov5_021EB2EC *param2, int param3);

void ov5_021EB7D0(MapObject *mapObj, Billboard *param1, UnkStruct_ov5_021EB2EC *param2, int param3);

extern void (*const Unk_ov5_021FF420[10])(MapObject *, Billboard *, UnkStruct_ov5_021EB2EC *, int);

void ov5_021EB7F8(MapObject *mapObj);

void ov5_021EB834(MapObject *mapObj);

void ov5_021EB848(MapObject *mapObj);

void ov5_021EB874(MapObject *mapObj);

void ov5_021EB8B8(MapObject *mapObj);

void ov5_021EB944(MapObject *mapObj);

void ov5_021EBA0C(MapObject *mapObj);

void ov5_021EBA34(MapObject *mapObj);

void ov5_021EBA60(MapObject *mapObj);

void ov5_021EBA8C(MapObject *mapObj);

void ov5_021EBAD0(MapObject *mapObj);

void ov5_021EBB44(MapObject *mapObj, Billboard *param1, UnkStruct_ov5_021EBA0C *param2, int param3);

void ov5_021EBBB4(MapObject *mapObj, Billboard *param1, UnkStruct_ov5_021EBA0C *param2, int param3);

void ov5_021EBC28(MapObject *mapObj, Billboard *param1, UnkStruct_ov5_021EBA0C *param2, int param3);

void ov5_021EBC7C(MapObject *mapObj, Billboard *param1, UnkStruct_ov5_021EBA0C *param2, int param3);

void ov5_021EBCD0(MapObject *mapObj, Billboard *param1, UnkStruct_ov5_021EBA0C *param2, int param3);

void ov5_021EBD24(MapObject *mapObj, Billboard *param1, UnkStruct_ov5_021EBA0C *param2, int param3);

void ov5_021EBDC4(MapObject *mapObj, Billboard *param1, UnkStruct_ov5_021EBA0C *param2, int param3);

void ov5_021EBE5C(MapObject *mapObj, Billboard *param1, UnkStruct_ov5_021EBA0C *param2, int param3);

void ov5_021EBEFC(MapObject *mapObj, Billboard *param1, UnkStruct_ov5_021EBA0C *param2, int param3);

extern void (*const Unk_ov5_021FF3F8[10])(
    MapObject *, Billboard *, UnkStruct_ov5_021EBA0C *, int);

void ov5_021EBF50(MapObject *mapObj);

void ov5_021EBFDC(MapObject *mapObj, Billboard *param1, UnkStruct_ov5_021EBA0C *param2, int param3);

void ov5_021EC068(MapObject *mapObj, Billboard *param1, UnkStruct_ov5_021EBA0C *param2, int param3);

void ov5_021EC0E4(MapObject *mapObj, Billboard *param1, UnkStruct_ov5_021EBA0C *param2, int param3);

extern void (*const Unk_ov5_021FF448[11])(
    MapObject *, Billboard *, UnkStruct_ov5_021EBA0C *, int);

extern void (*const Unk_ov5_021FF31C[])(MapObject *, Billboard *, UnkStruct_ov5_021EBA0C *, int);

extern const int Unk_ov5_021FF34C[4];

void ov5_021EC15C(MapObject *mapObj)
{
    int v0, v1;
    UnkStruct_ov5_021EBA0C *v2 = sub_02062AF0(mapObj);
    Billboard *v3 = v2->unk_04;

    v2 = sub_02062AF0(mapObj);

    if ((v3 == NULL) || (ov5_021EDD94(mapObj) == 1)) {
        return;
    }

    v0 = MapObject_GetFacingDir(mapObj);
    v1 = sub_02062A14(mapObj);

    GF_ASSERT(v1 < (0x3 + 1));

    Unk_ov5_021FF31C[v1](mapObj, v3, v2, v0);
    ov5_021EC374(mapObj, v3, v0);

    v2->unk_00 = v0;
    v2->unk_02 = sub_02062A14(mapObj);

    ov5_021EDEB4(mapObj, v3);
    ov5_021EC6C0(mapObj, v3);
}

void ov5_021EC1D8(MapObject *mapObj, Billboard *param1, UnkStruct_ov5_021EBA0C *param2, int param3)
{
    fx32 v0;

    if ((param3 != param2->unk_00) || (param2->unk_02 != 0x0)) {
        Billboard_SetAnimNum(param1, Unk_ov5_021FF34C[param3]);
        Billboard_SetAnimFrameNum(param1, (FX32_ONE * 15));
    }

    v0 = Billboard_GetAnimFrameNum(param1);
    v0 -= (FX32_ONE);

    if (v0 < 0) {
        v0 = 0;
    }

    Billboard_SetAnimFrameNum(param1, v0);
    Billboard_AdvanceAnim(param1, 0);
}

void ov5_021EC228(MapObject *mapObj, Billboard *param1, UnkStruct_ov5_021EBA0C *param2, int param3)
{
    fx32 v0;

    if ((param3 != param2->unk_00) || (param2->unk_02 != 0x1)) {
        Billboard_SetAnimNum(param1, Unk_ov5_021FF34C[param3]);
        Billboard_SetAnimFrameNum(param1, 0);
    }

    Billboard_AdvanceAnim(param1, (FX32_ONE));
}

void ov5_021EC260(MapObject *mapObj, Billboard *param1, UnkStruct_ov5_021EBA0C *param2, int param3)
{
    fx32 v0;

    if ((param3 != param2->unk_00) || (param2->unk_02 != 0x2)) {
        Billboard_SetAnimNum(param1, Unk_ov5_021FF34C[param3]);
        Billboard_SetAnimFrameNum(param1, (FX32_ONE * 15));
        param2->unk_03_1 = 0;
    }

    v0 = Billboard_GetAnimFrameNum(param1);

    switch (param2->unk_03_1) {
    case 0:
        v0 -= (FX32_ONE);

        if (v0 <= (FX32_ONE * 10)) {
            param2->unk_03_1++;
        }
        break;
    case 1:
        v0 += (FX32_ONE);

        if (v0 >= (FX32_ONE * 15)) {
            param2->unk_03_1++;
            param2->unk_01 = 0;
        }
        break;
    case 2:
        param2->unk_01++;

        if (param2->unk_01 >= 30) {
            param2->unk_01 = 0;
            param2->unk_03_1 = 0;
        }
    }

    Billboard_SetAnimFrameNum(param1, v0);
    Billboard_AdvanceAnim(param1, 0);
}

void ov5_021EC324(MapObject *mapObj, Billboard *param1, UnkStruct_ov5_021EBA0C *param2, int param3)
{
    fx32 v0;

    if ((param3 != param2->unk_00) || (param2->unk_02 != 0x3)) {
        Billboard_SetAnimNum(param1, Unk_ov5_021FF34C[param3]);
        Billboard_SetAnimFrameNum(param1, (FX32_ONE * 15));
    }

    v0 = Billboard_GetAnimFrameNum(param1) - (FX32_ONE);

    if (v0 < 0) {
        v0 = 0;
    }

    Billboard_SetAnimFrameNum(param1, v0);
    Billboard_AdvanceAnim(param1, 0);
}

void ov5_021EC374(MapObject *mapObj, Billboard *param1, int param2)
{
    VecFx32 v0 = { 0, 0, 0 };
    int v1 = (Billboard_GetFrameNum(param1) / FX32_ONE);

    switch (param2) {
    case 0:
        break;
    case 1:
        if (v1 >= 24) {
            v0.z = (FX32_ONE * 6);
        }
        break;
    case 2:
        if (v1 < 40) {
            v0.x = (FX32_ONE * 1);
        } else {
            v0.x = (FX32_ONE * -5);
        }
        break;
    case 3:
        if (v1 < 56) {
            v0.x = (FX32_ONE * -1);
        } else {
            v0.x = (FX32_ONE * 5);
        }
        break;
    }

    MapObject_SetSpriteJumpOffset(mapObj, &v0);
}

extern void (*const Unk_ov5_021FF31C[4])(MapObject *, Billboard *, UnkStruct_ov5_021EBA0C *, int);

void ov5_021EC3F0(MapObject *mapObj)
{
    int v0;
    UnkStruct_ov5_021EBA0C *v1 = sub_02062AF0(mapObj);
    Billboard *v2 = v1->unk_04;

    v1 = sub_02062AF0(mapObj);

    if (ov5_021EDD94(mapObj) == 1) {
        return;
    }

    if (v2 == NULL) {
        return;
    }

    v0 = MapObject_GetFacingDir(mapObj);

    v1->unk_00 = v0;
    v1->unk_02 = sub_02062A14(mapObj);

    {
        int v3 = ov5_021EDF18(v0);

        Billboard_SetAnimNum(v2, v3);
        Billboard_SetAnimFrameNum(v2, 0);
        Billboard_AdvanceAnim(v2, 0);
    }

    ov5_021EDEB4(mapObj, v2);
    ov5_021EC6C0(mapObj, v2);
}

void ov5_021EC454(MapObject *mapObj)
{
    int v0;
    UnkStruct_ov5_021EBA0C *v1 = sub_02062AF0(mapObj);
    Billboard *v2 = v1->unk_04;

    v1 = sub_02062AF0(mapObj);

    if (ov5_021EDD94(mapObj) == 1) {
        return;
    }

    if (v2 == NULL) {
        return;
    }

    v0 = MapObject_GetFacingDir(mapObj);

    v1->unk_00 = v0;
    v1->unk_02 = sub_02062A14(mapObj);

    if (Billboard_GetAnimNum(v2) != 0) {
        Billboard_SetAnimNum(v2, 0);
        Billboard_SetAnimFrameNum(v2, 0);
    }

    Billboard_AdvanceAnim(v2, (FX32_ONE));

    ov5_021EDEB4(mapObj, v2);
    ov5_021EC6C0(mapObj, v2);
}

void ov5_021EC4BC(MapObject *mapObj)
{
    int v0, v1;
    UnkStruct_ov5_021EBA0C *v2 = sub_02062AF0(mapObj);
    Billboard *v3 = v2->unk_04;

    v2 = sub_02062AF0(mapObj);

    if (ov5_021EDD94(mapObj) == 1) {
        return;
    }

    if (v3 == NULL) {
        return;
    }

    v0 = MapObject_GetFacingDir(mapObj);
    v1 = sub_02062A14(mapObj);

    switch (v1) {
    case 0x0:
        if (Billboard_GetAnimNum(v3) != 1) {
            Billboard_SetAnimNum(v3, 1);
            Billboard_SetAnimFrameNum(v3, 0);
        }

        Billboard_AdvanceAnim(v3, (FX32_ONE));
        break;
    default:
        if (Billboard_GetAnimNum(v3) != 0) {
            Billboard_SetAnimNum(v3, 0);
            Billboard_SetAnimFrameNum(v3, 0);
        }

        Billboard_AdvanceAnim(v3, (FX32_ONE));
    }

    v2->unk_00 = v0;
    v2->unk_02 = sub_02062A14(mapObj);

    ov5_021EDEB4(mapObj, v3);
    ov5_021EC6C0(mapObj, v3);
}

void ov5_021EC554(MapObject *mapObj)
{
    int v0, v1;
    UnkStruct_ov5_021EBA0C *v2 = sub_02062AF0(mapObj);
    Billboard *v3 = v2->unk_04;

    v2 = sub_02062AF0(mapObj);

    if (ov5_021EDD94(mapObj) == 1) {
        return;
    }

    if (v3 == NULL) {
        return;
    }

    v0 = MapObject_GetFacingDir(mapObj);

    if (v0 != v2->unk_00) {
        v1 = ov5_021EDF18(v0);
        Billboard_SetAnimNum(v3, v1);
        Billboard_SetAnimFrameNum(v3, 0);
    }

    Billboard_AdvanceAnim(v3, (FX32_ONE));
    ov5_021EDEB4(mapObj, v3);
    ov5_021EC6C0(mapObj, v3);

    v2->unk_00 = v0;
    v2->unk_02 = sub_02062A14(mapObj);
}

void ov5_021EC5C0(MapObject *mapObj)
{
    int v0, v1;
    UnkStruct_ov5_021EBA0C *v2 = sub_02062AF0(mapObj);
    Billboard *v3 = v2->unk_04;

    v2 = sub_02062AF0(mapObj);

    if (ov5_021EDD94(mapObj) == 1) {
        return;
    }

    if (v3 == NULL) {
        return;
    }

    v0 = MapObject_GetFacingDir(mapObj);
    v1 = sub_02062A14(mapObj);

    if (v1 != v2->unk_02) {
        if (v1 == 0x0) {
            Billboard_SetAnimNum(v3, 0);
        } else {
            Billboard_SetAnimNum(v3, 1);
        }

        Billboard_SetAnimFrameNum(v3, 0);
    }

    Billboard_AdvanceAnim(v3, (FX32_ONE));

    v2->unk_00 = v0;
    v2->unk_02 = v1;

    ov5_021EDEB4(mapObj, v3);
    ov5_021EC6C0(mapObj, v3);
}

void ov5_021EC638(Billboard *param0, int param1)
{
    fx32 v0, v1;

    v0 = Billboard_GetAnimFrameNum(param0);
    v0 /= FX32_ONE;
    v1 = v0 % param1;
    v0 -= v1;
    v0 *= FX32_ONE;

    Billboard_SetAnimFrameNum(param0, v0);
    Billboard_AdvanceAnim(param0, 0);
}

void ov5_021EC668(Billboard *param0)
{
    ov5_021EC638(param0, 8);
}

void ov5_021EC674(Billboard *param0, int param1, int param2)
{
    fx32 v0;

    ov5_021EC638(param0, param2);
    v0 = Billboard_GetAnimFrameNum(param0);

    Billboard_SetAnimNum(param0, param1);
    Billboard_SetAnimFrameNum(param0, v0);
}

void ov5_021EC69C(Billboard *param0, int param1)
{
    fx32 v0;

    ov5_021EC668(param0);
    v0 = Billboard_GetAnimFrameNum(param0);

    Billboard_SetAnimNum(param0, param1);
    Billboard_SetAnimFrameNum(param0, v0);
}

void ov5_021EC6C0(MapObject *mapObj, Billboard *param1)
{
    int v0 = 1;

    if (MapObject_CheckStatusFlag(mapObj, MAP_OBJ_STATUS_HIDE) == 1) {
        v0 = 0;
    }

    if (MapObject_CheckStatusFlag(mapObj, MAP_OBJ_STATUS_12) == 1) {
        if (!MapObject_CheckStatusFlag(mapObj, MAP_OBJ_STATUS_13)) {
            v0 = 0;
        }
    }

    Billboard_SetDrawFlag(param1, v0);
}

void ov5_021EC700(u32 param0, VecFx32 *param1);

void ov5_021EC734(MapObject *mapObj);

void ov5_021EC75C(MapObject *mapObj);

void ov5_021EC760(MapObject *mapObj);

void ov5_021EC778(MapObject *mapObj);

void ov5_021EC790(MapObject *mapObj);

void ov5_021EC7B8(MapObject *mapObj);

void ov5_021EC7D0(MapObject *mapObj);

void ov5_021EC7F0(MapObject *mapObj);

void ov5_021EC804(Billboard *param0, void *param1);

void ov5_021EC824(MapObject *mapObj);

void ov5_021EC858(MapObject *mapObj);

void ov5_021EC86C(MapObject *mapObj);

void ov5_021EC898(MapObject *mapObj);

void ov5_021EC8EC(MapObject *mapObj);

void ov5_021EC938(MapObject *mapObj);

void ov5_021EC95C(MapObject *mapObj);

void ov5_021EC970(MapObject *mapObj);

void ov5_021EC9A0(MapObject *mapObj);

void ov5_021EC9E8(MapObject *mapObj);
