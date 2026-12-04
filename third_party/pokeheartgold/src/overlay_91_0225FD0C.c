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

struct FontOAM;
struct G3DPipelineBuffers;
struct MsgData;
struct StringTemplate;
struct UnkStruct_02012744_t;
struct UnkStruct_02012B20_t;
struct UnkStruct_ov114_02025CAD4_t;
typedef struct FontOAM FontOAM;
typedef struct UnkStruct_02012744_t UnkStruct_02012744;
typedef struct UnkStruct_02012B20_t UnkStruct_02012B20;
typedef struct UnkStruct_ov114_02025CAD4_t UnkStruct_ov114_0225CAD4;
enum RotationAxis {
    ROTATION_AXIS_X = 0,
    ROTATION_AXIS_Y,
    ROTATION_AXIS_Z,
    ROTATION_AXIS_COUNT
};
typedef struct Easy3DObject {
    NNSG3dRenderObj renderObj;
    VecFx32 position;
    VecFx32 scale;
    BOOL visible;
    u16 rotation[ROTATION_AXIS_COUNT];
    u8 padding_76[2];
} Easy3DObject;
typedef struct G3DPipelineBuffers G3DPipelineBuffers;
void DestroyMsgData(struct MsgData *loader);
typedef struct StringTemplate StringTemplate;
void MessageFormat_Delete(StringTemplate *template);
void ov91_0225FD0C(UnkStruct_ov115_02261ADC *param0);

void ov91_0225FD0C(UnkStruct_ov115_02261ADC *param0) {
    String_Delete(param0->unk_10);
    String_Delete(param0->unk_0C);
    DestroyMsgData(param0->unk_08);
    MessageFormat_Delete(param0->unk_04);
}
