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

int BgEvent_GetPlayerFacingPosition(FieldSystem *fieldSystem, int *x, int *z);

u8 sub_0203C9B0(PlayerAvatar *playerAvatar, MapObject *param1)
{
    MapObject *v0 = PlayerAvatar_GetMapObject(playerAvatar);

    if (sub_020630DC(v0) == sub_020630DC(param1)) {
        return 1;
    }

    return 0;
}

void sub_0203C9D4(FieldSystem *fieldSystem, MapObject **param1);

u8 sub_0203CA40(FieldSystem *fieldSystem, MapObject **param1);

u16 FieldEvent_GetInteractedBgEventScript(FieldSystem *fieldSystem, const BgEvent *bgEvents, int numBgEvents);

u8 BgEvent_IsHiddenItemAvailable(FieldSystem *fieldSystem, const BgEvent *bgEvent);

u8 BgEvent_CheckPlayerFacingDirection(FieldSystem *fieldSystem, const BgEvent *bgEvent);

u16 FieldEvent_GetInteractedWallSignScript(FieldSystem *fieldSystem, const BgEvent *bgEvents, int numBgEvents);

u8 sub_0203CBE0(FieldSystem *fieldSystem, MapObject **param1);

u16 sub_0203CC14(FieldSystem *fieldSystem, void *param1, int param2);
