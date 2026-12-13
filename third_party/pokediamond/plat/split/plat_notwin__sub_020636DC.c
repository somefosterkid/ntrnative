/* sub_020636DC: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/player_avatar.h"
#include "field/field_system.h"
#include "field_overworld_state.h"
#include "map_header.h"
#include "overworld_map_history.h"
#include "roaming_pokemon.h"
#include "spawn_locations.h"
#include "special_encounter.h"
#include "struct_defs/player_data.h"
#include "struct_defs/special_encounter.h"
#include "system_flags.h"
#include "vars_flags.h"

void sub_020636DC(FieldSystem *fieldSystem)
{
    if (fieldSystem->scopeMode == TRUE) {
        return;
    }

    if (CreateFlyLocationJournalEvent(fieldSystem) == FALSE) {
        CreateMapTransitionJournalEvent(fieldSystem);
    }

    SystemFlag_ClearOnCyclingRoad(SaveData_GetVarsFlags(fieldSystem->saveData));
    SystemFlag_HandleStrengthActive(SaveData_GetVarsFlags(fieldSystem->saveData), HANDLE_FLAG_CLEAR);

    TryUnlockFlyLocationByMap(fieldSystem, fieldSystem->location->mapHeaderID);
    SpecialEncounter_SetFluteFactor(SaveData_GetSpecialEncounters(fieldSystem->saveData), FLUTE_FACTOR_NONE);

    fieldSystem->unk74 = 0;

    {
        SpecialEncounter *speEnc = SaveData_GetSpecialEncounters(fieldSystem->saveData);
        RoamingPokemon_UpdatePlayerRecentRoutes(speEnc, fieldSystem->location->mapHeaderID);
    }

    if (!MapHeader_IsCave(fieldSystem->location->mapHeaderID)) {
        VarsFlags *varsFlags = SaveData_GetVarsFlags(fieldSystem->saveData);

        SystemFlag_ClearFlashActive(varsFlags);
        SystemFlag_ClearDefogActive(varsFlags);
    }

    {
        PlayerData *playerData = FieldOverworldState_GetPlayerData(SaveData_GetFieldOverworldState(fieldSystem->saveData));

        if (playerData->playerState == PLAYER_AVATAR_CYCLING && MapHeader_IsBikeAllowed(fieldSystem->location->mapHeaderID) == FALSE) {
            playerData->playerState = PLAYER_AVATAR_WALKING;
        } else if (playerData->playerState == PLAYER_AVATAR_SURFING) {
            playerData->playerState = PLAYER_AVATAR_WALKING;
        }
    }

    if (MapHeader_IsOnMainMatrix(fieldSystem->location->mapHeaderID)) {
        OverworldMapHistory *mapHistory = FieldOverworldState_GetMapHistory(SaveData_GetFieldOverworldState(fieldSystem->saveData));
        OverworldMapHistory_PushViaWarp(mapHistory, fieldSystem->location->x, fieldSystem->location->z);
    }
}
