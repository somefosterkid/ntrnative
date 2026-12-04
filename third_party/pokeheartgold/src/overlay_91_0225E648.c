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
void ov91_0225E67C(UnkStruct_ov115_022622F8 *param0, UnkStruct_ov115_02260D78 *param1);
void ov91_0225E400(UnkStruct_ov115_022622F8 *param0);
void ov91_02260754(UnkStruct_ov115_02261ADC *param0, const UnkStruct_ov115_022622F8 *param1);

void ov91_0225E648(UnkStruct_ov115_02260D78 *param0);
void ov91_0225E67C(UnkStruct_ov115_022622F8 *param0, UnkStruct_ov115_02260D78 *param1);
void ov91_0225E6B0(UnkStruct_ov115_02260D78 *param0);
BOOL ov91_0225E6D0(const UnkStruct_ov115_02260D78 *param0);
fx32 ov91_0225E6F8(const UnkStruct_ov115_022622F8 *param0);

void ov91_0225E648(UnkStruct_ov115_02260D78 *param0) {
    int v0;

    for (v0 = 0; v0 < 96; v0++) {
        if (param0->unk_4C[v0].unk_01 == 1) {
            param0->unk_4C[v0].unk_00 = 2;
        }

        ov91_0225E67C(&param0->unk_4C[v0], param0);
    }
}

void ov91_0225E67C(UnkStruct_ov115_022622F8 *param0, UnkStruct_ov115_02260D78 *param1) {
    if (param0->unk_01) {
        if ((param0->unk_00 == 3) && (param0->unk_04.unk_02 == 1)) {
            param0->unk_00 = 4;
        } else {
            ov91_0225E400(param0);
        }

        ov91_02260754(&param1->unk_1AB4, param0);
    }
}

void ov91_0225E6B0(UnkStruct_ov115_02260D78 *param0) {
    int v0;

    for (v0 = 0; v0 < 96; v0++) {
        if (param0->unk_4C[v0].unk_00 == 1) {
            param0->unk_4C[v0].unk_00 = 2;
        }
    }
}

BOOL ov91_0225E6D0(const UnkStruct_ov115_02260D78 *param0) {
    int v0;

    for (v0 = 0; v0 < 96; v0++) {
        if ((param0->unk_4C[v0].unk_00 == 1) || (param0->unk_4C[v0].unk_00 == 2) || (param0->unk_4C[v0].unk_00 == 5) || (param0->unk_4C[v0].unk_00 == 3)) {
            return 1;
        }
    }

    return 0;
}

fx32 ov91_0225E6F8(const UnkStruct_ov115_022622F8 *param0) {
    fx32 v0;

    v0 = param0->unk_04.unk_10 - FX_MulInline(0x670, param0->unk_02 * ((fx32)0x0000000000001000L));

    if (v0 < 0) {
        v0 = 0;
    }

    return v0;
}
