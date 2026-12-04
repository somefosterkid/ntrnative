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
#include "overlay_48_unk_struct_ov69_0225ef54.h"
#include "field/overlay_01_021FB878.h"
#include "msgdata.h"
#include "overlay_48_unk_struct_ov69_0225ca7c.h"
#include "overlay_48_unk_struct_ov69_0225e084.h"

struct BgConfig;

struct Camera;

struct CameraAngle;

struct Field3dModel;

struct Field3dObject;

struct G3DPipelineBuffers;

struct MsgData;

struct NARC;

struct String;

struct MessageFormat;

struct SysTask;

struct SysTaskQueue;

struct Window;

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

typedef struct {
    u32 unk_00_0 : 1;
    u32 unk_00_1 : 1;
    u32 : 30;
    u32 unk_04_0 : 31;
    u32 : 1;
} UnkStruct_ov69_0225DA74;


typedef struct {
    Camera *camera;
    CameraAngle unk_04;
    fx32 unk_0C;
    u16 unk_10;
    u16 unk_12;
} UnkStruct_ov69_0225DAEC;








void ov48_02258C6C(MtxFx33 *param0, const VecFx32 *param1);

u32 ov48_02259A68(const UnkStruct_ov66_02231560 *param0, u16 param1, u16 param2);

void ov48_02259BC0(UnkStruct_ov69_0225DAEC *param0, UnkStruct_ov69_0225DA74 param1, enum HeapID heapID);

void ov48_0225A00C(UnkStruct_ov69_0225E084 *param0, UnkStruct_ov69_0225D35C *param1, UnkStruct_ov69_0225EF54 *param2, enum HeapID heapID);

void ov48_0225A894(UnkStruct_ov69_0225E7DC *param0, UnkStruct_ov69_0225D35C *param1, const UnkStruct_ov69_0225F118 *param2, u16 param3, enum HeapID heapID);

void ov48_02258B7C(UnkStruct_ov69_0225CA7C *param0, u32 param1, s16 param2, s16 param3, u16 param4, u16 param5, const UnkStruct_ov66_02231560 *param6);

void ov48_02258B7C(UnkStruct_ov69_0225CA7C *param0, u32 param1, s16 param2, s16 param3, u16 param4, u16 param5, const UnkStruct_ov66_02231560 *param6) {
    MtxFx33 v0 = { FX32_ONE, 0, 0, 0, FX32_ONE, 0, 0, 0, FX32_ONE };
    VecFx32 v1;

    param0->unk_00.unk_04[param1].unk_00 = param2;
    param0->unk_00.unk_04[param1].unk_02 = param3;

    v1.x = param2;
    v1.y = param3;
    v1.z = 0;

    ov48_02258C6C(&v0, &v1);

    param0->unk_00.unk_04[param1].unk_04 = v0;

    if (param6 != NULL) {
        param0->unk_00.unk_04[param1].unk_28 = ov48_02259A68(param6, param4, param5);
    }

    param0->unk_00.unk_04[param1].unk_2A = param4;
    param0->unk_00.unk_04[param1].unk_2C = param5;
}
