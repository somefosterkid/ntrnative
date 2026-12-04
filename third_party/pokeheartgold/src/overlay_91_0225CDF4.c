#include "global.h"
#include "overlay_91_unk_struct_ov115_02260be4.h"
#include "sprite.h"
#include "sprite_resources_header.h"

#include "error_handling.h"
#include "heap.h"
#include "overlay_91.h"
#include "constants/heap.h"
#include "field/overlay_01_021FB878.h"
#include "bg_window.h"
#include "camera.h"
#include "obj_char_transfer.h"
#include "pm_string.h"
#include "unk_0200A090.h"
#include "unk_020210A0.h"
#include "overlay_91_unk_struct_ov115_02261_c18.h"
#include "overlay_91_unk_struct_ov115_02261_adc.h"
#include "overlay_93_unk_struct_ov117_02261280_t.h"
#include "overlay_41_sprite_resource_collection.h"
#include "touch_pad_data_buffer.h"
#include "overlay_91_unk_struct_ov115_02260d78.h"

s32 InitializeTouchPadWithExternalBuffer(s32 *, s32, s32);





extern s32 ov91_022627C0;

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
void ov91_0225F1E8(UnkStruct_ov115_02263130 *param0, UnkStruct_ov115_02261ADC *param1);
void ov91_0225F66C(UnkStruct_ov115_02260D78 *param0);
void ov91_0225CE80(UnkStruct_ov115_02260D78 *param0);
void ov91_0225DC3C(const UnkStruct_ov115_02260D78 *param0, UnkStruct_ov115_02261C18 *param1);
void ov91_0225F508(UnkStruct_ov115_02260D78 *param0, enum HeapID heapID);
void ov91_0225F0C0(UnkStruct_ov115_02263130 *param0, UnkStruct_ov115_02261ADC *param1, enum HeapID heapID);
void ov91_0225F388(UnkStruct_ov115_022632C8 *param0);

UnkStruct_ov115_02260D78 *ov91_0225CDF4(enum HeapID heapID, s32 arg1, u32 arg2, u32 arg3, const UnkStruct_ov115_02262F50 *arg4) {
    u32 v0;
    UnkStruct_ov115_02260D78 *v1;

    v0 = arg3;
    v1 = Heap_Alloc(heapID, sizeof(UnkStruct_ov115_02260D78));
    memset(v1, 0, sizeof(UnkStruct_ov115_02260D78));
    v1->unk_04 = 1;
    v1->unk_08 = 0;
    v1->unk_0C = arg1;
    v1->unk_10 = arg2;
    v1->unk_14 = v0;
    v1->unk_877C = arg4;
    ov91_0225DC3C(v1, &v1->unk_19CC);
    ov91_0225F508(v1, heapID);
    ov91_0225F0C0(&v1->unk_878C, &v1->unk_1AB4, heapID);
    ov91_0225F388(&v1->unk_87CC);
    if (InitializeTouchPadWithExternalBuffer(&ov91_022627C0, 8, 4) != 1) {
        GF_AssertFail();
    }
    return v1;
}

void ov91_0225CE80(UnkStruct_ov115_02260D78 *param0) {
    u32 v0 = DisableTouchPad();
    ((v0 == 1) ? (void)0 : GF_AssertFail());

    ov91_0225F1E8(&param0->unk_878C, &param0->unk_1AB4);
    ov91_0225F66C(param0);
    Heap_Free(param0);
}
