#include "unk_0203C954.h"

#include <nitro.h>
#include <string.h>

#include "generated/bg_event_dirs.h"
#include "generated/bg_event_types.h"

#include "struct_decls/map_object.h"

#include "field/field_system.h"

#include "map_header_data.h"
#include "map_object.h"
#include "map_tile_behavior.h"
#include "player_avatar.h"
#include "script_manager.h"
#include "terrain_collision_manager.h"

static u8 BgEvent_CheckPlayerFacingDirection(FieldSystem *fieldSystem, const BgEvent *param1);
static u8 BgEvent_IsHiddenItemAvailable(FieldSystem *fieldSystem, const BgEvent *param1);

int BgEvent_GetPlayerFacingPosition(FieldSystem *fieldSystem, int *x, int *z)
{
    int facingDir = PlayerAvatar_GetFacingDir(fieldSystem->playerAvatar);

    *x = PlayerAvatar_GetXPos(fieldSystem->playerAvatar);
    *z = PlayerAvatar_GetZPos(fieldSystem->playerAvatar);

    switch (facingDir) {
    case DIR_NORTH:
        *z -= 1;
        break;
    case DIR_SOUTH:
        *z += 1;
        break;
    case DIR_WEST:
        *x -= 1;
        break;
    case DIR_EAST:
        *x += 1;
        break;
    }

    return facingDir;
}

u8 sub_0203C9B0(PlayerAvatar *playerAvatar, MapObject *param1);

void sub_0203C9D4(FieldSystem *fieldSystem, MapObject **param1);

u8 sub_0203CA40(FieldSystem *fieldSystem, MapObject **param1);

u16 FieldEvent_GetInteractedBgEventScript(FieldSystem *fieldSystem, const BgEvent *bgEvents, int numBgEvents);

u8 BgEvent_IsHiddenItemAvailable(FieldSystem *fieldSystem, const BgEvent *bgEvent);

u8 BgEvent_CheckPlayerFacingDirection(FieldSystem *fieldSystem, const BgEvent *bgEvent);

u16 FieldEvent_GetInteractedWallSignScript(FieldSystem *fieldSystem, const BgEvent *bgEvents, int numBgEvents);

u8 sub_0203CBE0(FieldSystem *fieldSystem, MapObject **param1);

u16 sub_0203CC14(FieldSystem *fieldSystem, void *param1, int param2);
