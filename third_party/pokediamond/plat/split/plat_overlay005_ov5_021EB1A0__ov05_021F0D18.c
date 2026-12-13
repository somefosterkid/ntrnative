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

void ov5_021EBA34(MapObject *mapObj)
{
    UnkStruct_ov5_021EBA0C *v0;
    VecFx32 v1 = { 0, 0, 0 };

    v0 = sub_02062AF0(mapObj);

    ov5_021ECFA4(mapObj, &v0->unk_04);
    MapObject_SetSpriteJumpOffset(mapObj, &v1);
}

void ov5_021EBA60(MapObject *mapObj)
{
    UnkStruct_ov5_021EBA0C *v0 = sub_02062AF0(mapObj);

    if (v0->unk_04 != NULL) {
        ov5_021ED01C(v0->unk_04, &v0->unk_08);
    }

    ov5_021ECFA4(mapObj, &v0->unk_04);
    MapObject_SetStatusFlagOn(mapObj, MAP_OBJ_STATUS_21);
}

void ov5_021EBA8C(MapObject *mapObj)
{
    int v0;
    UnkStruct_ov5_021EBA0C *v1 = sub_02062AF0(mapObj);

    if (ov5_021EDD94(mapObj) == 1) {
        return;
    }

    if (v1->unk_04 == NULL) {
        ov5_021ECF04(mapObj, &v1->unk_04);
    }

    if (v1->unk_04 != NULL) {
        ov5_021ED03C(v1->unk_04, &v1->unk_08);
        ov5_021EDEB4(mapObj, v1->unk_04);
        MapObject_SetStatusFlagOff(mapObj, MAP_OBJ_STATUS_21);
    }
}

void ov5_021EBAD0(MapObject *mapObj)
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

    GF_ASSERT(v1 < ((0x8 + 1) + 1));
    Unk_ov5_021FF3F8[v1](mapObj, v3, v2, v0);

    v2->unk_00 = v0;
    v2->unk_02 = sub_02062A14(mapObj);

    ov5_021EDEB4(mapObj, v3);
    ov5_021EC6C0(mapObj, v3);
}

void ov5_021EBB44(MapObject *mapObj, Billboard *param1, UnkStruct_ov5_021EBA0C *param2, int param3)
{
    if (param3 != param2->unk_00) {
        int v0 = ov5_021EDF18(param3);

        Billboard_SetAnimNum(param1, v0);
        Billboard_SetAnimFrameNum(param1, 0);
        param2->unk_03_0 = 0;
    } else if (param2->unk_02 == (0x8 + 1)) {
        param2->unk_03_0 = 1;
    } else if (param2->unk_03_0 == 1) {
        ov5_021EC69C(param1, ov5_021EDF18(param3));
        param2->unk_03_0 = 0;
    } else {
        ov5_021EC668(param1);
    }
}

void ov5_021EBBB4(MapObject *mapObj, Billboard *param1, UnkStruct_ov5_021EBA0C *param2, int param3)
{
    int v0;

    if (param3 != param2->unk_00) {
        v0 = ov5_021EDF18(param3);
        Billboard_SetAnimNum(param1, v0);
        Billboard_SetAnimFrameNum(param1, 0);
    } else if (param2->unk_02 == (0x8 + 1)) {
        param2->unk_03_0 = 1;
        return;
    } else if (param2->unk_03_0 == 1) {
        ov5_021EC69C(param1, ov5_021EDF18(param3));
        param2->unk_03_0 = 0;
    }

    if (ov5_021ECD38(mapObj) == 0) {
        Billboard_AdvanceAnim(param1, ((FX32_ONE) / 2));
    }
}

void ov5_021EBC28(MapObject *mapObj, Billboard *param1, UnkStruct_ov5_021EBA0C *param2, int param3)
{
    int v0;

    if (param3 != param2->unk_00) {
        v0 = ov5_021EDF18(param3);
        Billboard_SetAnimNum(param1, v0);
        Billboard_SetAnimFrameNum(param1, 0);
    } else if (param2->unk_02 == (0x8 + 1)) {
        ov5_021EC69C(param1, ov5_021EDF18(param3));
    }

    if (ov5_021ECD38(mapObj) == 0) {
        Billboard_AdvanceAnim(param1, (FX32_ONE));
    }
}

void ov5_021EBC7C(MapObject *mapObj, Billboard *param1, UnkStruct_ov5_021EBA0C *param2, int param3)
{
    if (param3 != param2->unk_00) {
        int v0 = ov5_021EDF18(param3);

        Billboard_SetAnimNum(param1, v0);
        Billboard_SetAnimFrameNum(param1, 0);
    } else if (param2->unk_02 == (0x8 + 1)) {
        ov5_021EC69C(param1, ov5_021EDF18(param3));
    }

    if (ov5_021ECD38(mapObj) == 0) {
        Billboard_AdvanceAnim(param1, ((FX32_ONE) * 2));
    }
}

void ov5_021EBCD0(MapObject *mapObj, Billboard *param1, UnkStruct_ov5_021EBA0C *param2, int param3)
{
    if (param3 != param2->unk_00) {
        int v0 = ov5_021EDF18(param3);

        Billboard_SetAnimNum(param1, v0);
        Billboard_SetAnimFrameNum(param1, 0);
    } else if (param2->unk_02 == (0x8 + 1)) {
        ov5_021EC69C(param1, ov5_021EDF18(param3));
    }

    if (ov5_021ECD38(mapObj) == 0) {
        Billboard_AdvanceAnim(param1, ((FX32_ONE) * 4));
    }
}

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

void ov5_021EC15C(MapObject *mapObj);

void ov5_021EC1D8(MapObject *mapObj, Billboard *param1, UnkStruct_ov5_021EBA0C *param2, int param3);

void ov5_021EC228(MapObject *mapObj, Billboard *param1, UnkStruct_ov5_021EBA0C *param2, int param3);

void ov5_021EC260(MapObject *mapObj, Billboard *param1, UnkStruct_ov5_021EBA0C *param2, int param3);

void ov5_021EC324(MapObject *mapObj, Billboard *param1, UnkStruct_ov5_021EBA0C *param2, int param3);

void ov5_021EC374(MapObject *mapObj, Billboard *param1, int param2);

extern void (*const Unk_ov5_021FF31C[4])(MapObject *, Billboard *, UnkStruct_ov5_021EBA0C *, int);

void ov5_021EC3F0(MapObject *mapObj);

void ov5_021EC454(MapObject *mapObj);

void ov5_021EC4BC(MapObject *mapObj);

void ov5_021EC554(MapObject *mapObj);

void ov5_021EC5C0(MapObject *mapObj);

void ov5_021EC638(Billboard *param0, int param1);

void ov5_021EC668(Billboard *param0);

void ov5_021EC674(Billboard *param0, int param1, int param2);

void ov5_021EC69C(Billboard *param0, int param1);

void ov5_021EC6C0(MapObject *mapObj, Billboard *param1);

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
