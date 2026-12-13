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

u8 BgEvent_CheckPlayerFacingDirection(FieldSystem *fieldSystem, const BgEvent *param1);
u8 BgEvent_IsHiddenItemAvailable(FieldSystem *fieldSystem, const BgEvent *param1);

int BgEvent_GetPlayerFacingPosition(FieldSystem *fieldSystem, int *x, int *z);

u8 sub_0203C9B0(PlayerAvatar *playerAvatar, MapObject *param1);

void sub_0203C9D4(FieldSystem *fieldSystem, MapObject **param1);

u8 sub_0203CA40(FieldSystem *fieldSystem, MapObject **param1)
{
    sub_0203C9D4(fieldSystem, param1);

    if (*param1 != NULL) {
        if ((MapObject_CheckFlag19Disabled(*param1) == 1) && (sub_02037000(fieldSystem->playerAvatar, *param1) == 1)) {
            return 1;
        }
    }

    return 0;
}

u16 FieldEvent_GetInteractedBgEventScript(FieldSystem *fieldSystem, const BgEvent *bgEvents, int numBgEvents)
{
    const BgEvent *events = bgEvents;
    int facingX, facingZ;
    int eventIndex;

    BgEvent_GetPlayerFacingPosition(fieldSystem, &facingX, &facingZ);

    for (eventIndex = 0; eventIndex < numBgEvents; eventIndex++) {
        if ((facingX == events[eventIndex].x) && (facingZ == events[eventIndex].z)) {
            if (events[eventIndex].type == BG_EVENT_TYPE_HIDDEN_ITEM) {
                if (BgEvent_IsHiddenItemAvailable(fieldSystem, &events[eventIndex]) == TRUE) {
                    return events[eventIndex].script;
                }
            } else {
                if (BgEvent_CheckPlayerFacingDirection(fieldSystem, &events[eventIndex]) == TRUE) {
                    return events[eventIndex].script;
                }
            }
        }
    }

    return 0xffff;
}

u8 BgEvent_IsHiddenItemAvailable(FieldSystem *fieldSystem, const BgEvent *bgEvent)
{
    if (bgEvent->type != BG_EVENT_TYPE_HIDDEN_ITEM) {
        return FALSE;
    }

    if (FieldSystem_CheckFlag(fieldSystem, Script_GetHiddenItemFlag(bgEvent->script)) == TRUE) {
        return FALSE;
    }

    return TRUE;
}

u8 BgEvent_CheckPlayerFacingDirection(FieldSystem *fieldSystem, const BgEvent *bgEvent)
{
    if (bgEvent->playerFacingDir == BG_EVENT_DIR_ALL) {
        return TRUE;
    }

    switch (PlayerAvatar_GetFacingDir(fieldSystem->playerAvatar)) {
    case DIR_NORTH:
        if ((bgEvent->playerFacingDir == BG_EVENT_DIR_NORTH) || (bgEvent->playerFacingDir == BG_EVENT_DIR_NORTH_SOUTH)) {
            return TRUE;
        }
        break;
    case DIR_SOUTH:
        if ((bgEvent->playerFacingDir == BG_EVENT_DIR_SOUTH) || (bgEvent->playerFacingDir == BG_EVENT_DIR_NORTH_SOUTH)) {
            return TRUE;
        }
        break;
    case DIR_WEST:
        if ((bgEvent->playerFacingDir == BG_EVENT_DIR_WEST) || (bgEvent->playerFacingDir == BG_EVENT_DIR_WEST_EAST)) {
            return TRUE;
        }
        break;
    case DIR_EAST:
        if ((bgEvent->playerFacingDir == BG_EVENT_DIR_EAST) || (bgEvent->playerFacingDir == BG_EVENT_DIR_WEST_EAST)) {
            return TRUE;
        }
        break;
    }

    return FALSE;
}

u16 FieldEvent_GetInteractedWallSignScript(FieldSystem *fieldSystem, const BgEvent *bgEvents, int numBgEvents)
{
    int facingX, facingZ;
    int eventIndex;

    if (PlayerAvatar_GetFacingDir(fieldSystem->playerAvatar) != DIR_NORTH) {
        return 0xffff;
    }

    const BgEvent *events = bgEvents;
    sub_02036FA4(fieldSystem, &facingX, &facingZ);

    for (eventIndex = 0; eventIndex < numBgEvents; eventIndex++) {
        if ((facingX == events[eventIndex].x) && (facingZ == events[eventIndex].z) && (events[eventIndex].type == BG_EVENT_TYPE_WALL_SIGN)) {
            return events[eventIndex].script;
        }
    }

    return 0xffff;
}

u8 sub_0203CBE0(FieldSystem *fieldSystem, MapObject **param1)
{
    if (PlayerAvatar_GetFacingDir(fieldSystem->playerAvatar) != DIR_NORTH) {
        return 0;
    }

    if (sub_0203CA40(fieldSystem, param1) == 1) {
        u32 v0 = MapObject_GetGraphicsID(*param1);

        if ((v0 == 0x5b) || (v0 == 0x5c) || (v0 == 0x5d) || (v0 == 0x5e) || (v0 == 0x5f) || (v0 == 0x60)) {
            return 1;
        }
    }

    return 0;
}

u16 sub_0203CC14(FieldSystem *fieldSystem, void *param1, int param2)
{
    int v3;

    const CoordEvent *v0 = param1;
    int v1 = PlayerAvatar_GetXPos(fieldSystem->playerAvatar);
    int v2 = PlayerAvatar_GetZPos(fieldSystem->playerAvatar);

    for (v3 = 0; v3 < param2; v3++) {
        if ((v1 >= v0[v3].x) && (v1 < (v0[v3].x + v0[v3].width)) && (v2 >= v0[v3].z) && (v2 < (v0[v3].z + v0[v3].length)) && (FieldSystem_TryGetVar(fieldSystem, v0[v3].var) == v0[v3].value)) {
            return v0[v3].script;
        }
    }

    return 0xffff;
}
