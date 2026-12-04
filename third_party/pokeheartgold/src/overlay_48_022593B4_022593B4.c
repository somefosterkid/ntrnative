#include "global.h"
#include "unk_0200A090.h"

#include "constants/heap.h"
#include "overlay_48_unk_struct_ov69_0225_d35_c.h"
#include "overlay_45_wifi_plaza_system.h"
#include "bg_window.h"
#include "camera.h"
#include "filesystem.h"
#include "sprite.h"
#include "overlay_41_sprite_resource_collection.h"
#include "overlay_48_unk_struct_ov69_0225ddc8.h"
#include "overlay_48_unk_struct_ov69_0225ef54.h"
#include "field/overlay_01_021FB878.h"
#include "msgdata.h"
#include "yes_no_prompt.h"
#include "overlay_48_unk_struct_ov69_0225ca7c.h"
#include "overlay_48_unk_struct_ov69_0225e084.h"
#include "overlay_48_unk_struct_ov69_0225ce64.h"

struct BgConfig;

struct Camera;

struct CameraAngle;

struct Field3dModel;

struct Field3dObject;

struct G3DPipelineBuffers;

struct MsgData;

struct NARC;

struct Options;

struct String;

struct MessageFormat;

struct SysTask;

struct SysTaskQueue;

struct WiFiHistory;

struct Window;

struct YesNoPrompt;

typedef struct WiFiHistory WiFiHistory;

enum RotationAxis {
    ROTATION_AXIS_X = 0,
    ROTATION_AXIS_Y,
    ROTATION_AXIS_Z,
    ROTATION_AXIS_COUNT
};

typedef struct G3DPipelineBuffers G3DPipelineBuffers;

enum TaskState {
    TASK_STATE_ACTIVE = 0,
    TASK_STATE_INACTIVE,
};




typedef struct {
    u16 unk_00[2];
    u16 unk_04;
    u16 unk_06;
    u16 unk_08;
    u16 unk_0A;
} UnkStruct_ov69_0225F118;














void ov48_022598CC(const UnkStruct_ov69_0225D71C *param0, VecFx32 *param1);

void ov48_022598DC(UnkStruct_ov69_0225D71C *param0, const VecFx32 *param1);

u32 ov48_02259AD0(const UnkStruct_ov69_0225CA7C *param0, s32 param1, s32 param2, VecFx32 *param3);

void ov48_02259BC0(UnkStruct_ov69_0225DAEC *param0, UnkStruct_ov69_0225DA74 param1, enum HeapID heapID);

void ov48_0225A00C(UnkStruct_ov69_0225E084 *param0, UnkStruct_ov69_0225D35C *param1, UnkStruct_ov69_0225EF54 *param2, enum HeapID heapID);

void ov48_0225A894(UnkStruct_ov69_0225E7DC *param0, UnkStruct_ov69_0225D35C *param1, const UnkStruct_ov69_0225F118 *param2, u16 param3, enum HeapID heapID);

BOOL ov48_022593B4(UnkStruct_ov69_0225CE64 *param0, u8 param1, u8 param2);

BOOL ov48_022593B4(UnkStruct_ov69_0225CE64 *param0, u8 param1, u8 param2) {
    VecFx32 v0;
    VecFx32 v1;
    u32 v2 = ov48_02259AD0(&param0->unk_288, param1, param2, &v0);

    if (v2 != 3) {
        ov48_022598CC(&param0->unk_1DC, &v1);
        v0.z = v1.z;
        ov48_022598DC(&param0->unk_1DC, &v0);
        return 1;
    }

    return 0;
}
