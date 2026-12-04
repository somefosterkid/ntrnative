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
#include "overlay_91_unk_struct_ov115_02261_adc.h"
#include "overlay_93_unk_struct_ov117_02261280_t.h"
#include "overlay_41_sprite_resource_collection.h"
#include "overlay_91_unk_struct_ov115_02261_c18.h"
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
void ov91_0225E09C(UnkStruct_ov115_02261C18 *param0, fx32 param1);
void ov91_0225E1E0(UnkStruct_ov115_02261C18 *param0, u16 param1);
void ov91_0225E1E4(UnkStruct_ov115_02261C18 *param0, fx32 param1);
void ov91_0226137C(UnkStruct_ov115_02261ADC *param0, fx32 param1);
void ov91_02261384(UnkStruct_ov115_02261ADC *param0, u16 param1);

void ov91_0225F010(UnkStruct_ov115_02260D78 *param0, const UnkStruct_ov115_02262DC4 *param1);
void ov91_0225F05C(const UnkStruct_ov115_02262F50 *param0, const UnkStruct_ov115_022612BC *param1, u32 param2, UnkStruct_ov115_02262DC4 *param3);

void ov91_0225F010(UnkStruct_ov115_02260D78 *param0, const UnkStruct_ov115_02262DC4 *param1) {
    ov91_0225E1E0(&param0->unk_19CC, param1->unk_04);
    ov91_0226137C(&param0->unk_1AB4, param1->unk_08);
    ov91_02261384(&param0->unk_1AB4, param1->unk_0C);
    ov91_0225E1E4(&param0->unk_19CC, param1->unk_10);
    ov91_0225E09C(&param0->unk_19CC, param1->unk_14);
}

void ov91_0225F05C(const UnkStruct_ov115_02262F50 *param0, const UnkStruct_ov115_022612BC *param1, u32 param2, UnkStruct_ov115_02262DC4 *param3) {
    u16 v0;
    s32 v1;

    ((param2 < param0->unk_00) ? (void)0 : GF_AssertFail());

    *param3 = param0->unk_04[param2];

    v0 = param3->unk_04;
    param3->unk_04 = v0;

    v0 = param3->unk_0C;
    param3->unk_0C = v0;

    if (param1->unk_00) {
        v1 = 6 - (param2 + 1);

        if (v1 < 0) {
            v1 = 0;
        }

        param3->unk_14 = param0->unk_04[v1].unk_14;
    }

    if (param1->unk_01) {
        param3->unk_04 = -param3->unk_04;
    }
}
