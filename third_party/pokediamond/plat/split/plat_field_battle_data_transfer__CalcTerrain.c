#include "field_battle_data_transfer.h"

#include <nitro.h>
#include <string.h>

#include "constants/battle.h"
#include "constants/heap.h"
#include "constants/narc.h"
#include "constants/overworld_weather.h"
#include "constants/pokemon.h"
#include "constants/string.h"
#include "generated/items.h"
#include "generated/species.h"

#include "struct_defs/chatot_cry.h"
#include "struct_defs/player_data.h"
#include "struct_defs/trainer.h"

#include "applications/pokemon_summary_screen/main.h"
#include "field/field_system.h"
#include "savedata/save_table.h"

#include "appearance.h"
#include "bag.h"
#include "battle_regulation.h"
#include "charcode_util.h"
#include "chatot_cry.h"
#include "comm_manager.h"
#include "communication_system.h"
#include "field_overworld_state.h"
#include "game_options.h"
#include "game_records.h"
#include "heap.h"
#include "journal.h"
#include "map_header.h"
#include "map_tile_behavior.h"
#include "message.h"
#include "pal_pad.h"
#include "party.h"
#include "player_avatar.h"
#include "pokedex.h"
#include "pokemon.h"
#include "poketch.h"
#include "rtc.h"
#include "save_player.h"
#include "savedata.h"
#include "string_gf.h"
#include "system.h"
#include "system_data.h"
#include "system_flags.h"
#include "system_vars.h"
#include "terrain_collision_manager.h"
#include "trainer_info.h"
#include "tv_segment.h"
#include "unk_0203266C.h"
#include "unk_020559DC.h"
#include "vars_flags.h"

#include "res/text/bank/location_names.h"

extern const int sTerrainForBackground[12];
int CalcTerrain(const FieldSystem *fieldSystem, enum BattleBackground background);
void SetBackgroundAndTerrain(FieldBattleDTO *dto, const FieldSystem *fieldSystem);

FieldBattleDTO *FieldBattleDTO_New(enum HeapID heapID, u32 battleType);

extern const int sTerrainForBackground[12];
int CalcTerrain(const FieldSystem *fieldSystem, enum BattleBackground background)
{
    u8 behavior = TerrainCollisionManager_GetTileBehavior(fieldSystem, fieldSystem->location->x, fieldSystem->location->z);
    if (TileBehavior_IsIce(behavior)) {
        return TERRAIN_ICE;
    } else if (TileBehavior_IsTallGrass(behavior) || TileBehavior_IsVeryTallGrass(behavior)) {
        return TERRAIN_GRASS;
    } else if (TileBehavior_IsSand(behavior)) {
        return TERRAIN_SAND;
    } else if (TileBehavior_IsSnow(behavior)) {
        return TERRAIN_SNOW;
    } else if (TileBehavior_IsMud(behavior) || TileBehavior_IsMudWithGrass(behavior)) {
        return TERRAIN_GREAT_MARSH;
    } else if (TileBehavior_IsCaveFloor(behavior)) {
        return TERRAIN_CAVE;
    }

    if (TileBehavior_IsSurfable(behavior)) {
        return TERRAIN_WATER;
    }

    if (background < NELEMS(sTerrainForBackground)) {
        return sTerrainForBackground[background];
    }

    GF_ASSERT(FALSE);
    return 12;
}
