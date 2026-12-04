#include "global.h"
#include "overlay_48_unk_struct_ov69_0225_d35_c.h"
#include "constants/heap.h"
#include "pm_string.h"
#include "bg_window.h"
#include "camera.h"
#include "filesystem.h"
#include "field/overlay_01_021FB878.h"
#include "msgdata.h"
#include "sprite.h"
#include "overlay_41_sprite_resource_collection.h"
#include "overlay_48_unk_struct_ov69_0225ef54.h"
#include "overlay_48_unk_struct_ov69_0225e084.h"

struct Camera;

struct CameraAngle;

struct Field3dModel;

struct Field3dObject;

struct G3DPipelineBuffers;

struct Sprite;

struct SpriteResource;

struct SysTask;

struct SysTaskQueue;

struct Window;

typedef struct G3DPipelineBuffers G3DPipelineBuffers;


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
    VecFx32 unk_00;
    VecFx32 unk_0C;
    VecFx32 unk_18;
    Field3dObject unk_24;
    Field3dModel unk_9C;
} UnkStruct_ov69_0225D71C;

typedef struct {
    Camera *camera;
    CameraAngle unk_04;
    fx32 unk_0C;
    u16 unk_10;
    u16 unk_12;
} UnkStruct_ov69_0225DAEC;








void ov48_02259BC0(UnkStruct_ov69_0225DAEC *param0, UnkStruct_ov69_0225DA74 param1, enum HeapID heapID);

void ov48_0225A00C(UnkStruct_ov69_0225E084 *param0, UnkStruct_ov69_0225D35C *param1, UnkStruct_ov69_0225EF54 *param2, enum HeapID heapID);

void ov48_0225A894(UnkStruct_ov69_0225E7DC *param0, UnkStruct_ov69_0225D35C *param1, const UnkStruct_ov69_0225F118 *param2, u16 param3, enum HeapID heapID);

void ov48_022598AC(const UnkStruct_ov69_0225D71C *param0, VecFx32 *param1);

void ov48_022598AC(const UnkStruct_ov69_0225D71C *param0, VecFx32 *param1) {
    *param1 = param0->unk_00;
}
