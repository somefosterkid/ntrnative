#include "global.h"
#include "sprite.h"
#include "sprite_resources_header.h"
#include "constants/heap.h"
#include "field/overlay_01_021FB878.h"
#include "bg_window.h"
#include "camera.h"
#include "obj_char_transfer.h"
#include "pm_string.h"
#include "unk_0200A090.h"
#include "overlay_91_unk_struct_ov115_02261_c18.h"
#include "overlay_91_unk_struct_ov115_02261_adc.h"
#include "overlay_93_unk_struct_ov117_02261280_t.h"
#include "overlay_41_sprite_resource_collection.h"
#include "touch_pad_data_buffer.h"
#include "overlay_91_unk_struct_ov115_02260d78.h"

u16 ov91_0225E1FC(UnkStruct_ov115_02261C18 *param0, s32 param1, s32 param2);

struct TextOBJ;
struct G3DPipelineBuffers;
struct MsgData;
struct MessageFormat;
struct PlayerProfile;
struct UnkStruct_02012744_t;
struct UnkStruct_02012B20_t;
struct UnkStruct_ov114_02025CAD4_t;
struct UnkStruct_ov115_02260D78_t;
typedef struct {
    u16 unk_00;
    u16 unk_02;
    VecFx16 unk_04;
    VecFx16 unk_0A;
    fx16 unk_10;
    s8 unk_12;
    u8 unk_13;
} UnkStruct_ov115_02265AD0;
typedef struct UnkStruct_02012B20_t UnkStruct_02012B20;
enum RotationAxis {
    ROTATION_AXIS_X = 0,
    ROTATION_AXIS_Y,
    ROTATION_AXIS_Z,
    ROTATION_AXIS_COUNT
};
typedef struct G3DPipelineBuffers G3DPipelineBuffers;
typedef struct {
    Field3dModel unk_00[5];
    Field3dModel unk_50;
    SpriteResource *unk_60[4];
    SpriteResourcesHeader unk_70;
} UnkStruct_ov115_02264A40;
typedef struct {
    Sprite *unk_00;
    Field3dObject unk_04;
    Field3dObject unk_7C;
    BOOL unk_F4;
    const UnkStruct_ov115_022622F8 *unk_F8;
    u16 unk_FC;
    u16 unk_FE;
    u16 unk_100;
    u16 unk_102;
    s16 unk_104;
} UnkStruct_ov115_022647A0;
typedef struct {
    u32 unk_00;
    u32 unk_04;
    UnkStruct_ov115_02261304 unk_08;
} UnkStruct_ov115_02261ADC_sub1;
void ov91_0225E400(UnkStruct_ov115_022622F8 *param0);
void ov91_02260728(UnkStruct_ov115_02261ADC *param0, const UnkStruct_ov115_022622F8 *param1, u32 param2, u32 param3);
void ov91_02260754(UnkStruct_ov115_02261ADC *param0, const UnkStruct_ov115_022622F8 *param1);
void ov91_0225E23C(const UnkStruct_ov115_02262134 *param0, UnkStruct_ov115_02265AD0 *param1);
void ov91_0225E294(const UnkStruct_ov115_02265AD0 *param0, UnkStruct_ov115_02262134 *param1);
void ov91_0225E2E4(UnkStruct_ov115_02260D78 *param0, const UnkStruct_ov115_02262134 *param1, u32 param2);

u16 ov91_0225E1FC(UnkStruct_ov115_02261C18 *param0, s32 param1, s32 param2) {
    s32 v0;

    v0 = (s32)(0x638E * ((u32)(param1 - 0x2EE) % 50U)) / 50;
    if (v0 > 0x31C7) {
        v0 = 0x31C7 - (v0 % 12743);
    }
    return (u16)(v0 + 0xE38);
}

void ov91_0225E23C(const UnkStruct_ov115_02262134 *param0, UnkStruct_ov115_02265AD0 *param1) {
    param1->unk_00 = param0->unk_00;
    param1->unk_02 = param0->unk_02;
    param1->unk_04.x = param0->unk_04.x;
    param1->unk_04.y = param0->unk_04.y;
    param1->unk_04.z = param0->unk_04.z;
    param1->unk_10 = FX_MulInline(param0->unk_10, ((fx32)(((0.16) > 0) ? ((0.16) * (1 << 12) + 0.5f) : ((0.16) * (1 << 12) - 0.5f))));
    param1->unk_0A.x = param0->unk_14.x >> 12;
    param1->unk_0A.y = param0->unk_14.y >> 12;
    param1->unk_0A.z = param0->unk_14.z >> 12;
    param1->unk_12 = param0->unk_20;
    param1->unk_13 = param0->unk_24;
}

void ov91_0225E294(const UnkStruct_ov115_02265AD0 *param0, UnkStruct_ov115_02262134 *param1) {
    param1->unk_00 = param0->unk_00;
    param1->unk_02 = param0->unk_02;
    param1->unk_04.x = param0->unk_04.x;
    param1->unk_04.y = param0->unk_04.y;
    param1->unk_04.z = param0->unk_04.z;
    param1->unk_10 = FX_Div(param0->unk_10, ((fx32)(((0.16) > 0) ? ((0.16) * (1 << 12) + 0.5f) : ((0.16) * (1 << 12) - 0.5f))));
    param1->unk_14.x = param0->unk_0A.x << 12;
    param1->unk_14.y = param0->unk_0A.y << 12;
    param1->unk_14.z = param0->unk_0A.z << 12;
    param1->unk_24 = param0->unk_13;
}

void ov91_0225E2E4(UnkStruct_ov115_02260D78 *param0, const UnkStruct_ov115_02262134 *param1, u32 param2) {
    int v0;

    for (v0 = 0; v0 < 96; v0++) {
        if (param0->unk_4C[v0].unk_00 == 0) {
            param0->unk_4C[v0].unk_04 = *param1;
            param0->unk_4C[v0].unk_00 = param2;
            param0->unk_4C[v0].unk_2C = param1->unk_14;
            param0->unk_4C[v0].unk_02 = 0;
            param0->unk_4C[v0].unk_3C = 0;

            ov91_02260728(&param0->unk_1AB4, &param0->unk_4C[v0], param0->unk_10, param0->unk_14);

            return;
        }
    }

    if (param2 == 1) {
        for (v0 = 0; v0 < 96; v0++) {
            if ((param0->unk_4C[v0].unk_00 == 2) || (param0->unk_4C[v0].unk_00 == 5)) {
                ov91_02260754(&param0->unk_1AB4, &param0->unk_4C[v0]);
                ov91_0225E400(&param0->unk_4C[v0]);

                param0->unk_4C[v0].unk_04 = *param1;
                param0->unk_4C[v0].unk_00 = param2;
                param0->unk_4C[v0].unk_2C = param1->unk_14;
                param0->unk_4C[v0].unk_02 = 0;
                param0->unk_4C[v0].unk_3C = 0;

                ov91_02260728(&param0->unk_1AB4, &param0->unk_4C[v0], param0->unk_10, param0->unk_14);

                return;
            }
        }

        ((0) ? (void)0 : GF_AssertFail());
    }
}
