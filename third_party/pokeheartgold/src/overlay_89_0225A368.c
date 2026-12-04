#include "global.h"

#include "font.h"
#include "field/overlay_01_021FB878.h"
#include "bg_window.h"
#include "camera.h"
#include "filesystem.h"
#include "obj_char_transfer.h"
#include "palette.h"
#include "pm_string.h"
#include "save.h"
#include "sprite.h"
#include "sprite_system.h"
#include "sys_task.h"
#include "overlay_89_unk_struct_ov113_0225_dbcc_t.h"
#include "overlay_93_unk_struct_ov117_02261280_t.h"
#include "yes_no_prompt.h"

void ov89_0225A368(String *arg0, enum Font arg1, s32 *arg2, s32 *arg3);

struct TextOBJ;
struct G3DPipelineBuffers;
struct MsgData;
struct MessageFormat;
struct UnkStruct_02012744_t;
struct UnkStruct_ov113_0225DBCC_t;
struct UnkStruct_ov113_0225E6B8_t;
struct UnkStruct_ov66_0222DFF8_t;
struct YesNoPrompt;
typedef struct UnkStruct_ov113_0225DBCC_t UnkStruct_ov113_0225DBCC;
typedef struct {
    BOOL unk_00;
    s32 unk_04;
} UnkStruct_ov113_022607EC;
typedef struct {
    u16 unk_00;
    u16 unk_02;
    u32 unk_04;
    u8 unk_08;
    u8 unk_09;
    u8 unk_0A;
    u8 unk_0B;
} UnkStruct_ov113_02260818;
typedef struct {
    WiFiPlazaSystem *unk_00;
    u8 unk_04;
    u8 padding_05[3];
} UnkStruct_ov66_0223127C;
typedef struct UnkStruct_ov113_0225E6B8_t UnkStruct_ov113_0225E6B8;
typedef struct {
    fx32 unk_00;
    s16 unk_04;
    u8 unk_06;
    u8 unk_07;
} UnkStruct_ov113_0225FE30;
typedef struct {
    VecFx32 unk_00;
    u8 unk_0C;
    u8 unk_0D;
    u8 unk_0E;
    u8 unk_0F;
} UnkStruct_ov113_0225FEE0;
typedef struct {
    CameraAngle cameraAngle;
    s32 unk_08;
    s16 unk_0C;
    u8 unk_0E;
    u8 unk_0F;
} UnkStruct_ov113_0225FF8C;
typedef struct {
    CameraAngle cameraAngle;
    s32 unk_08;
    s16 unk_0C;
    u8 unk_0E;
    u8 unk_0F;
} UnkStruct_ov113_02260064;
typedef struct {
    CameraAngle cameraAngle;
    s32 unk_08;
    s16 unk_0C;
    u8 unk_0E;
    u8 unk_0F;
} UnkStruct_ov113_0226013C;
typedef struct {
    CameraAngle cameraAngle;
    fx32 unk_08;
    u8 unk_0C;
    u8 unk_0D;
    u8 unk_0E[2];
} UnkStruct_ov113_02260218;
typedef struct {
    fx32 unk_00;
    s16 unk_04;
    u8 unk_06;
    u8 unk_07;
} UnkStruct_ov113_022602E4;
typedef struct {
    VecFx32 unk_00;
    VecFx32 unk_0C;
    fx32 unk_18;
    u8 unk_1C;
    u8 unk_1D;
    u8 unk_1E[2];
} UnkStruct_ov113_02260394;
typedef struct {
    VecFx32 unk_00;
    VecFx32 unk_0C;
    fx32 unk_18;
    u8 unk_1C;
    u8 unk_1D;
    u8 unk_1E[2];
} UnkStruct_ov113_0226046C;
typedef struct {
    CameraAngle cameraAngle;
    s32 unk_08;
    s16 unk_0C;
    u8 unk_0E;
    u8 unk_0F;
} UnkStruct_ov113_02260544;
typedef struct {
    UnkStruct_ov113_0225FE30 unk_00;
    UnkStruct_ov113_0225FEE0 unk_08;
    UnkStruct_ov113_0225FF8C unk_18;
    UnkStruct_ov113_02260064 unk_28;
    UnkStruct_ov113_0226013C unk_38;
    UnkStruct_ov113_02260218 unk_48;
    UnkStruct_ov113_022602E4 unk_58;
    UnkStruct_ov113_02260394 unk_60;
    UnkStruct_ov113_0226046C unk_80;
    UnkStruct_ov113_02260544 unk_A0;
} UnkStruct_ov113_0225EB20_sub1;
typedef struct {
    u8 unk_00;
    u8 unk_01;
    u16 unk_02;
} UnkStruct_ov113_0225EDCC;
typedef struct {
    u8 unk_00;
    u8 unk_01;
    s16 unk_02;
} UnkStruct_ov113_0225FD80;
typedef struct {
    UnkStruct_ov113_0225EB20_sub1 unk_00;
    UnkStruct_ov113_0225FD80 unk_B0;
    UnkStruct_ov113_0225E6B8 *unk_B4[128];
    UnkStruct_ov113_0225E6B8 *unk_2B4[128];
    NNSG3dResTex *unk_4B4[32];
    u32 unk_534[2];
    UnkStruct_ov113_0225EDCC unk_53C[128];
    u8 unk_73C;
    u8 unk_73D;
    u8 unk_73E;
    u8 unk_73F;
    u8 unk_740;
    s16 unk_742;
} UnkStruct_ov113_0225EB20;
enum RotationAxis {
    ROTATION_AXIS_X = 0,
    ROTATION_AXIS_Y,
    ROTATION_AXIS_Z,
    ROTATION_AXIS_COUNT
};
typedef struct G3DPipelineBuffers G3DPipelineBuffers;
typedef struct {
    Field3dModel unk_00;
    Field3dObject unk_10;
} UnkStruct_ov113_0225DBCC_sub1;
typedef struct {
    struct TextOBJ *unk_00;
    UnkStruct_02021AC8 unk_04;
    u16 unk_10;
} UnkStruct_ov113_0225E250;
void ov89_0225A398(UnkStruct_ov113_0225DBCC *param0);
BOOL ov89_0225A41C(UnkStruct_ov113_0225DBCC *param0, int param1);

void ov89_0225A368(String *string, enum Font fontId, s32 *arg2, s32 *arg3) {
    s32 a;
    s32 v0;

    a = (s32)FontID_String_GetWidth(fontId, string, 0U);
    v0 = (s32)(a + ((u32)(a >> 2) >> 0x1D)) >> 3;
    if (FX_ModS32(a, 8) != 0) {
        v0 += 1;
    }
    *arg2 = a;
    *arg3 = v0;
}

void ov89_0225A398(UnkStruct_ov113_0225DBCC *param0) {
    int v0, v1;

    if (param0->unk_19D4 == param0->unk_19D8) {
        param0->unk_19D4 += ((32 << 8) / 60);

        if (param0->unk_19D4 > (32 << 8)) {
            param0->unk_19D4 = (32 << 8);
        }

        param0->unk_19D8 = param0->unk_19D4;
    } else {
        param0->unk_19D8 -= param0->unk_19DC;

        if (param0->unk_19D8 < param0->unk_19D4) {
            param0->unk_19D8 = param0->unk_19D4;
        }
    }

    v0 = 32 - (param0->unk_19D8 >> 8);

    for (v1 = 0; v1 < 6; v1++) {
        ManagedSprite_SetPositionXYWithSubscreenOffset(param0->unk_924[v1], 16 + 32 * v1, 176 + v0, (192 + 80) << 12);
    }
}

BOOL ov89_0225A41C(UnkStruct_ov113_0225DBCC *param0, int param1) {
    if (param0->unk_19D4 < param1) {
        return 0;
    }

    if (param0->unk_19D8 < param0->unk_19D4) {
        ((0) ? (void)0 : GF_AssertFail());
        param0->unk_19D8 = param0->unk_19D4;
    }

    param0->unk_19D4 -= param1;
    param0->unk_19DC = (param0->unk_19D8 - param0->unk_19D4) / 4;

    return 1;
}
