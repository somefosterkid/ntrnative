#include "item_use_functions.h"
#include "nitro/types.h"
#include <nitro.h>
#include <string.h>
#include "constants/field/script_ranges.h"
#include "constants/savedata/vars_flags.h"
#include "struct_decls/map_object.h"
#include "applications/mail.h"
#include "applications/party_menu/defs.h"
#include "applications/party_menu/main.h"
#include "applications/poffin_case/main.h"
#include "field/field_system.h"
#include "overlay005/fieldmap.h"
#include "overlay005/fishing.h"
#include "overlay005/ov5_021DFB54.h"
#include "overlay005/ov5_021F007C.h"
#include "overlay005/save_info_window.h"
#include "overlay005/struct_ov5_021F0468_decl.h"
#include "overlay006/field_warp.h"
#include "savedata/save_table.h"
#include "bag.h"
#include "bag_context.h"
#include "berry_patch_manager.h"
#include "bg_window.h"
#include "field_bgm.h"
#include "field_map_change.h"
#include "field_message.h"
#include "field_system.h"
#include "field_task.h"
#include "game_options.h"
#include "heap.h"
#include "item.h"
#include "item_use_functions.h"
#include "items.h"
#include "mail.h"
#include "map_header.h"
#include "map_header_data.h"
#include "map_object.h"
#include "map_object_move.h"
#include "map_tile_behavior.h"
#include "party.h"
#include "player_avatar.h"
#include "player_move.h"
#include "pokedex.h"
#include "pokeradar.h"
#include "render_window.h"
#include "save_player.h"
#include "screen_fade.h"
#include "script_manager.h"
#include "sound.h"
#include "start_menu.h"
#include "string_gf.h"
#include "system.h"
#include "system_flags.h"
#include "system_vars.h"
#include "terrain_collision_manager.h"
#include "unk_0203C954.h"
#include "unk_0203D1B8.h"
#include "unk_0206B9D8.h"
#include "vars_flags.h"
#include "res/text/bank/location_names.h"


enum ItemUseCheckResult CanUseBicycle(const ItemUseContext *usageContext)
{
    if (usageContext->hasPartner == TRUE) {
        return ITEM_USE_CANNOT_USE_WITH_PARTNER;
    }

    if (PlayerAvatar_IsOnCyclingRoad(usageContext->playerAvatar) == TRUE) {
        return ITEM_USE_CANNOT_DISMOUNT;
    }

    {
        MapObject *v1 = PlayerAvatar_GetMapObject(usageContext->playerAvatar);

        if (MapObject_IsOnBikeBridgeNorthSouth(v1, usageContext->currTileBehavior) == TRUE || MapObject_IsOnBikeBridgeEastWest(v1, usageContext->currTileBehavior) == TRUE) {
            return ITEM_USE_CANNOT_DISMOUNT;
        }
    }

    if (TileBehavior_IsVeryTallGrass(usageContext->currTileBehavior) == TRUE || TileBehavior_IsMud(usageContext->currTileBehavior) == TRUE || TileBehavior_IsMudWithGrass(usageContext->currTileBehavior) == TRUE) {
        return ITEM_USE_CANNOT_USE_GENERIC;
    }

    if (MapHeader_IsBikeAllowed(usageContext->mapHeaderID) == FALSE) {
        return ITEM_USE_CANNOT_USE_GENERIC;
    }

    if (usageContext->playerState == PLAYER_AVATAR_SURFING) {
        return ITEM_USE_CANNOT_USE_GENERIC;
    }

    return ITEM_USE_CAN_USE;
}
