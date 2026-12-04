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
void ov91_0225E45C(UnkStruct_ov115_02260D78 *param0, UnkStruct_ov115_022622F8 *param1);
void ov91_0225E8BC(UnkStruct_ov115_022622F8 *param0, UnkStruct_ov115_02260D78 *param1);
void ov91_0225E9F4(UnkStruct_ov115_022622F8 *param0, UnkStruct_ov115_02260D78 *param1);
void ov91_0225E400(UnkStruct_ov115_022622F8 *param0);
void ov91_0225E40C(UnkStruct_ov115_02260D78 *param0);

void ov91_0225E3F4(UnkStruct_ov115_02260D78 *param0, UnkStruct_ov115_022622F8 *param1, u16 param2, u32 param3);

void ov91_0225E3F4(UnkStruct_ov115_02260D78 *param0, UnkStruct_ov115_022622F8 *param1, u16 param2, u32 param3) {
    param1->unk_01 = 1;
    param1->unk_04.unk_02 = param2;
    param1->unk_04.unk_20 = param3;
}

void ov91_0225E400(UnkStruct_ov115_022622F8 *param0) {
    memset(param0, 0, sizeof(UnkStruct_ov115_022622F8));
}

void ov91_0225E40C(UnkStruct_ov115_02260D78 *param0) {
    int v0;

    for (v0 = 0; v0 < 96; v0++) {
        if ((param0->unk_4C[v0].unk_00 == 1) || (param0->unk_4C[v0].unk_00 == 2)) {
            ov91_0225E45C(param0, &param0->unk_4C[v0]);
        } else if (param0->unk_4C[v0].unk_00 == 5) {
            ov91_0225E8BC(&param0->unk_4C[v0], param0);
        } else if (param0->unk_4C[v0].unk_00 == 3) {
            ov91_0225E9F4(&param0->unk_4C[v0], param0);
        }
    }
}
