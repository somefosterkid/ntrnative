#include "overlay005/field_control.h"

#include <nitro.h>
#include <string.h>

#include "constants/field/dynamic_map_features.h"
#include "constants/field_poison.h"
#include "constants/player_avatar.h"
#include "generated/game_records.h"
#include "generated/trainer_score_events.h"

#include "struct_decls/map_object.h"
#include "struct_defs/daycare.h"

#include "field/field_system.h"
#include "field/field_system_sub2_t.h"
#include "overlay005/daycare.h"
#include "overlay005/honey_tree.h"
#include "overlay005/ov5_021DFB54.h"
#include "overlay005/ov5_021E1154.h"
#include "overlay005/ov5_021EA714.h"
#include "overlay005/ov5_021EF4BC.h"
#include "overlay005/villa_furniture.h"
#include "overlay005/vs_seeker.h"
#include "overlay006/repel_step_update.h"
#include "overlay006/wild_encounters.h"
#include "overlay008/gym_features.h"
#include "overlay009/ov9_02249960.h"
#include "underground/manager.h"

#include "catching_show.h"
#include "comm_manager.h"
#include "comm_player_manager.h"
#include "communication_information.h"
#include "communication_system.h"
#include "daycare_save.h"
#include "encounter.h"
#include "field_comm_manager.h"
#include "field_map_change.h"
#include "field_overworld_state.h"
#include "game_records.h"
#include "inlines.h"
#include "item_use_functions.h"
#include "location.h"
#include "map_header.h"
#include "map_header_data.h"
#include "map_object.h"
#include "map_tile_behavior.h"
#include "party.h"
#include "persisted_map_features_init.h"
#include "player_avatar.h"
#include "player_move.h"
#include "pokemon.h"
#include "pokeradar.h"
#include "save_player.h"
#include "script_manager.h"
#include "sound_playback.h"
#include "start_menu.h"
#include "system.h"
#include "system_flags.h"
#include "system_vars.h"
#include "terrain_collision_manager.h"
#include "trainer_encounter.h"
#include "trainer_info.h"
#include "union_room.h"
#include "unk_0203C954.h"
#include "unk_02054884.h"
#include "unk_02056B30.h"
#include "unk_0205A0D8.h"
#include "vars_flags.h"
#include "wireless_manager.h"

BOOL Field_CheckMapTransition(FieldSystem *fieldSystem, const FieldInput *input);
u16 Field_TileBehaviorToScript(FieldSystem *fieldSystem, u8 behavior);
BOOL Field_CheckWildEncounter(FieldSystem *fieldSystem);
BOOL Field_ProcessStep(FieldSystem *fieldSystem);
BOOL Field_CheckCoordEvent(FieldSystem *fieldSystem);
BOOL Field_CheckTransition(FieldSystem *fieldSystem, const int playerX, const int playerZ, const u8 curTileBehavior);
BOOL Field_UpdateDaycare(FieldSystem *fieldSystem);
BOOL Field_UpdatePoison(FieldSystem *fieldSystem);
BOOL Field_UpdateSafari(FieldSystem *fieldSystem);
BOOL Field_UpdateVsSeeker(FieldSystem *fieldSystem);
BOOL Field_UpdatePokeRadar(FieldSystem *fieldSystem);
BOOL Field_CheckSign(FieldSystem *fieldSystem);
BOOL Field_UpdateRepel(FieldSystem *fieldSystem);
BOOL Field_UpdateFriendship(FieldSystem *fieldSystem);
void Field_CalculateFriendship(FieldSystem *fieldSystem);
void Field_GetPlayerPos(const FieldSystem *fieldSystem, int *playerX, int *playerZ);
void Field_Step(const FieldSystem *fieldSystem, int *playerX, int *playerZ);
void Field_StepInDirection(const FieldSystem *fieldSystem, int playerDir, int *playerX, int *playerZ);
u8 Field_CurrentTileBehavior(const FieldSystem *fieldSystem);
u8 Field_NextTileBehavior(const FieldSystem *fieldSystem);
BOOL Field_MapConnection(const FieldSystem *fieldSystem, int playerX, int playerZ, Location *nextMap);
void Field_TrySetMapConnection(FieldSystem *fieldSystem);
static BOOL Field_DistortionInteract(FieldSystem *fieldSystem, MapObject **object);
int Field_CheckTrainerInfo(void);

void FieldInput_Clear(FieldInput *input);

void FieldInput_Update(FieldInput *input, FieldSystem *fieldSystem, u16 pressedKeys, u16 heldKeys);

BOOL FieldInput_Process(const FieldInput *input, FieldSystem *fieldSystem);

BOOL Field_CheckSign(FieldSystem *fieldSystem);

BOOL FieldInput_Process_Underground(FieldInput *input, FieldSystem *fieldSystem);

BOOL FieldInput_Process_Colosseum(FieldInput *input, FieldSystem *fieldSystem);

int Field_CheckTrainerInfo(void);

BOOL FieldInput_Process_UnionRoom(const FieldInput *input, FieldSystem *fieldSystem);

int FieldInput_Process_BattleTower(const FieldInput *input, FieldSystem *fieldSystem);

BOOL Field_CheckWildEncounter(FieldSystem *fieldSystem);

BOOL Field_CheckMapTransition(FieldSystem *fieldSystem, const FieldInput *input);

u16 Field_TileBehaviorToScript(FieldSystem *fieldSystem, u8 behavior);

BOOL Field_ProcessStep(FieldSystem *fieldSystem);

BOOL Field_CheckCoordEvent(FieldSystem *fieldSystem);

BOOL Field_CheckTransition(FieldSystem *fieldSystem, const int playerX, const int playerZ, const u8 curTileBehavior);

BOOL Field_UpdateDaycare(FieldSystem *fieldSystem)
{
    Party *party = SaveData_GetParty(fieldSystem->saveData);
    Daycare *daycare = SaveData_GetDaycare(fieldSystem->saveData);

    if (Daycare_Update(daycare, party, fieldSystem) == TRUE) {
        GameRecords *records = SaveData_GetGameRecords(fieldSystem->saveData);

        GameRecords_IncrementRecordValue(records, RECORD_EGGS_HATCHED);
        GameRecords_IncrementTrainerScore(records, TRAINER_SCORE_EVENT_UNK_15);
        ScriptManager_Set(fieldSystem, SCRIPT_ID(COMMON_SCRIPTS, 31), NULL);

        return TRUE;
    }

    return FALSE;
}

BOOL Field_UpdateVsSeeker(FieldSystem *fieldSystem)
{
    VsSeeker_UpdateStepCount(fieldSystem);
    return FALSE;
}

BOOL Field_UpdatePokeRadar(FieldSystem *fieldSystem)
{
    RadarChargeStep(fieldSystem);
    return FALSE;
}

BOOL Field_UpdateRepel(FieldSystem *fieldSystem)
{
    return Repel_UpdateSteps(fieldSystem->saveData, fieldSystem);
}

BOOL Field_UpdateFriendship(FieldSystem *fieldSystem)
{
    VarsFlags *vars;
    BOOL ret = FALSE;

    vars = SaveData_GetVarsFlags(fieldSystem->saveData);
    u16 steps = SystemVars_GetFriendshipStepCount(vars);

    steps++;

    if (steps >= 128) {
        steps = 0;
        ret = TRUE;
    }

    SystemVars_SetFriendshipStepCount(vars, steps);

    return ret;
}

void Field_CalculateFriendship(FieldSystem *fieldSystem)
{
    // C99-style declarations don't match
    int i, partyCount;
    Party *party = SaveData_GetParty(fieldSystem->saveData);
    u16 mapID = MapHeader_GetMapLabelTextID(fieldSystem->location->mapHeaderID);

    partyCount = Party_GetCurrentCount(party);

    for (i = 0; i < partyCount; i++) {
        Pokemon *mon = Party_GetPokemonBySlotIndex(party, i);
        Pokemon_UpdateFriendship(mon, FRIENDSHIP_EVENT_WALK_CYCLE, mapID);
    }
}

BOOL Field_UpdatePoison(FieldSystem *fieldSystem)
{
    Party *party = SaveData_GetParty(fieldSystem->saveData);
    u16 *poisonSteps = FieldOverworldState_GetPoisonStepCount(SaveData_GetFieldOverworldState(fieldSystem->saveData));

    (*poisonSteps)++;
    (*poisonSteps) %= 4;

    if (*poisonSteps != 0) {
        return FALSE;
    }

    switch (Pokemon_DoPoisonDamage(party, MapHeader_GetMapLabelTextID(fieldSystem->location->mapHeaderID))) {
    case FLDPSN_NONE:
        return FALSE;
    case FLDPSN_POISONED:
        Field_DoPoisonEffect(fieldSystem->unk_04->unk_20);
        return FALSE;
    case FLDPSN_FAINTED:
        Field_DoPoisonEffect(fieldSystem->unk_04->unk_20);
        ScriptManager_Set(fieldSystem, SCRIPT_ID(COMMON_SCRIPTS, 3), NULL);
        return TRUE;
    }

    return FALSE;
}

BOOL Field_UpdateSafari(FieldSystem *fieldSystem)
{
    if (SystemFlag_CheckSafariGameActive(SaveData_GetVarsFlags(fieldSystem->saveData)) == FALSE) {
        return FALSE;
    }

    u16 *balls = FieldOverworldState_GetSafariBallCount(SaveData_GetFieldOverworldState(fieldSystem->saveData));

    if (*balls == 0) {
        ScriptManager_Set(fieldSystem, SCRIPT_ID(SAFARI_GAME, 2), NULL);
        return TRUE;
    }

    u16 *steps = FieldOverworldState_GetSafariStepCount(SaveData_GetFieldOverworldState(fieldSystem->saveData));
    (*steps)++;

    if (*steps >= 500) {
        ScriptManager_Set(fieldSystem, SCRIPT_ID(SAFARI_GAME, 1), NULL);
        return TRUE;
    }

    return FALSE;
}

void Field_GetPlayerPos(const FieldSystem *fieldSystem, int *playerX, int *playerZ);

void Field_Step(const FieldSystem *fieldSystem, int *playerX, int *playerZ);

void Field_StepInDirection(const FieldSystem *fieldSystem, int playerDir, int *playerX, int *playerZ);

u8 Field_CurrentTileBehavior(const FieldSystem *fieldSystem);

u8 Field_NextTileBehavior(const FieldSystem *fieldSystem);

BOOL Field_MapConnection(const FieldSystem *fieldSystem, int playerX, int playerZ, Location *nextMap);

void Field_SetMapConnection(FieldSystem *fieldSystem, const int playerX, const int playerZ, const int playerDir);

void Field_TrySetMapConnection(FieldSystem *fieldSystem);

BOOL Field_DistortionInteract(FieldSystem *fieldSystem, MapObject **object);
