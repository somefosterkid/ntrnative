#include "global.h"
#include "sprite_resources_header.h"

#include "constants/heap.h"

#include "struct_defs/resdat_narc_structs.h"

#include "field/overlay_01_021FB878.h"

#include "bg_window.h"
#include "camera.h"
#include "filesystem.h"
#include "gf_3d_loader.h"
#include "gf_3d_vramman.h"
#include "message_format.h"
#include "msgdata.h"
#include "obj_char_transfer.h"
#include "pm_string.h"
#include "unk_0200A090.h"
#include "overlay_91_unk_struct_ov115_02261_c18.h"
#include "overlay_91_unk_struct_ov115_02261_adc.h"
#include "overlay_93_unk_struct_ov117_02261280_t.h"
#include "touch_pad_data_buffer.h"
#include "overlay_91_unk_struct_ov115_02260d78.h"

struct TextOBJ;

struct SpriteList;

struct UnkStruct_02012744_t;

struct UnkStruct_02012B20_t;

struct UnkStruct_ov114_02025CAD4_t;

struct UnkStruct_ov115_02260D78_t;

typedef u16 charcode_t;

typedef struct UnkStruct_02012B20_t UnkStruct_02012B20;

enum RotationAxis {
    ROTATION_AXIS_X = 0,
    ROTATION_AXIS_Y,
    ROTATION_AXIS_Z,
    ROTATION_AXIS_COUNT
};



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



void ov91_0225E2E4(UnkStruct_ov115_02260D78 *param0, const UnkStruct_ov115_02262134 *param1, u32 param2);

void ov91_02260400(s16 param0, s16 param1, VecFx32 *param2);

void ov91_0226045C(const VecFx32 *param0, VecFx32 *param1, u32 param2, u32 param3);

void ov91_0225D500(UnkStruct_ov115_02260D78 *param0, u16 param1, u16 param2, u16 param3, u16 param4, u32 param5);

void ov91_0225D500(UnkStruct_ov115_02260D78 *param0, u16 param1, u16 param2, u16 param3, u16 param4, u32 param5) {
    UnkStruct_ov115_02262134 v0;
    NNSG2dSVec2 v1;
    BOOL v4 = 0;
    fx32 v5;

    v0.unk_00 = param0->unk_14;
    v0.unk_02 = 0;
    v1.x = (param1 - param3) / 2;
    v1.y = (param2 - param4) / 2;
    v0.unk_04.x = v1.x << 12;
    v0.unk_04.z = v1.y << 12;
    v0.unk_04.y = 0;
    v5 = VEC_Mag(&v0.unk_04);

    if (v5 > (0x8000 + 0x16200)) {
        VEC_Normalize(&v0.unk_04, &v0.unk_04);
        v0.unk_04.x = FX_MulInline(v0.unk_04.x, 0x8000 + 0x16200);
        v0.unk_04.z = FX_MulInline(v0.unk_04.z, 0x8000 + 0x16200);
    }

    v0.unk_04.y = 0x26000;
    v0.unk_10 = VEC_Mag(&v0.unk_04);
    v0.unk_10 = FX_MulInline(v0.unk_10, ((fx32)(((0.6) > 0) ? ((0.6) * (1 << 12) + 0.5f) : ((0.6) * (1 << 12) - 0.5f))));

    VEC_Normalize(&v0.unk_04, &v0.unk_04);
    ov91_02260400(param3, param4, &v0.unk_14);

    v0.unk_14.y = ((fx32)(((0) > 0) ? ((0) * (1 << 12) + 0.5f) : ((0) * (1 << 12) - 0.5f)));

    ov91_0226045C(&v0.unk_14, &v0.unk_14, v0.unk_00, param0->unk_10);
    ov91_0226045C(&v0.unk_04, &v0.unk_04, v0.unk_00, param0->unk_10);

    v0.unk_24 = 0;

    ov91_0225E2E4(param0, &v0, param5);
}
