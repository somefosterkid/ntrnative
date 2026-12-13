#include "overlay005/ov5_021EE75C.h"

#include <nitro.h>
#include <string.h>

#include "field/field_system.h"
#include "field/field_system_sub2_t.h"
#include "overlay005/ov5_021D1A94.h"
#include "overlay005/ov5_021D431C.h"
#include "overlay005/struct_ov5_021D1BEC_decl.h"
#include "overlay006/struct_ov6_0223E6EC.h"

#include "map_tile_behavior.h"
#include "player_avatar.h"
#include "terrain_collision_manager.h"

typedef struct {
    int unk_00;
    int unk_04;
} UnkStruct_ov5_021EE75C;

void ov5_021EE75C(UnkStruct_ov5_021D1BEC *param0, FieldSystem *fieldSystem, void *param2);

void ov5_021EE764(UnkStruct_ov5_021D1BEC *param0, FieldSystem *fieldSystem, void *param2);

void ov5_021EE768(UnkStruct_ov5_021D1BEC *param0, FieldSystem *fieldSystem, void *param2);

const UnkStruct_ov6_0223E6EC Unk_ov5_021FF4F0 = {
    0x2,
    sizeof(UnkStruct_ov5_021EE75C),
    ov5_021EE75C,
    ov5_021EE764,
    ov5_021EE768,
    NULL
};

void ov5_021EE7C0(FieldSystem *fieldSystem);
