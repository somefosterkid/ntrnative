#include "field_map_change_flags.h"

#include <nitro.h>
#include <string.h>

#include "constants/fieldmap.h"

#include "struct_defs/player_data.h"
#include "struct_defs/special_encounter.h"

#include "field/field_system.h"

#include "field_overworld_state.h"
#include "inlines.h"
#include "journal.h"
#include "location.h"
#include "map_header.h"
#include "overworld_map_history.h"
#include "player_avatar.h"
#include "roaming_pokemon.h"
#include "save_player.h"
#include "spawn_locations.h"
#include "special_encounter.h"
#include "system_flags.h"
#include "system_vars.h"
#include "vars_flags.h"

BOOL CreateFlyLocationJournalEvent(FieldSystem *fieldSystem);
static BOOL CreateMapTransitionJournalEvent(FieldSystem *fieldSystem);

void FieldSystem_SetTemporaryMapChange(FieldSystem *fieldSystem, BOOL temporaryMapChange);

void FieldSystem_InitFlagsOnMapChange(FieldSystem *fieldSystem);

void FieldSystem_InitFlagsWarp(FieldSystem *fieldSystem);

void FieldSystem_SetFlyFlags(FieldSystem *fieldSystem);

void FieldSystem_SetTeleportFlags(FieldSystem *fieldSystem);

void FieldSystem_SetEscapeFlags(FieldSystem *fieldSystem);

void FieldSystem_ClearPartnerTrainer(FieldSystem *fieldSystem);

void FieldSystem_RandomizeRoamingPokemonLocations(FieldSystem *fieldSystem);

BOOL CreateFlyLocationJournalEvent(FieldSystem *fieldSystem)
{
    int flyLocation = GetMapFlyWarpId(fieldSystem->location->mapHeaderID);

    if (flyLocation != MAP_HEADER_EVERYWHERE && CheckFlyLocationUnlocked(fieldSystem, flyLocation) == FALSE) {
        JournalEntry_CreateAndSaveEventArrivedInLocation(fieldSystem->journalEntry, fieldSystem->location->mapHeaderID, HEAP_ID_FIELD3);
        return TRUE;
    }

    return FALSE;
}

BOOL CreateMapTransitionJournalEvent(FieldSystem *fieldSystem);
