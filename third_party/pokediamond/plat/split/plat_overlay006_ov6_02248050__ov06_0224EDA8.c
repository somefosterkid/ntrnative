#include "overlay006/ov6_02248050.h"

#include <nitro.h>
#include <string.h>

#include "struct_decls/map_object.h"
#include "struct_decls/map_object_manager.h"

#include "field/field_system.h"
#include "field/field_system_sub2_t.h"
#include "overlay005/ov5_021D1A94.h"
#include "overlay005/struct_ov5_021D1BEC_decl.h"
#include "overlay006/struct_ov6_0223E6EC.h"

#include "easy3d_object.h"
#include "graphics.h"
#include "heap.h"
#include "map_object.h"
#include "narc.h"
#include "player_avatar.h"
#include "sound_playback.h"

typedef struct {
    Easy3DObject unk_00;
    Easy3DModel unk_78;
    Easy3DAnim unk_88[4];
    u32 unk_D8;
} UnkStruct_ov6_02248140;

typedef struct {
    UnkStruct_ov6_02248140 unk_00;
    NNSFndAllocator unk_DC;
    u32 unk_EC;
} UnkStruct_ov6_0224825C;

typedef struct {
    UnkStruct_ov6_02248140 unk_00;
    NNSFndAllocator unk_DC;
    u32 unk_EC;
} UnkStruct_ov6_02248340;

typedef struct UnkStruct_ov6_02248498_t {
    UnkStruct_ov6_02248140 unk_00[2];
    NNSFndAllocator unk_1B8;
    u32 unk_1C8;
} UnkStruct_ov6_02248498;

typedef struct {
    Easy3DObject unk_00;
    Easy3DAnim unk_78[4];
    u32 unk_C8;
} UnkStruct_ov6_022486B4;

typedef struct {
    Easy3DModel unk_00;
    UnkStruct_ov6_022486B4 unk_10[16];
    void *unk_CD0[4];
    FieldSystem *fieldSystem;
    int unk_CE4;
    fx32 unk_CE8;
    fx32 unk_CEC;
    VecFx32 unk_CF0;
    NNSFndAllocator unk_CFC;
    u32 unk_D0C;
} UnkStruct_ov6_022487F8;

void ov6_02248050(MapObjectManager *param0, u32 param1, Easy3DObject *param2);

void ov6_022480BC(PlayerAvatar *const playerAvatar, Easy3DObject *param1);

void ov6_02248124(PlayerAvatar *const playerAvatar, Easy3DObject *param1);

void ov6_02248140(UnkStruct_ov6_02248140 *param0, NARC *param1, u32 param2, u32 param3, int param4, NNSFndAllocator *param5);

void ov6_022481BC(UnkStruct_ov6_02248140 *param0, NNSFndAllocator *param1);

BOOL ov6_022481F0(UnkStruct_ov6_02248140 *param0);

void ov6_02248224(UnkStruct_ov6_02248140 *param0);

void ov6_02248254(UnkStruct_ov6_02248140 *param0);

void ov6_0224825C(UnkStruct_ov5_021D1BEC *param0, FieldSystem *fieldSystem, void *param2);

void ov6_022482BC(UnkStruct_ov5_021D1BEC *param0, FieldSystem *fieldSystem, void *param2);

void ov6_022482CC(UnkStruct_ov5_021D1BEC *param0, FieldSystem *fieldSystem, void *param2);

void ov6_02248300(UnkStruct_ov5_021D1BEC *param0, FieldSystem *fieldSystem, void *param2);

UnkStruct_ov5_021D1BEC *ov6_0224830C(FieldSystem *fieldSystem);

void ov6_02248320(UnkStruct_ov5_021D1BEC *param0)
{
    ov5_021D1BEC(param0);
}

BOOL ov6_02248328(UnkStruct_ov5_021D1BEC *param0);

void ov6_02248340(UnkStruct_ov5_021D1BEC *param0, FieldSystem *fieldSystem, void *param2);

void ov6_022483A0(UnkStruct_ov5_021D1BEC *param0, FieldSystem *fieldSystem, void *param2);

void ov6_02248400(UnkStruct_ov5_021D1BEC *param0, FieldSystem *fieldSystem, void *param2);

void ov6_02248410(UnkStruct_ov5_021D1BEC *param0, FieldSystem *fieldSystem, void *param2);

void ov6_02248444(UnkStruct_ov5_021D1BEC *param0, FieldSystem *fieldSystem, void *param2);

UnkStruct_ov5_021D1BEC *ov6_02248450(FieldSystem *fieldSystem);

UnkStruct_ov5_021D1BEC *ov6_02248464(FieldSystem *fieldSystem);

void ov6_02248478(UnkStruct_ov5_021D1BEC *param0);

BOOL ov6_02248480(UnkStruct_ov5_021D1BEC *param0);

void ov6_02248498(UnkStruct_ov5_021D1BEC *param0, FieldSystem *fieldSystem, void *param2);

void ov6_02248500(UnkStruct_ov5_021D1BEC *param0, FieldSystem *fieldSystem, void *param2);

void ov6_02248520(UnkStruct_ov5_021D1BEC *param0, FieldSystem *fieldSystem, void *param2);

void ov6_022485DC(UnkStruct_ov5_021D1BEC *param0, FieldSystem *fieldSystem, void *param2);

UnkStruct_ov5_021D1BEC *ov6_022485F4(FieldSystem *fieldSystem);

void ov6_02248608(UnkStruct_ov5_021D1BEC *param0);

void ov6_02248610(UnkStruct_ov6_022486B4 *param0, PlayerAvatar *const playerAvatar, fx32 param2, fx32 param3)
{
    VecFx32 v0;
    int v1;

    GF_ASSERT(param0->unk_C8 == 0);

    PlayerAvatar_GetPosPtr(playerAvatar, &v0);
    Easy3DObject_SetPosition(&param0->unk_00, v0.x, v0.y + param2, v0.z + param3);

    param0->unk_C8 = 1;

    for (v1 = 0; v1 < 4; v1++) {
        Easy3DAnim_SetFrame(&param0->unk_78[v1], 0);
    }

    Easy3DObject_SetVisible(&param0->unk_00, 1);
    Sound_PlayEffect(SEQ_SE_DP_UG_023_sseq);
}

void ov6_02248678(UnkStruct_ov6_022486B4 *param0)
{
    int v0;
    BOOL v1;

    if (param0->unk_C8 == 0) {
        return;
    }

    v1 = 1;

    for (v0 = 0; v0 < 4; v0++) {
        v1 &= Easy3DAnim_Update(&param0->unk_78[v0], FX32_ONE);
    }

    if (v1 == 1) {
        param0->unk_C8 = 0;
        Easy3DObject_SetVisible(&param0->unk_00, 0);
    }
}

void ov6_022486B4(UnkStruct_ov6_022486B4 *param0, Easy3DModel *param1, NNSFndAllocator *param2, void **param3)
{
    int v0;

    memset(param0, 0, sizeof(UnkStruct_ov6_022486B4));
    Easy3DObject_Init(&param0->unk_00, param1);

    for (v0 = 0; v0 < 4; v0++) {
        Easy3DAnim_LoadFromData(&param0->unk_78[v0], param1, param3[v0], param2);
        Easy3DObject_AddAnim(&param0->unk_00, &param0->unk_78[v0]);
    }

    Easy3DObject_SetVisible(&param0->unk_00, 0);
}

void ov6_02248700(UnkStruct_ov6_022486B4 *param0, NNSFndAllocator *param1)
{
    int v0;

    for (v0 = 0; v0 < 4; v0++) {
        Easy3DAnim_Release(&param0->unk_78[v0], param1);
    }

    memset(param0, 0, sizeof(UnkStruct_ov6_022486B4));
}

void ov6_02248728(UnkStruct_ov6_022487F8 *param0);

void ov6_02248798(UnkStruct_ov6_022487F8 *param0);

void ov6_022487E0(UnkStruct_ov6_022487F8 *param0);

void ov6_022487F8(UnkStruct_ov5_021D1BEC *param0, FieldSystem *fieldSystem, void *param2);

void ov6_0224889C(UnkStruct_ov5_021D1BEC *param0, FieldSystem *fieldSystem, void *param2);

void ov6_022488D8(UnkStruct_ov5_021D1BEC *param0, FieldSystem *fieldSystem, void *param2);

void ov6_02248914(UnkStruct_ov5_021D1BEC *param0, FieldSystem *fieldSystem, void *param2);

UnkStruct_ov5_021D1BEC *ov6_0224892C(FieldSystem *fieldSystem);

void ov6_02248940(UnkStruct_ov5_021D1BEC *param0);
