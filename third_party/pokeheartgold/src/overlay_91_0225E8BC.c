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

struct TextOBJ;
struct G3DPipelineBuffers;
struct MsgData;
struct MessageFormat;
struct PlayerProfile;
struct UnkStruct_02012744_t;
struct UnkStruct_02012B20_t;
struct UnkStruct_ov114_02025CAD4_t;
struct UnkStruct_ov115_02260D78_t;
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
BOOL ov91_0225DFB0(const UnkStruct_ov115_02261C18 *param0, const VecFx32 *param1);
void ov91_0225E3F4(UnkStruct_ov115_02260D78 *param0, UnkStruct_ov115_022622F8 *param1, u16 param2, u32 param3);
void ov91_0225E728(const UnkStruct_ov115_022622F8 *param0, VecFx32 *param1);
void ov91_0225E7C4(UnkStruct_ov115_022622F8 *param0, UnkStruct_ov115_02260D78 *param1, BOOL param2);
void ov91_0225E7E8(UnkStruct_ov115_022622F8 *param0, UnkStruct_ov115_02260D78 *param1, BOOL param2, fx32 param3, BOOL param4);
BOOL ov91_0225E990(const UnkStruct_ov115_022622F8 *param0);
BOOL ov91_0225E9C0(UnkStruct_ov115_022622F8 *param0);
void ov91_0225EA54(UnkStruct_ov115_022622F8 *param0, const VecFx32 *param1);

void ov91_0225E8BC(UnkStruct_ov115_022622F8 *param0, UnkStruct_ov115_02260D78 *param1);
BOOL ov91_0225E990(const UnkStruct_ov115_022622F8 *param0);
BOOL ov91_0225E9AC(const UnkStruct_ov115_022622F8 *param0);
BOOL ov91_0225E9C0(UnkStruct_ov115_022622F8 *param0);

void ov91_0225E8BC(UnkStruct_ov115_022622F8 *param0, UnkStruct_ov115_02260D78 *param1) {
    VecFx32 v0;
    BOOL v1;
    BOOL v2 = 0;
    fx32 v3;

    if (param0->unk_00 != 5) {
        return;
    }

    v3 = param0->unk_2C.y;

    ov91_0225E728(param0, &v0);
    ov91_0225EA54(param0, &v0);

    param0->unk_02++;

    v1 = ov91_0225DFB0(&param1->unk_19CC, &param0->unk_2C);

    if (v1 == 1) {
        ov91_0225E7C4(param0, param1, 1);
    } else {
        if (param0->unk_2C.y <= ((fx32)(((-50) > 0) ? ((-50) * (1 << 12) + 0.5f) : ((-50) * (1 << 12) - 0.5f)))) {
            v1 = ov91_0225E990(param0);

            if (v1 == 0) {
                if (v3 <= ((fx32)(((-50) > 0) ? ((-50) * (1 << 12) + 0.5f) : ((-50) * (1 << 12) - 0.5f)))) {
                    v2 = 1;
                } else {
                    ov91_0225E7C4(param0, param1, 0);
                }
            } else if (param0->unk_2C.y <= ((fx32)(((-100) > 0) ? ((-100) * (1 << 12) + 0.5f) : ((-100) * (1 << 12) - 0.5f)))) {
                v2 = 1;
            }

            if (param0->unk_04.unk_10 <= 0x2000) {
                v2 = 1;
            }
        } else {
            v1 = ov91_0225E9C0(param0);

            if (v1 == 1) {
                VEC_Subtract(&param0->unk_2C, &v0, &param0->unk_2C);
                ov91_0225E7E8(param0, param1, 1, ((fx32)(((0.250f) > 0) ? ((0.250f) * (1 << 12) + 0.5f) : ((0.250f) * (1 << 12) - 0.5f))), 0);
            }
        }
    }

    if (param0->unk_04.unk_10 <= 0x1000) {
        v2 = 1;
    }

    if (v2 == 1) {
        ov91_0225E3F4(param1, param0, 0, param1->unk_1C);
    }
}

BOOL ov91_0225E990(const UnkStruct_ov115_022622F8 *param0) {
    if ((param0->unk_40 >= ((fx32)(((188) > 0) ? ((188) * (1 << 12) + 0.5f) : ((188) * (1 << 12) - 0.5f)))) && (param0->unk_40 <= ((fx32)(((240) > 0) ? ((240) * (1 << 12) + 0.5f) : ((240) * (1 << 12) - 0.5f))))) {
        return 1;
    }

    return 0;
}

BOOL ov91_0225E9AC(const UnkStruct_ov115_022622F8 *param0) {
    if (param0->unk_40 <= ((fx32)(((120) > 0) ? ((120) * (1 << 12) + 0.5f) : ((120) * (1 << 12) - 0.5f)))) {
        return 1;
    }

    return 0;
}

BOOL ov91_0225E9C0(UnkStruct_ov115_022622F8 *param0) {
    if (param0->unk_40 >= ((fx32)(((240) > 0) ? ((240) * (1 << 12) + 0.5f) : ((240) * (1 << 12) - 0.5f)))) {
        if (param0->unk_3C == 1) {
            return 1;
        }
    } else if (param0->unk_3C == 0) {
        param0->unk_3C = 1;
    }

    return 0;
}
