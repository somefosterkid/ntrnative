#include "global.h"
#include "sprite_resources_header.h"

#include "constants/heap.h"

#include "field/overlay_01_021FB878.h"

#include "bg_window.h"
#include "camera.h"
#include "obj_char_transfer.h"
#include "pm_string.h"
#include "unk_0200A090.h"
#include "overlay_91_unk_struct_ov115_02261_adc.h"
#include "unk_02013534.h"
#include "overlay_93_unk_struct_ov117_02261280_t.h"
#include "sprite.h"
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
typedef struct G3DPipelineBuffers G3DPipelineBuffers;
void SpriteTransfer_DeleteCharTransferTask(SpriteResource *resource);
void SpriteTransfer_DeletePlttTransferTask(SpriteResource *resource);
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

void ov91_0225F1E8(UnkStruct_ov115_02263130 *param0, UnkStruct_ov115_02261ADC *param1);
void ov91_0225F23C(UnkStruct_ov115_02263130 *param0);

void ov91_0225F1E8(UnkStruct_ov115_02263130 *param0, UnkStruct_ov115_02261ADC *param1) {
    {
        Sprite_Delete(param0->unk_34);
    }

    {
        SpriteTransfer_DeleteCharTransferTask(param0->unk_00[0]);
        SpriteTransfer_DeletePlttTransferTask(param0->unk_00[1]);
        DestroySingle2DGfxResObj(param1->unk_1AC[0], param0->unk_00[0]);
        DestroySingle2DGfxResObj(param1->unk_1AC[1], param0->unk_00[1]);
        DestroySingle2DGfxResObj(param1->unk_1AC[2], param0->unk_00[2]);
        DestroySingle2DGfxResObj(param1->unk_1AC[3], param0->unk_00[3]);
    }

    memset(param0, 0, sizeof(UnkStruct_ov115_02263130));
}

void ov91_0225F23C(UnkStruct_ov115_02263130 *param0) {
    {
        param0->unk_38 = 1;
        param0->unk_3A = 0;
        param0->unk_39 = 0;
    }

    Sprite_SetDrawFlag(param0->unk_34, 1);
}
