#include "overlay006/ov6_0223E140.h"

#include <nitro.h>
#include <string.h>

#include "constants/species.h"
#include "constants/versions.h"
#include "generated/movement_actions.h"

#include "struct_decls/map_object.h"

#include "field/field_system.h"
#include "field/field_system_sub2_t.h"
#include "overlay005/area_light.h"
#include "overlay005/fieldmap.h"
#include "overlay005/motion_blur.h"
#include "overlay005/ov5_021D1A94.h"
#include "overlay005/struct_ov5_021D1BEC_decl.h"
#include "overlay006/funcptr_ov6_0223E6EC.h"
#include "overlay006/struct_ov6_0223E6EC.h"
#include "overlay006/struct_ov6_0223FDE4_decl.h"

#include "bg_window.h"
#include "camera.h"
#include "easy3d_object.h"
#include "field_system.h"
#include "field_task.h"
#include "graphics.h"
#include "gx_layers.h"
#include "heap.h"
#include "map_object.h"
#include "math_util.h"
#include "narc.h"
#include "player_avatar.h"
#include "sound_playback.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "system.h"
#include "unk_020655F4.h"

void include_unk_ov6_02248F30();

typedef struct {
    FieldSystem *fieldSystem;
    GXBanks unk_04;
    MotionBlur *motionBlur;
    int unk_30;
    int unk_34;
    u32 unk_38;
} UnkStruct_ov6_0223E140;

typedef struct {
    UnkStruct_ov6_0223FDE4 *unk_00;
    int unk_04;
    u32 unk_08;
    u32 unk_0C;
} UnkStruct_ov6_0223E33C;

typedef struct {
    u32 unk_00;
    s32 unk_04;
    UnkStruct_ov6_02240000 *unk_08;
} UnkStruct_ov6_0223E71C;

typedef struct {
    u32 unk_00;
    s32 unk_04;
    UnkStruct_ov6_0223FDE4 *unk_08;
    UnkStruct_ov6_02240000 *unk_0C;
    Camera *camera;
} UnkStruct_ov6_0223E548_sub1;

typedef struct {
    u32 unk_00;
    s32 unk_04;
    int unk_08;
    UnkStruct_ov6_0223E140 unk_0C;
    UnkStruct_ov6_022401B8 *unk_48;
    UnkStruct_ov6_0223FDE4 *unk_4C;
    UnkStruct_ov6_02240000 *unk_50;
    UnkStruct_ov6_02240C44 *unk_54;
    UnkStruct_ov6_0223E548_sub1 unk_58;
    UnkStruct_ov6_0223E71C unk_6C;
} UnkStruct_ov6_0223E548;

typedef struct {
    UnkStruct_ov6_02240774 *unk_00;
} UnkStruct_ov6_0223E7B4;

typedef struct {
    u32 unk_00;
    UnkStruct_ov6_02240A00 *unk_04;
    UnkStruct_ov6_02240774 *unk_08;
} UnkStruct_ov6_0223E830;

typedef struct {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
    s32 unk_0C;
} UnkStruct_ov6_0223FD00;

typedef struct {
    fx32 unk_00;
    fx32 unk_04;
    fx32 unk_08;
    s32 unk_0C;
} UnkStruct_ov6_0223FD0C;

typedef struct {
    u32 unk_00;
    u32 unk_04;
    UnkStruct_ov6_022400A8 *unk_08;
    s16 unk_0C;
    int unk_10;
    int unk_14;
    int unk_18;
    int unk_1C;
    int unk_20;
    Easy3DObject unk_24;
    Easy3DModel unk_9C;
    Easy3DAnim unk_AC;
    NNSFndAllocator unk_C0;
    s32 unk_D0;
    fx32 unk_D4;
    fx32 unk_D8;
    fx32 unk_DC;
    fx32 unk_E0;
    UnkStruct_ov6_0223FD0C unk_E4;
    UnkStruct_ov6_0223FD0C unk_F4;
    FieldSystem *fieldSystem;
    MapObject *unk_108;
    MapObject *unk_10C;
    MapObject *unk_110;
    PlayerAvatar *playerAvatar;
} UnkStruct_ov6_0223EA98;

typedef struct UnkStruct_ov6_0223FDE4_t {
    Camera *camera1;
    Camera *camera2;
    UnkStruct_ov6_0223FD0C unk_08;
    UnkStruct_ov6_0223FD0C unk_18;
    VecFx32 unk_28;
    VecFx32 unk_34;
    u32 unk_40;
    u32 unk_44;
    u32 unk_48;
};

typedef struct UnkStruct_ov6_02240000_t {
    UnkStruct_ov6_0223FD00 unk_00;
    int unk_10;
    u32 unk_14;
    u32 unk_18;
    int unk_1C;
    SysTask *unk_20;
} UnkStruct_ov6_02240000;

typedef struct {
    Easy3DObject unk_00;
    Easy3DModel unk_78;
    Easy3DAnim unk_88[2];
    UnkStruct_ov6_02240000 *unk_B0;
    UnkStruct_ov6_0223FD0C unk_B4;
    int unk_C4;
    int unk_C8;
    SysTask *unk_CC;
    s32 unk_D0;
    u16 unk_D4;
    u16 unk_D6;
    fx32 unk_D8;
} UnkStruct_ov6_022400A8_sub1;

typedef struct UnkStruct_ov6_022400A8_t {
    FieldSystem *fieldSystem;
    UnkStruct_ov6_0223E140 unk_04;
    UnkStruct_ov6_022400A8_sub1 unk_40;
    NNSFndAllocator unk_11C;
    u32 unk_12C;
    u32 unk_130;
    fx32 unk_134;
    fx32 unk_138;
    fx32 unk_13C;
} UnkStruct_ov6_022400A8;

typedef struct {
    MapObject *unk_00;
    UnkStruct_ov6_0223FD0C unk_04;
    UnkStruct_ov6_0223FD0C unk_14;
    int unk_24;
    int unk_28;
} UnkStruct_ov6_02240240;

typedef struct {
    int unk_00;
    int unk_04;
    Easy3DObject unk_08;
    Easy3DModel unk_80;
    Easy3DAnim unk_90[2];
    u32 unk_B8;
    UnkStruct_ov6_0223FD0C unk_BC;
    int unk_CC;
    int unk_D0;
    int unk_D4;
} UnkStruct_ov6_02240260;

typedef struct UnkStruct_ov6_022401B8_t {
    u32 unk_00;
    FieldSystem *fieldSystem;
    UnkStruct_ov6_02240240 unk_08;
    UnkStruct_ov6_02240260 unk_34;
    NNSFndAllocator unk_10C;
    enum HeapID heapID;
} UnkStruct_ov6_022401B8;

typedef struct {
    u32 unk_00;
    Easy3DObject unk_04;
    UnkStruct_ov6_0223FD0C unk_7C;
    int unk_8C;
} UnkStruct_ov6_022407B8;

typedef struct UnkStruct_ov6_02240774_t {
    Easy3DModel unk_00;
    UnkStruct_ov6_022407B8 unk_10[3];
    u32 unk_1C0;
    s32 unk_1C4;
    s32 unk_1C8;
    fx32 unk_1CC;
    fx32 unk_1D0;
    fx32 unk_1D4;
    u16 unk_1D8;
    u16 unk_1DA;
    u16 unk_1DC;
} UnkStruct_ov6_02240774;

typedef struct UnkStruct_ov6_02240A00_t {
    Easy3DObject unk_00;
    Easy3DModel unk_78;
    Easy3DAnim unk_88[3];
    NNSFndAllocator unk_C4;
} UnkStruct_ov6_02240A00;

typedef struct UnkStruct_ov6_02240C44_t {
    Easy3DObject unk_00;
    Easy3DModel unk_78;
    Easy3DAnim unk_88[4];
    FieldSystem *fieldSystem;
    NNSFndAllocator unk_DC;
} UnkStruct_ov6_02240C44;

void ov6_0223E140(UnkStruct_ov6_0223E140 *param0);
void ov6_0223E198(UnkStruct_ov6_0223E140 *param0);
u32 ov6_0223E1AC(const UnkStruct_ov6_0223E140 *param0);
void ov6_0223E1B0(void);
void ov6_0223E1D0(BgConfig *param0);
void ov6_0223E2AC(BgConfig *param0);
void ov6_0223E2A4(BgConfig *param0);
MotionBlur *ov6_0223E2BC(int param0, int param1);
void ov6_0223E2E8(UnkStruct_ov6_0223E140 *param0);
void ov6_0223E234(UnkStruct_ov6_0223E140 *param0);
void ov6_0223E248(UnkStruct_ov6_0223E140 *param0);
void ov6_0223E2FC(SysTask *param0, void *param1);
void ov6_0223E25C(SysTask *param0, void *param1);
void ov6_0223E280(SysTask *param0, void *param1);
BOOL ov6_0223E71C(UnkStruct_ov6_0223E71C *param0);
static BOOL ov6_022405D0(UnkStruct_ov6_022401B8 *param0);
static BOOL ov6_02240364(UnkStruct_ov6_022401B8 *param0, int param1, int param2);
void ov6_0223FD00(UnkStruct_ov6_0223FD00 *param0, s32 param1, s32 param2, s32 param3);
void ov6_0223FD0C(UnkStruct_ov6_0223FD0C *param0, fx32 param1, fx32 param2, s32 param3);
BOOL ov6_0223FD18(UnkStruct_ov6_0223FD0C *param0, s32 param1);
void ov6_0223FD58(Easy3DModel *param0, u32 param1, u32 param2, u32 param3);
void ov6_0223FD68(Easy3DModel *param0);
void ov6_0223FD84(Easy3DAnim *param0, NNSFndAllocator *param1);
BOOL ov6_0223FD98(Easy3DAnim *param0);
void ov6_0223FD8C(Easy3DAnim *param0);
void ov6_0223FDA4(Easy3DAnim *param0, fx32 param1);
void ov6_0223FDAC(Easy3DObject *param0, Easy3DModel *param1);
void ov6_0223FDB4(Easy3DObject *param0, Easy3DAnim *param1);
void ov6_0223FDBC(Easy3DObject *param0);
void ov6_0223FDC4(Easy3DObject *param0, BOOL param1);
void ov6_0223FDCC(Easy3DObject *param0, fx32 param1, fx32 param2, fx32 param3);
void ov6_0223FDD4(Easy3DObject *param0, fx32 param1, fx32 param2, fx32 param3);
void ov6_0223FDDC(Easy3DObject *param0, u16 param1, u32 param2);
UnkStruct_ov6_0223FDE4 *ov6_0223FDE4(enum HeapID heapID);
void ov6_0223FF7C(UnkStruct_ov6_0223FDE4 *param0);
BOOL ov6_0223FFC8(UnkStruct_ov6_0223FDE4 *param0);
void ov6_0223FFE4(UnkStruct_ov6_0223FDE4 *param0, fx32 param1, fx32 param2);
void ov6_02240064(SysTask *param0, void *param1);
void ov6_02240240(UnkStruct_ov6_02240240 *param0, FieldSystem *fieldSystem, u32 param2);
static void ov6_02240260(UnkStruct_ov6_02240260 *param0, enum HeapID heapID, NNSFndAllocator *param2);
static void ov6_022402E4(UnkStruct_ov6_02240260 *param0, fx32 param1, fx32 param2, fx32 param3);
static void ov6_02240340(UnkStruct_ov6_02240260 *param0, NNSFndAllocator *param1);
void ov6_02240600(UnkStruct_ov6_02240260 *param0);
void ov6_02240654(UnkStruct_ov6_02240774 *param0);
void ov6_0224067C(UnkStruct_ov6_02240774 *param0, fx32 param1, fx32 param2, fx32 param3, s32 param4, u16 param5, u16 param6, u16 param7);
void ov6_022406D8(UnkStruct_ov6_02240774 *param0);
void ov6_02240750(UnkStruct_ov6_02240774 *param0);
void ov6_022407B8(UnkStruct_ov6_022407B8 *param0, Easy3DModel *param1);
void ov6_022407DC(UnkStruct_ov6_022407B8 *param0);
void ov6_022407E8(UnkStruct_ov6_022407B8 *param0, fx32 param1, fx32 param2, int param3, fx32 param4, fx32 param5, fx32 param6, u16 param7, u16 param8, u16 param9);
void ov6_0224085C(UnkStruct_ov6_022407B8 *param0);
void ov6_0224089C(UnkStruct_ov6_022407B8 *param0);
UnkStruct_ov6_022407B8 *ov6_022408A8(UnkStruct_ov6_02240774 *param0);
UnkStruct_ov6_02240A00 *ov6_022408C8(enum HeapID heapID, u32 param1);
void ov6_02240968(UnkStruct_ov6_02240A00 *param0);
void ov6_02240994(UnkStruct_ov6_02240A00 *param0, fx32 param1, fx32 param2, fx32 param3, u16 param4, u16 param5, u16 param6);
void ov6_022409D4(UnkStruct_ov6_02240A00 *param0);
void ov6_022409EC(UnkStruct_ov6_02240A00 *param0);

UnkStruct_ov6_02240A00 *ov6_022409F4(enum HeapID heapID);
UnkStruct_ov6_02240774 *ov6_02240AC8(enum HeapID heapID);
void ov6_02240A8C(UnkStruct_ov6_02240A00 *param0, fx32 param1, fx32 param2, fx32 param3);
void ov6_02240B60(UnkStruct_ov6_02240774 *param0, fx32 param1, fx32 param2, fx32 param3);

void ov06_0223A0D4(UnkStruct_ov5_021D1BEC *param0, FieldSystem *fieldSystem, void *param2)
{
    UnkStruct_ov6_0223E830 *v0 = param2;
    VecFx32 v1;
    CameraAngle v2;

    Camera_SetFOV(0x4c1, fieldSystem->camera);
    Camera_SetDistance(0x26bec1, fieldSystem->camera);

    v1.x = 0x1df5dfd;
    v1.y = 0x73a0c;
    v1.z = 0x2b9f4a2;

    Camera_SetTarget(&v1, fieldSystem->camera);

    v2.x = 0x4c2;
    v2.y = 0xa40;
    v2.z = 0;

    Camera_SetAngleAroundTarget(&v2, fieldSystem->camera);
    Camera_SetClipping(176 * FX32_ONE, 1480 * FX32_ONE, fieldSystem->camera);
    AreaLightManager_Free(&fieldSystem->areaLightMan);

    fieldSystem->areaLightMan = AreaLightManager_New(fieldSystem->areaModelAttrs, 2);

    v0->unk_04 = ov6_022409F4(HEAP_ID_FIELD1);
    v0->unk_08 = ov6_02240AC8(HEAP_ID_FIELD1);

    v1 = Camera_GetTarget(fieldSystem->camera);

    ov6_02240A8C(v0->unk_04, v1.x, v1.y, v1.z);
    ov6_02240B60(v0->unk_08, v1.x, v1.y, v1.z);
}
