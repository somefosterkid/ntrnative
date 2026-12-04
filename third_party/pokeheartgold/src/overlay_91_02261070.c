#include "global.h"
#include "sprite.h"
#include "sprite_resources_header.h"

#include "constants/heap.h"

#include "field/overlay_01_021FB878.h"

#include "bg_window.h"
#include "camera.h"
#include "error_handling.h"
#include "obj_char_transfer.h"
#include "pm_string.h"
#include "unk_0200A090.h"
#include "overlay_91.h"
#include "overlay_91_unk_struct_ov115_02261_adc.h"
#include "overlay_93_unk_struct_ov117_02261280_t.h"
#include "overlay_41_sprite_resource_collection.h"
#include "unk_02018000.h"
#include "overlay_91_unk_struct_ov115_02260d78.h"

struct TextOBJ;

struct G3DPipelineBuffers;

struct MsgData;

struct MessageFormat;

struct UnkStruct_02012744_t;

struct UnkStruct_02012B20_t;

struct UnkStruct_ov114_02025CAD4_t;

typedef struct UnkStruct_02012B20_t UnkStruct_02012B20;

enum RotationAxis {
    ROTATION_AXIS_X = 0,
    ROTATION_AXIS_Y,
    ROTATION_AXIS_Z,
    ROTATION_AXIS_COUNT
};

void sub_02018068(Field3dModel *model);

void sub_020180F8(Field3DModelAnimation *anim, NNSFndAllocator *allocator);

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

void ov91_02261070(UnkStruct_ov115_02264FA0 *param0, UnkStruct_ov115_02261ADC *param1, NNSFndAllocator *param2);

void ov91_02261070(UnkStruct_ov115_02264FA0 *param0, UnkStruct_ov115_02261ADC *param1, NNSFndAllocator *param2) {
    int v0;

    for (v0 = 0; v0 < 3; v0++) {
        sub_020180F8(&param0->unk_198[v0], param2);
    }

    for (v0 = 0; v0 < 3; v0++) {
        sub_02018068(&param0->unk_168[v0]);
    }
}

void sub_02018124(Field3DModelAnimation *anim, fx32 frameDelta);

void sub_02018198(Field3DModelAnimation *anim, fx32 frame);

void sub_020181EC(Field3dObject *obj);

void ov91_022610A8(UnkStruct_ov115_02264FA0 *param0);

void ov91_022610A8(UnkStruct_ov115_02264FA0 *param0) {
    int v0;

    sub_02018124(&param0->unk_198[0], param0->unk_1D4);

    if (param0->unk_1D8) {
        switch (param0->unk_1D9) {
        case 0:

            if ((param0->unk_1DC + param0->unk_1E0) < (FX32_CONST(51))) {
                param0->unk_1DC += param0->unk_1E0;
            } else {
                param0->unk_1DC = 0;
            }

            if ((param0->unk_1E0 + (FX32_CONST(0.10))) <= (FX32_CONST(2.30))) {
                param0->unk_1E0 += (FX32_CONST(0.10));
            } else {
                param0->unk_1E0 = (FX32_CONST(2.30));
                param0->unk_1DA = 24;
                param0->unk_1D9++;
            }
            break;
        case 1:
            if ((param0->unk_1DC + param0->unk_1E0) < (FX32_CONST(51))) {
                param0->unk_1DC += param0->unk_1E0;
            } else {
                param0->unk_1DC = 0;
            }

            param0->unk_1DA--;

            if (param0->unk_1DA <= 0) {
                param0->unk_1D9++;
                param0->unk_1DC = (FX32_CONST(51));
            }
            break;
        case 2:
            if ((param0->unk_1DC + (FX32_CONST(1.0))) < (FX32_CONST(100))) {
                param0->unk_1DC += (FX32_CONST(1.0));
            } else {
                param0->unk_1DC = (FX32_CONST(51));
            }
            break;
        default:
            GF_ASSERT(FALSE);
            break;
        }

        sub_02018198(&param0->unk_198[1], param0->unk_1DC);
        sub_02018198(&param0->unk_198[2], param0->unk_1DC);
    }

    for (v0 = 0; v0 < 3; v0++) {
        sub_020181EC(&param0->unk_00[v0]);
    }
}

void ov91_022611D0(UnkStruct_ov115_02264FA0 *arg0) {
    sub_020182A0(&arg0->unk_00[0], 0);
    sub_020182A0(&arg0->unk_00[1], 1);
    arg0->unk_1DC = 0;
    arg0->unk_1E0 = 0x1000;
    arg0->unk_1D8 = 1;
    arg0->unk_1D9 = 0;
}

void ov91_02261200(void *arg0, s32 arg1) {
    *((s32 *)&((UnkStruct_ov115_02264FA0 *)arg0)->unk_1D4) = arg1;
}
