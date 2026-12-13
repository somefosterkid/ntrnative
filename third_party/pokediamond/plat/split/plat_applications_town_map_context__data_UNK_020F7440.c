#include <nitro.h>
#include <string.h>

#include "generated/first_arrival_to_zones.h"
#include "generated/town_map_description_flag_types.h"

#include "applications/town_map/main.h"
#include "field/field_system.h"

#include "field_overworld_state.h"
#include "field_system.h"
#include "heap.h"
#include "location.h"
#include "map_header.h"
#include "map_matrix.h"
#include "overworld_map_history.h"
#include "player_avatar.h"
#include "save_player.h"
#include "script_manager.h"
#include "system_flags.h"
#include "system_vars.h"
#include "trainer_info.h"
#include "vars_flags.h"

typedef struct TownMapDescriptionFlags {
    u8 areaDescriptionFlagType;
    u8 areaDescriptionFlag;
    u8 landmarkDescriptionFlagType;
    u8 landmarkDescriptionFlag;
} TownMapDescriptionFlags;

typedef struct TownMapDistWorldMapOffset {
    int mapHeader;
    int x;
    int y;
    int z;
} TownMapDistWorldMapOffset;

void PerformTownMapDescriptionsChecks(FieldSystem *fieldSystem, TownMapContext *ctx, const char *flagsFilePath);

extern const TownMapDistWorldMapOffset sDistWorldMapOffsets[10];

const u8 sTownMapFlyLocationUnlockFlags[NUM_FLY_LOCATIONS] = {
    FIRST_ARRIVAL_TWINLEAF_TOWN,
    FIRST_ARRIVAL_SANDGEM_TOWN,
    FIRST_ARRIVAL_FLOAROMA_TOWN,
    FIRST_ARRIVAL_SOLACEON_TOWN,
    FIRST_ARRIVAL_CELESTIC_TOWN,
    FIRST_ARRIVAL_SURVIVAL_AREA,
    FIRST_ARRIVAL_RESORT_AREA,
    FIRST_ARRIVAL_JUBILIFE_CITY,
    FIRST_ARRIVAL_CANALAVE_CITY,
    FIRST_ARRIVAL_OREBURGH_CITY,
    FIRST_ARRIVAL_ETERNA_CITY,
    FIRST_ARRIVAL_HEARTHOME_CITY,
    FIRST_ARRIVAL_PASTORIA_CITY,
    FIRST_ARRIVAL_VEILSTONE_CITY,
    FIRST_ARRIVAL_SUNYSHORE_CITY,
    FIRST_ARRIVAL_SNOWPOINT_CITY,
    FIRST_ARRIVAL_FIGHT_AREA,
    FIRST_ARRIVAL_POKE_PARK_FRONT_GATE,
    FIRST_ARRIVAL_OUTSIDE_VICTORY_ROAD,
    FIRST_ARRIVAL_POKEMON_LEAGUE,
};

void TownMapContext_Init(FieldSystem *fieldSystem, TownMapContext *ctx, enum TownMapMode townMapMode);

void PerformTownMapDescriptionsChecks(FieldSystem *fieldSystem, TownMapContext *ctx, const char *flagsFilePath);
