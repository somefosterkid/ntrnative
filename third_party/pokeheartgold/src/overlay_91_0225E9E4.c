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

void ov91_0225E9E4(void *arg0, void *arg1);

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
u32 ov91_0225DE8C(const UnkStruct_ov115_02261C18 *param0, const VecFx32 *param1, const VecFx32 *param2, VecFx32 *param3);
void ov91_0225E3F4(UnkStruct_ov115_02260D78 *param0, UnkStruct_ov115_022622F8 *param1, u16 param2, u32 param3);
void ov91_0225E728(const UnkStruct_ov115_022622F8 *param0, VecFx32 *param1);
void ov91_0225EA54(UnkStruct_ov115_022622F8 *param0, const VecFx32 *param1);
void ov91_0225E9F4(UnkStruct_ov115_022622F8 *param0, UnkStruct_ov115_02260D78 *param1);
void ov91_0225EA54(UnkStruct_ov115_022622F8 *param0, const VecFx32 *param1);

void ov91_0225E9E4(void *arg0, void *arg1) {
    *(s8 *)arg0 = 3;
    *(s16 *)((u8 *)arg0 + 0x38) = 8;
    *(s16 *)((u8 *)arg0 + 0x3A) = (s16) * (s32 *)((u8 *)arg1 + 0x1C);
}

void ov91_0225E9F4(UnkStruct_ov115_022622F8 *param0, UnkStruct_ov115_02260D78 *param1) {
    VecFx32 v0;
    u32 v1;
    VecFx32 v2;

    ov91_0225E728(param0, &v0);
    v1 = ov91_0225DE8C(&param1->unk_19CC, &param0->unk_2C, &v0, &v2);
    ov91_0225EA54(param0, &v0);

    if ((v1 == 3) || (v1 == 1)) {
        ov91_0225EA54(param0, &v2);
    }

    param0->unk_02++;
    param0->unk_38--;

    if (param0->unk_38 <= 0) {
        ov91_0225E3F4(param1, param0, 1, param0->unk_3A);
    }
}

void ov91_0225EA54(UnkStruct_ov115_022622F8 *param0, const VecFx32 *param1) {
    VecFx32 v0;

    VEC_Add(&param0->unk_2C, param1, &param0->unk_2C);

    v0.y = 0;
    v0.x = param0->unk_2C.x;
    v0.z = param0->unk_2C.z;

    param0->unk_40 = VEC_Mag(&v0);
}
