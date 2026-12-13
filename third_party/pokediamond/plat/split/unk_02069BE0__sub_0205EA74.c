#include "unk_02069BE0.h"

#include <nitro.h>
#include <string.h>

#include "generated/movement_actions.h"

#include "struct_decls/map_object.h"
#include "struct_decls/map_object_manager.h"

#include "field/field_system.h"
#include "overlay005/field_effect_manager.h"
#include "overlay005/ov5_021F3D00.h"

#include "map_object.h"
#include "map_object_move.h"
#include "map_tile_behavior.h"
#include "overworld_anim_manager.h"
#include "player_avatar.h"
#include "terrain_collision_manager.h"
#include "trainer_encounter.h"
#include "unk_020655F4.h"

typedef struct {
    u8 unk_00;
    u8 unk_01;
    u8 unk_02;
    u8 unk_03;
    OverworldAnimManager *unk_04;
} UnkStruct_0206A0BC;

void sub_0205EA74(MapObject *mapObj);

void sub_0205EA74(MapObject *mapObj)
{
    UnkStruct_0206A0BC *v0 = sub_02062A78(mapObj);

    v0->unk_00 = 0;
    sub_0206A218(mapObj, NULL);

    if (v0->unk_02 == 0) {
        VecFx32 v1 = { 0, (FX32_ONE * -32), 0 };

        MapObject_SetSpriteJumpOffset(mapObj, &v1);
    }
}
