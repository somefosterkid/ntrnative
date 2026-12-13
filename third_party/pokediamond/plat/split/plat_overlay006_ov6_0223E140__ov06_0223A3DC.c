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

void ov6_0223E140(UnkStruct_ov6_0223E140 *param0);

void ov6_0223E198(UnkStruct_ov6_0223E140 *param0);

u32 ov6_0223E1AC(const UnkStruct_ov6_0223E140 *param0);

void ov6_0223E1B0(void);

void ov6_0223E1D0(BgConfig *param0);

void ov6_0223E234(UnkStruct_ov6_0223E140 *param0);

void ov6_0223E248(UnkStruct_ov6_0223E140 *param0);

void ov6_0223E25C(SysTask *param0, void *param1);

void ov6_0223E280(SysTask *param0, void *param1);

void ov6_0223E2A4(BgConfig *param0);

void ov6_0223E2AC(BgConfig *param0);

MotionBlur *ov6_0223E2BC(int param0, int param1);

void ov6_0223E2E8(UnkStruct_ov6_0223E140 *param0);

void ov6_0223E2FC(SysTask *param0, void *param1);

void ov6_0223E318(FieldSystem *fieldSystem, u32 param1, BOOL param2);

BOOL ov6_0223E33C(FieldTask *taskMan);

void ov6_0223E384(FieldTask *taskMan);

void ov6_0223E3D8(UnkStruct_ov6_0223E33C *param0);

BOOL ov6_0223E408(FieldTask *param0);

void ov6_0223E4EC(FieldTask *param0);

void ov6_0223E548(UnkStruct_ov5_021D1BEC *param0, FieldSystem *fieldSystem, void *param2);

void ov6_0223E568(UnkStruct_ov5_021D1BEC *param0, FieldSystem *fieldSystem, void *param2);

void ov6_0223E574(UnkStruct_ov5_021D1BEC *param0, FieldSystem *fieldSystem, void *param2);

void ov6_0223E6D4(UnkStruct_ov5_021D1BEC *param0, FieldSystem *fieldSystem, void *param2);

UnkStruct_ov5_021D1BEC *ov6_0223E6EC(FieldSystem *fieldSystem);

void ov6_0223E700(UnkStruct_ov5_021D1BEC *param0);

BOOL ov6_0223E708(UnkStruct_ov5_021D1BEC *param0);

BOOL ov6_0223E71C(UnkStruct_ov6_0223E71C *param0);

void ov6_0223E7B4(UnkStruct_ov5_021D1BEC *param0, FieldSystem *fieldSystem, void *param2);

void ov6_0223E7F0(UnkStruct_ov5_021D1BEC *param0, FieldSystem *fieldSystem, void *param2);

void ov6_0223E7FC(UnkStruct_ov5_021D1BEC *param0, FieldSystem *fieldSystem, void *param2);

void ov6_0223E808(UnkStruct_ov5_021D1BEC *param0, FieldSystem *fieldSystem, void *param2);

UnkStruct_ov5_021D1BEC *ov6_0223E814(FieldSystem *fieldSystem);

void ov6_0223E828(UnkStruct_ov5_021D1BEC *param0);

void ov6_0223E830(UnkStruct_ov5_021D1BEC *param0, FieldSystem *fieldSystem, void *param2);

void ov6_0223E8D0(UnkStruct_ov5_021D1BEC *param0, FieldSystem *fieldSystem, void *param2);

void ov6_0223E984(UnkStruct_ov5_021D1BEC *param0, FieldSystem *fieldSystem, void *param2);

void ov6_0223EA38(UnkStruct_ov5_021D1BEC *param0, FieldSystem *fieldSystem, void *param2);

void ov6_0223EA4C(UnkStruct_ov5_021D1BEC *param0, FieldSystem *fieldSystem, void *param2);

void ov6_0223EA60(UnkStruct_ov5_021D1BEC *param0, FieldSystem *fieldSystem, void *param2);

UnkStruct_ov5_021D1BEC *ov6_0223EA74(FieldSystem *fieldSystem, u32 param1);

void ov6_0223EA98(UnkStruct_ov6_0223EA98 *param0);

void ov6_0223EB34(UnkStruct_ov6_0223EA98 *param0);

void ov6_0223EB4C(UnkStruct_ov5_021D1BEC *param0, FieldSystem *fieldSystem, void *param2);

void ov6_0223EBD0(UnkStruct_ov5_021D1BEC *param0, FieldSystem *fieldSystem, void *param2);

extern const fx32 Unk_ov6_02248EA8[3][2];

BOOL ov6_0223EBDC(UnkStruct_ov6_0223EA98 *param0);

BOOL ov6_0223EE5C(UnkStruct_ov6_0223EA98 *param0);

BOOL ov6_0223F744(UnkStruct_ov6_0223EA98 *param0);

BOOL ov6_0223F9F4(UnkStruct_ov6_0223EA98 *param0);

void ov6_0223FAF8(UnkStruct_ov5_021D1BEC *param0, FieldSystem *fieldSystem, void *param2);

void ov6_0223FCC0(UnkStruct_ov5_021D1BEC *param0, FieldSystem *fieldSystem, void *param2);

UnkStruct_ov5_021D1BEC *ov6_0223FCCC(FieldSystem *fieldSystem);

void ov6_0223FCE0(UnkStruct_ov5_021D1BEC *param0);

void ov6_0223FCE8(UnkStruct_ov5_021D1BEC *param0);

u32 ov6_0223FCF4(UnkStruct_ov5_021D1BEC *param0);

void ov6_0223FD00(UnkStruct_ov6_0223FD00 *param0, s32 param1, s32 param2, s32 param3);

void ov6_0223FD0C(UnkStruct_ov6_0223FD0C *param0, fx32 param1, fx32 param2, s32 param3);

BOOL ov6_0223FD18(UnkStruct_ov6_0223FD0C *param0, s32 param1);

void ov6_0223FD58(Easy3DModel *param0, u32 param1, u32 param2, u32 param3);

void ov6_0223FD60(Easy3DModel *param0, NARC *param1, u32 param2, enum HeapID heapID);

void ov6_0223FD68(Easy3DModel *param0);

void ov6_0223FD70(Easy3DAnim *param0, const Easy3DModel *param1, NARC *param2, u32 param3, u32 param4, NNSFndAllocator *param5);

void ov6_0223FD84(Easy3DAnim *param0, NNSFndAllocator *param1);

void ov6_0223FD8C(Easy3DAnim *param0);

BOOL ov6_0223FD98(Easy3DAnim *param0)
{
    return Easy3DAnim_Update(param0, FX32_ONE);
}

void ov6_0223FDA4(Easy3DAnim *param0, fx32 param1)
{
    Easy3DAnim_SetFrame(param0, param1);
}

void ov6_0223FDAC(Easy3DObject *param0, Easy3DModel *param1)
{
    Easy3DObject_Init(param0, param1);
}

void ov6_0223FDB4(Easy3DObject *param0, Easy3DAnim *param1)
{
    Easy3DObject_AddAnim(param0, param1);
}

void ov6_0223FDBC(Easy3DObject *param0)
{
    Easy3DObject_Draw(param0);
}

void ov6_0223FDC4(Easy3DObject *param0, BOOL param1)
{
    Easy3DObject_SetVisible(param0, param1);
}

void ov6_0223FDCC(Easy3DObject *param0, fx32 param1, fx32 param2, fx32 param3)
{
    Easy3DObject_SetPosition(param0, param1, param2, param3);
}

void ov6_0223FDD4(Easy3DObject *param0, fx32 param1, fx32 param2, fx32 param3)
{
    Easy3DObject_SetScale(param0, param1, param2, param3);
}

void ov6_0223FDDC(Easy3DObject *param0, u16 param1, u32 param2)
{
    Easy3DObject_SetRotation(param0, param1, param2);
}

UnkStruct_ov6_0223FDE4 *ov6_0223FDE4(enum HeapID heapID)
{
    UnkStruct_ov6_0223FDE4 *v0 = Heap_Alloc(heapID, sizeof(UnkStruct_ov6_0223FDE4));
    memset(v0, 0, sizeof(UnkStruct_ov6_0223FDE4));
    v0->camera1 = Camera_Alloc(heapID);
    v0->unk_40 = 5;

    return v0;
}

void ov6_0223FE08(UnkStruct_ov6_0223FDE4 *param0)
{
    Camera_Delete(param0->camera1);
    Heap_Free(param0);
}

void ov6_0223FE1C(UnkStruct_ov6_0223FDE4 *param0, fx32 param1, fx32 param2, u32 param3, u32 param4, Camera *camera)
{
    ov6_0223FF7C(param0);
    Camera_Copy(camera, param0->camera1);

    param0->unk_28 = Camera_GetTarget(camera);
    param0->unk_34 = param0->unk_28;

    Camera_TrackTarget(&param0->unk_28, param0->camera1);
    Camera_SetAsActive(param0->camera1);

    param0->camera2 = camera;

    ov6_0223FD0C(&param0->unk_08, 0, param1, param3);
    ov6_0223FD0C(&param0->unk_18, 0, param2, param3);

    param0->unk_48 = param4;

    Sound_PlayEffect(SEQ_SE_DP_CLIMAX09_sseq);
}

void ov6_0223FE9C(UnkStruct_ov6_0223FDE4 *param0)
{
    BOOL v0;

    switch (param0->unk_40) {
    case 0:
        param0->unk_44++;
        v0 = ov6_0223FFC8(param0);
        ov6_0223FFE4(param0, param0->unk_08.unk_00, param0->unk_18.unk_00);

        if (v0 == 1) {
            param0->unk_40++;
        }
        break;
    case 1:
        param0->unk_44--;
        ov6_0223FFC8(param0);
        ov6_0223FFE4(param0, param0->unk_08.unk_00, param0->unk_18.unk_00);

        if (param0->unk_44 <= 0) {
            param0->unk_40++;
        }
        break;
    case 2:
        param0->unk_44++;
        v0 = ov6_0223FFC8(param0);
        ov6_0223FFE4(param0, -param0->unk_08.unk_00, -param0->unk_18.unk_00);

        if (v0 == 1) {
            param0->unk_40++;
        }
        break;
    case 3:
        param0->unk_44--;
        ov6_0223FFC8(param0);
        ov6_0223FFE4(param0, -param0->unk_08.unk_00, -param0->unk_18.unk_00);

        if (param0->unk_44 <= 0) {
            param0->unk_48--;

            if (param0->unk_48 > 0) {
                param0->unk_40 = 0;
            } else {
                param0->unk_40++;
            }
        }
        break;
    case 4:
        Camera_SetAsActive(param0->camera2);
        param0->unk_40++;
        break;
    case 5:
        break;

    default:
        break;
    }
}

BOOL ov6_0223FF6C(UnkStruct_ov6_0223FDE4 *param0)
{
    if (param0->unk_40 == 5) {
        return 1;
    }

    return 0;
}

void ov6_0223FF7C(UnkStruct_ov6_0223FDE4 *param0)
{
    memset(&param0->unk_08, 0, sizeof(UnkStruct_ov6_0223FD0C));
    memset(&param0->unk_18, 0, sizeof(UnkStruct_ov6_0223FD0C));
    memset(&param0->unk_28, 0, sizeof(VecFx32));

    param0->unk_40 = 0;
    param0->unk_44 = 0;
    param0->unk_48 = 0;
}

BOOL ov6_0223FFC8(UnkStruct_ov6_0223FDE4 *param0)
{
    BOOL v0 = ov6_0223FD18(&param0->unk_08, param0->unk_44);
    ov6_0223FD18(&param0->unk_18, param0->unk_44);

    return v0;
}

void ov6_0223FFE4(UnkStruct_ov6_0223FDE4 *param0, fx32 param1, fx32 param2)
{
    param0->unk_28.x = param0->unk_34.x + param1;
    param0->unk_28.y = param0->unk_34.y + param2;
}

u32 ov6_0223FFF4(const UnkStruct_ov6_0223FDE4 *param0)
{
    return param0->unk_48;
}

fx32 ov6_0223FFF8(const UnkStruct_ov6_0223FDE4 *param0)
{
    return param0->unk_08.unk_08;
}

void ov6_0223FFFC(UnkStruct_ov6_0223FDE4 *param0, fx32 param1)
{
    param0->unk_08.unk_08 = param1;
}

void ov6_02240000(UnkStruct_ov6_02240000 *param0, u32 param1, u32 param2, u32 param3);

int ov6_02240060(const UnkStruct_ov6_02240000 *param0);

void ov6_02240064(SysTask *param0, void *param1);

UnkStruct_ov6_022400A8 *ov6_02240074(FieldSystem *fieldSystem);

void ov6_022400A8(UnkStruct_ov6_022400A8 *param0);

void ov6_022400C4(UnkStruct_ov6_022400A8 *param0);

UnkStruct_ov6_022401B8 *ov6_02240104(enum HeapID heapID, FieldSystem *fieldSystem);

void ov6_022401B8(UnkStruct_ov6_022401B8 *param0);

void ov6_022401D0(UnkStruct_ov6_022401B8 *param0, u32 param1);

BOOL ov6_02240214(UnkStruct_ov6_022401B8 *param0);

void ov6_02240228(UnkStruct_ov6_022401B8 *param0);

void ov6_02240240(UnkStruct_ov6_02240240 *param0, FieldSystem *fieldSystem, u32 param2);

void ov6_02240260(UnkStruct_ov6_02240260 *param0, enum HeapID heapID, NNSFndAllocator *param2);

void ov6_022402E4(UnkStruct_ov6_02240260 *param0, fx32 param1, fx32 param2, fx32 param3);

void ov6_02240340(UnkStruct_ov6_02240260 *param0, NNSFndAllocator *param1);

BOOL ov6_02240364(UnkStruct_ov6_022401B8 *param0, int param1, int param2);

BOOL ov6_022405D0(UnkStruct_ov6_022401B8 *param0);

void ov6_02240600(UnkStruct_ov6_02240260 *param0);

UnkStruct_ov6_02240774 *ov6_0224060C(enum HeapID heapID, u32 param1);

void ov6_02240654(UnkStruct_ov6_02240774 *param0);

void ov6_0224067C(UnkStruct_ov6_02240774 *param0, fx32 param1, fx32 param2, fx32 param3, s32 param4, u16 param5, u16 param6, u16 param7);

void ov6_022406D8(UnkStruct_ov6_02240774 *param0);

void ov6_02240750(UnkStruct_ov6_02240774 *param0);

UnkStruct_ov6_02240774 *ov6_02240768(enum HeapID heapID);

void ov6_02240774(UnkStruct_ov6_02240774 *param0);

void ov6_0224077C(UnkStruct_ov6_02240774 *param0, u16 param1, u16 param2, u16 param3);

void ov6_022407A8(UnkStruct_ov6_02240774 *param0);

void ov6_022407B0(UnkStruct_ov6_02240774 *param0);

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

void ov6_02240A00(UnkStruct_ov6_02240A00 *param0);

void ov6_02240A08(UnkStruct_ov6_02240A00 *param0);

void ov6_02240A10(UnkStruct_ov6_02240A00 *param0);

void ov6_02240A18(UnkStruct_ov6_02240A00 *param0, fx32 param1, fx32 param2, fx32 param3);

void ov6_02240A50(UnkStruct_ov6_02240A00 *param0, fx32 param1, fx32 param2, fx32 param3);

void ov6_02240A8C(UnkStruct_ov6_02240A00 *param0, fx32 param1, fx32 param2, fx32 param3);

UnkStruct_ov6_02240774 *ov6_02240AC8(enum HeapID heapID);

void ov6_02240AD4(UnkStruct_ov6_02240774 *param0);

void ov6_02240ADC(UnkStruct_ov6_02240774 *param0);

void ov6_02240AE4(UnkStruct_ov6_02240774 *param0);

void ov6_02240AEC(UnkStruct_ov6_02240774 *param0, fx32 param1, fx32 param2, fx32 param3);

void ov6_02240B24(UnkStruct_ov6_02240774 *param0, fx32 param1, fx32 param2, fx32 param3);

void ov6_02240B60(UnkStruct_ov6_02240774 *param0, fx32 param1, fx32 param2, fx32 param3);

extern const AreaLightTemplate Unk_ov6_02248F30[3];

void include_unk_ov6_02248F30(void);

UnkStruct_ov6_02240C44 *ov6_02240B9C(enum HeapID heapID, FieldSystem *fieldSystem);

void ov6_02240C44(UnkStruct_ov6_02240C44 *param0, u32 param1);

BOOL ov6_02240C7C(UnkStruct_ov6_02240C44 *param0);

void ov6_02240C94(UnkStruct_ov6_02240C44 *param0);
