/* D/P hidden-move effect models (Platinum overlay006/ov6_02248050.c layouts; D/P loads by archive id, no NARC handle) */
#ifndef DP_NOTWIN_OV06_0224E8C4_H
#define DP_NOTWIN_OV06_0224E8C4_H

#include <nitro.h>
#include <nnsys.h>

#include "struct_decls/map_object_manager.h"

#include "overlay005/struct_ov5_021D1BEC_decl.h"

#include "easy3d_object.h"
#include "field/field_system.h"
#include "player_avatar.h"

typedef struct {
    Easy3DObject unk_00;
    Easy3DModel unk_78;
    Easy3DAnim unk_88[4];
    u32 unk_D8;
} UnkStruct_ov6_02248140;

typedef struct {
    UnkStruct_ov6_02248140 unk_00;
    NNSFndAllocator unk_DC;
    u32 unk_EC;
} UnkStruct_ov6_0224825C;

typedef struct {
    UnkStruct_ov6_02248140 unk_00;
    NNSFndAllocator unk_DC;
    u32 unk_EC;
} UnkStruct_ov6_02248340;

typedef struct UnkStruct_ov6_02248498_t {
    UnkStruct_ov6_02248140 unk_00[2];
    NNSFndAllocator unk_1B8;
    u32 unk_1C8;
} UnkStruct_ov6_02248498;

/* D/P Easy3DAnim loader: archive id instead of Platinum's NARC handle (Platinum Easy3DAnim_LoadFrom) */
void ov05_021F531C(Easy3DAnim *anim, const Easy3DModel *model, enum NarcID narcID, u32 memberIndex, enum HeapID heapID, NNSFndAllocator *allocator);

typedef struct {
    Easy3DObject unk_00;
    Easy3DAnim unk_78[4];
    u32 unk_C8;
} UnkStruct_ov6_022486B4;

typedef struct {
    Easy3DModel unk_00;
    UnkStruct_ov6_022486B4 unk_10[16];
    void *unk_CD0[4];
    FieldSystem *fieldSystem;
    int unk_CE4;
    fx32 unk_CE8;
    fx32 unk_CEC;
    VecFx32 unk_CF0;
    NNSFndAllocator unk_CFC;
    u32 unk_D0C;
} UnkStruct_ov6_022487F8;

void ov06_0224E858(MapObjectManager *param0, u32 param1, Easy3DObject *param2);
void ov06_0224EE54(UnkStruct_ov6_022486B4 *param0, Easy3DModel *param1, NNSFndAllocator *param2, void **param3);
void ov06_0224EF98(UnkStruct_ov5_021D1BEC *param0, FieldSystem *fieldSystem, void *param2);
void ov06_0224E8C4(PlayerAvatar *const playerAvatar, Easy3DObject *param1);
void ov06_0224E92C(PlayerAvatar *const playerAvatar, Easy3DObject *param1);
void ov06_0224E948(UnkStruct_ov6_02248140 *param0, u32 param1, u32 param2, int param3, NNSFndAllocator *param4);
BOOL ov06_0224E9F8(UnkStruct_ov6_02248140 *param0);
void ov06_0224EA2C(UnkStruct_ov6_02248140 *param0);

void ov06_0224EA64(UnkStruct_ov5_021D1BEC *param0, FieldSystem *fieldSystem, void *param2);
void ov06_0224ED14(UnkStruct_ov5_021D1BEC *param0, FieldSystem *fieldSystem, void *param2);

#endif /* DP_NOTWIN_OV06_0224E8C4_H */
