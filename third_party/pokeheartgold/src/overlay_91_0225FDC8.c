#include "global.h"
#include "sprite.h"
#include "sprite_resources_header.h"

#include "constants/heap.h"

#include "field/overlay_01_021FB878.h"

#include "bg_window.h"
#include "obj_char_transfer.h"
#include "pm_string.h"
#include "sys_task.h"
#include "unk_0200A090.h"
#include "overlay_91_unk_struct_ov115_02261_adc.h"
#include "overlay_93_unk_struct_ov117_02261280_t.h"
#include "overlay_41_sprite_resource_collection.h"
#include "overlay_91_unk_struct_ov115_02260d78.h"

struct Camera;
struct TextOBJ;
struct G3DPipelineBuffers;
struct MsgData;
struct MessageFormat;
struct UnkStruct_02012744_t;
struct UnkStruct_02012B20_t;
struct UnkStruct_ov114_02025CAD4_t;
typedef struct UnkStruct_02012B20_t UnkStruct_02012B20;
void Camera_Delete(Camera *camera);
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
void Camera_PushLookAtToNNSGlb(void);

void ov91_0225FDC8(UnkStruct_ov115_02261ADC *param0);
void ov91_0225FDD8(void);

void ov91_0225FDC8(UnkStruct_ov115_02261ADC *param0) {
    Camera_Delete(param0->camera);
}

void ov91_0225FDD8(void) {
    Camera_PushLookAtToNNSGlb();
}
