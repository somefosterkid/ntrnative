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



extern const u32 ov91_02261C34[3];

u32 ov91_0225D600(UnkStruct_ov115_02260D78 *param0);

u32 ov91_0225D600(UnkStruct_ov115_02260D78 *param0) {
    u8 v0;
    u32 v1;

    if (param0->unk_1C >= 3) {
        v0 = 3 - 1;
    } else {
        v0 = param0->unk_1C;
    }

    v1 = ov91_02261C34[v0];

    if (param0->unk_00 == 2) {
        v1 *= 3;
    }

    return v1;
}
