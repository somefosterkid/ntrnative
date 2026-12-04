#include "global.h"
#include "sprite.h"
#include "g2d_renderer.h"
#include "sprite_resources_header.h"

#include "constants/heap.h"

#include "field/overlay_01_021FB878.h"

#include "bg_window.h"
#include "camera.h"
#include "obj_char_transfer.h"
#include "pm_string.h"
#include "unk_02005D10.h"
#include "unk_0200A090.h"
#include "overlay_91.h"
#include "player_data.h"
#include "unk_02013534.h"
#include "overlay_93_unk_struct_ov117_02261280_t.h"
#include "overlay_41_sprite_resource_collection.h"
#include "touch_pad_data_buffer.h"
#include "overlay_91_unk_struct_ov115_02261_c18.h"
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

u32 ov91_0225D600(UnkStruct_ov115_02260D78 *param0);

void ov91_0225D694(UnkStruct_ov115_02261574 *param0, u32 param1, u32 param2, int param3);

u32 ov91_0225DE8C(const UnkStruct_ov115_02261C18 *param0, const VecFx32 *param1, const VecFx32 *param2, VecFx32 *param3);

BOOL ov91_0225DFB0(const UnkStruct_ov115_02261C18 *param0, const VecFx32 *param1);

void ov91_0225E3F4(UnkStruct_ov115_02260D78 *param0, UnkStruct_ov115_022622F8 *param1, u16 param2, u32 param3);

void ov91_0225E728(const UnkStruct_ov115_022622F8 *param0, VecFx32 *param1);

void ov91_0225E7C4(UnkStruct_ov115_022622F8 *param0, UnkStruct_ov115_02260D78 *param1, BOOL param2);

void ov91_0225E7E8(UnkStruct_ov115_022622F8 *param0, UnkStruct_ov115_02260D78 *param1, BOOL param2, fx32 param3, BOOL param4);

BOOL ov91_0225E990(const UnkStruct_ov115_022622F8 *param0);

BOOL ov91_0225E9C0(UnkStruct_ov115_022622F8 *param0);

void ov91_0225E9E4(UnkStruct_ov115_022622F8 *param0, UnkStruct_ov115_02260D78 *param1);

void ov91_0225EA54(UnkStruct_ov115_022622F8 *param0, const VecFx32 *param1);

void ov91_02261808(UnkStruct_ov115_02265788 *param0, UnkStruct_ov115_02261ADC *param1, u32 param2);

void ov91_02261890(UnkStruct_ov115_02265788 *param0);

void ov91_022618B0(UnkStruct_ov115_02265788 *param0, UnkStruct_ov115_02261ADC *param1, u32 param2);

void ov91_0225E45C(UnkStruct_ov115_02260D78 *param0, UnkStruct_ov115_022622F8 *param1);

void ov91_0225E45C(UnkStruct_ov115_02260D78 *param0, UnkStruct_ov115_022622F8 *param1) {
    VecFx32 v0;
    u32 v1;
    VecFx32 v2;
    BOOL v3;
    fx32 v4;
    u32 v5;

    if ((param1->unk_00 != 1) && (param1->unk_00 != 2)) {
        return;
    }

    v4 = param1->unk_2C.y;
    v5 = param1->unk_00;

    ov91_0225E728(param1, &v0);

    if (param1->unk_00 == 1) {
        v1 = ov91_0225DE8C(&param0->unk_19CC, &param1->unk_2C, &v0, &v2);
    } else {
        v1 = 0;
    }

    ov91_0225EA54(param1, &v0);

    if ((v1 == 3) || (v1 == 1)) {
        ov91_0225EA54(param1, &v2);
    }

    param1->unk_02++;

    if (v1 == 1) {
        param0->unk_18 += ov91_0225D600(param0);

        if (param0->unk_18 > 99999) {
            param0->unk_18 = 99999;
        }

        switch (param0->unk_1C) {
        case 0:
            PlaySE(1410);
            PlaySE(1411);
            break;
        case 1:
            PlaySE(1410);
            PlaySE(1412);
            break;
        default:
            PlaySE(1410);
            PlaySE(1413);
            break;
        }

        ov91_0225E9E4(param1, param0);
        ov91_0225D694(&param0->unk_1AB4.unk_3E8, param0->unk_14, param0->unk_1C, param0->unk_00);

        if (param0->unk_1C < 99) {
            param0->unk_1C++;
        }

        if (param0->unk_1C == 3) {
            ov91_02261808(&param0->unk_1AB4.unk_6B1C, &param0->unk_1AB4, param0->unk_1C);
        } else {
            ov91_022618B0(&param0->unk_1AB4.unk_6B1C, &param0->unk_1AB4, param0->unk_1C);
        }
    } else {
        v3 = 0;
        v1 = ov91_0225DFB0(&param0->unk_19CC, &param1->unk_2C);

        if (v1 == 1) {
            v3 = 1;

            if (v5 == 1) {
                PlaySE(1826);
            }

            ov91_0225E7C4(param1, param0, 1);
        } else if (param1->unk_2C.y <= ((fx32)(((-50) > 0) ? ((-50) * (1 << 12) + 0.5f) : ((-50) * (1 << 12) - 0.5f)))) {
            v1 = ov91_0225E990(param1);

            if (v1 == 0) {
                v3 = 1;

                if (v4 <= ((fx32)(((-50) > 0) ? ((-50) * (1 << 12) + 0.5f) : ((-50) * (1 << 12) - 0.5f)))) {
                    ov91_0225E3F4(param0, param1, 0, param0->unk_1C);
                } else {
                    ov91_0225E7C4(param1, param0, 0);
                }
            } else if (param1->unk_2C.y <= ((fx32)(((0.250f) > 0) ? ((0.250f) * (1 << 12) + 0.5f) : ((0.250f) * (1 << 12) - 0.5f)))) {
                v3 = 1;
                ov91_0225E3F4(param0, param1, 0, param0->unk_1C);
            }
        } else {
            v1 = ov91_0225E9C0(param1);

            if (v1 == 1) {
                v3 = 1;

                VEC_Subtract(&param1->unk_2C, &v0, &param1->unk_2C);
                ov91_0225E7E8(param1, param0, 1, ((fx32)(((0.250f) > 0) ? ((0.250f) * (1 << 12) + 0.5f) : ((0.250f) * (1 << 12) - 0.5f))), 0);
            }
        }

        if ((v3 == 1) && (v5 == 1)) {
            param0->unk_1C = 0;
            ov91_02261890(&param0->unk_1AB4.unk_6B1C);
        }
    }
}

void ov91_0225E67C(UnkStruct_ov115_022622F8 *param0, UnkStruct_ov115_02260D78 *param1);

void ov91_0225E62C(UnkStruct_ov115_02260D78 *arg0) {
    s32 v0;
    UnkStruct_ov115_022622F8 *v1;

    v0 = 0;
    v1 = &arg0->unk_4C[0];
    do {
        ov91_0225E67C(v1, arg0);
        v0 += 1;
        v1++;
    } while (v0 < 0x60);
}
