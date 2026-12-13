#include "pch/global_pch.h"
#include "overlay005/field_control.h"
#ifndef WARP_ID_DYNAMIC
#define WARP_ID_DYNAMIC 256
#endif

#include <nitro.h>
#include <string.h>

#include "constants/field/dynamic_map_features.h"
#include "constants/field/script_ranges.h"
#include "constants/field_poison.h"
#include "constants/map_object.h"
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
BOOL Field_DistortionInteract(FieldSystem *fieldSystem, MapObject **object);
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

BOOL Field_CheckMapTransition(FieldSystem *fieldSystem, const FieldInput *input)
{
    if (input->transitionDir == DIR_NONE) {
        return FALSE;
    }

    // D/P: no dynamic map feature check
    if (VeilstoneGym_HitPunchingBag(fieldSystem)) {
        return TRUE;
    }

    int playerX, playerZ;
    Field_Step(fieldSystem, &playerX, &playerZ);

    if (TerrainCollisionManager_CheckCollision(fieldSystem, playerX, playerZ) == FALSE) {
        return FALSE;
    }

    u8 tileBehavior;
    Location nextMap;

    if (Field_MapConnection(fieldSystem, playerX, playerZ, &nextMap) && input->transitionDir != DIR_NONE) {
        tileBehavior = TerrainCollisionManager_GetTileBehavior(fieldSystem, playerX, playerZ);

        if (TileBehavior_IsDoor(tileBehavior)) {
            // D/P: no Hearthome Gym door check
            sub_02056BDC(fieldSystem, nextMap.mapHeaderID, nextMap.warpId, 0, 0, input->transitionDir, 1);

            return TRUE;
        }
    }

    Field_GetPlayerPos(fieldSystem, &playerX, &playerZ);

    tileBehavior = TerrainCollisionManager_GetTileBehavior(fieldSystem, playerX, playerZ);

    if (TileBehavior_IsWarpEntranceEast(tileBehavior) || TileBehavior_IsWarpEast(tileBehavior)) {
        if (input->transitionDir != DIR_EAST) {
            return FALSE;
        }
    } else if (TileBehavior_IsWarpEntranceWest(tileBehavior) || TileBehavior_IsWarpWest(tileBehavior)) {
        if (input->transitionDir != DIR_WEST) {
            return FALSE;
        }
    } else if (TileBehavior_IsWarpEntranceSouth(tileBehavior) || TileBehavior_IsWarpSouth(tileBehavior)) {
        if (input->transitionDir != DIR_SOUTH) {
            return FALSE;
        }
    } else if (TileBehavior_IsWarpStairsEast(tileBehavior)) {
        if (input->transitionDir != DIR_EAST) {
            return FALSE;
        }
    } else if (TileBehavior_IsWarpStairsWest(tileBehavior)) {
        if (input->transitionDir != DIR_WEST) {
            return FALSE;
        }
    }

    if (Field_MapConnection(fieldSystem, playerX, playerZ, &nextMap) == FALSE) {
        return FALSE;
    }

    int transitionType;

    if (TileBehavior_IsDoor(tileBehavior)) {
        transitionType = 1;
    } else if (TileBehavior_IsWarpStairsEast(tileBehavior)) {
        transitionType = 3;
    } else if (TileBehavior_IsWarpStairsWest(tileBehavior)) {
        transitionType = 3;
    } else if (TileBehavior_IsWarpEntranceEast(tileBehavior) || TileBehavior_IsWarpEast(tileBehavior)
        || TileBehavior_IsWarpEntranceWest(tileBehavior) || TileBehavior_IsWarpWest(tileBehavior)
        || TileBehavior_IsWarpEntranceSouth(tileBehavior) || TileBehavior_IsWarpSouth(tileBehavior)) {
        sub_02056C18(fieldSystem, nextMap.mapHeaderID, nextMap.warpId, 0, 0, input->transitionDir);
        return TRUE;
    } else {
        return FALSE;
    }

    // these statements are unreachable, but required for matching
    sub_02056BDC(fieldSystem, nextMap.mapHeaderID, nextMap.warpId, 0, 0, input->transitionDir, transitionType);

    return TRUE;
}

u16 Field_TileBehaviorToScript(FieldSystem *fieldSystem, u8 behavior)
{
    int playerDir = PlayerAvatar_GetFacingDir(fieldSystem->playerAvatar);

    if (TileBehavior_IsPC(behavior) && playerDir == DIR_NORTH) {
        return SCRIPT_ID(COMMON_SCRIPTS, 18);
    } else if (TileBehavior_IsSmallBookshelf1(behavior)) {
        return SCRIPT_ID(BG_EVENTS, 0);
    } else if (TileBehavior_IsSmallBookshelf2(behavior)) {
        return SCRIPT_ID(BG_EVENTS, 1);
    } else if (TileBehavior_IsBookshelf1(behavior)) {
        return SCRIPT_ID(BG_EVENTS, 2);
    } else if (TileBehavior_IsBookshelf2(behavior)) {
        return SCRIPT_ID(BG_EVENTS, 3);
    } else if (TileBehavior_IsTrashCan(behavior)) {
        return SCRIPT_ID(BG_EVENTS, 4);
    } else if (TileBehavior_IsMartShelf1(behavior)) {
        return SCRIPT_ID(BG_EVENTS, 5);
    } else if (TileBehavior_IsMartShelf2(behavior)) {
        return SCRIPT_ID(BG_EVENTS, 6);
    } else if (TileBehavior_IsMartShelf3(behavior)) {
        return SCRIPT_ID(BG_EVENTS, 7);
    } else if (TileBehavior_IsWaterfall(behavior)) {
        return SCRIPT_ID(FIELD_MOVES, 6);
    } else if (TileBehavior_IsTownMap(behavior)) {
        return SCRIPT_ID(BG_EVENTS, 8);
    } else if (TileBehavior_IsBikeParking(behavior)) {
        return SCRIPT_ID(COMMON_SCRIPTS, 30);
    } else if (TileBehavior_IsTV(behavior) && playerDir == DIR_NORTH) {
        return SCRIPT_ID(TV_BROADCAST, 0);
    }

    if (PlayerAvatar_CanUseRockClimb(behavior, playerDir)) {
        return SCRIPT_ID(FIELD_MOVES, 3);
    }

    if (PlayerAvatar_GetPlayerState(fieldSystem->playerAvatar) != PLAYER_AVATAR_SURFING) {
        TrainerInfo *info = SaveData_GetTrainerInfo(fieldSystem->saveData);
        int playerX = PlayerAvatar_GetXPos(fieldSystem->playerAvatar);

        // D/P: the current tile behavior (Plat: the Distortion World one)
        if (PlayerAvatar_CanUseSurf(fieldSystem->playerAvatar, TerrainCollisionManager_GetTileBehavior(fieldSystem, playerX, PlayerAvatar_GetZPos(fieldSystem->playerAvatar)), behavior) && TrainerInfo_HasBadge(info, 4)) {
            if (Party_HasMonWithMove(SaveData_GetParty(fieldSystem->saveData), MOVE_SURF) != PARTY_SLOT_NONE) {
                return SCRIPT_ID(FIELD_MOVES, 4);
            }
        }
    }

    return 0xffff;
}

BOOL Field_ProcessStep(FieldSystem *fieldSystem)
{
    // D/P: no dynamic map feature check, no Distortion World
    if (CanalaveGym_CheckIfPlayerOnPlatform(fieldSystem)) {
        return TRUE;
    }

    int playerDir = PlayerAvatar_GetFacingDir(fieldSystem->playerAvatar);

    if (ov5_021E1154(fieldSystem, fieldSystem->playerAvatar, playerDir) == TRUE) {
        return TRUE;
    }

    int playerX = PlayerAvatar_GetXPos(fieldSystem->playerAvatar);
    int playerZ = PlayerAvatar_GetZPos(fieldSystem->playerAvatar);
    u8 tileBehavior = TerrainCollisionManager_GetTileBehavior(fieldSystem, playerX, playerZ);

    if (Field_CheckCoordEvent(fieldSystem) == TRUE) {
        return TRUE;
    }

    if (Field_CheckTransition(fieldSystem, playerX, playerZ, tileBehavior) == TRUE) {
        Field_TrySetMapConnection(fieldSystem);
        return TRUE;
    }

    if (PlayerAvatar_CheckForcedMovement(fieldSystem->playerAvatar)) {
        return FALSE;
    }

    FieldSystem_SendPoketchEvent(fieldSystem, POKETCH_EVENT_PEDOMETER, 1);

    if (Field_UpdatePoison(fieldSystem) == TRUE) {
        return TRUE;
    }

    if (Field_UpdateSafari(fieldSystem) == TRUE) {
        return TRUE;
    }

    if (Field_UpdateDaycare(fieldSystem) == TRUE) {
        return TRUE;
    }

    if (Field_UpdateVsSeeker(fieldSystem) == TRUE) {
        return TRUE;
    }

    if (Field_UpdatePokeRadar(fieldSystem) == TRUE) {
        return TRUE;
    }

    if (Field_UpdateRepel(fieldSystem) == TRUE) {
        return TRUE;
    }

    if (Field_UpdateFriendship(fieldSystem)) {
        Field_CalculateFriendship(fieldSystem);
    }

    SystemVars_IncrementAmitySquareStepCount(SaveData_GetVarsFlags(fieldSystem->saveData));
    return FALSE;
}

BOOL Field_CheckCoordEvent(FieldSystem *fieldSystem);

BOOL Field_CheckTransition(FieldSystem *fieldSystem, const int playerX, const int playerZ, const u8 curTileBehavior);

BOOL Field_UpdateDaycare(FieldSystem *fieldSystem);

BOOL Field_UpdateVsSeeker(FieldSystem *fieldSystem);

BOOL Field_UpdatePokeRadar(FieldSystem *fieldSystem);

BOOL Field_UpdateRepel(FieldSystem *fieldSystem);

BOOL Field_UpdateFriendship(FieldSystem *fieldSystem);

void Field_CalculateFriendship(FieldSystem *fieldSystem);

BOOL Field_UpdatePoison(FieldSystem *fieldSystem);

BOOL Field_UpdateSafari(FieldSystem *fieldSystem);

void Field_GetPlayerPos(const FieldSystem *fieldSystem, int *playerX, int *playerZ);

void Field_Step(const FieldSystem *fieldSystem, int *playerX, int *playerZ);

void Field_StepInDirection(const FieldSystem *fieldSystem, int playerDir, int *playerX, int *playerZ);

u8 Field_CurrentTileBehavior(const FieldSystem *fieldSystem);

u8 Field_NextTileBehavior(const FieldSystem *fieldSystem);

BOOL Field_MapConnection(const FieldSystem *fieldSystem, int playerX, int playerZ, Location *nextMap);

void Field_SetMapConnection(FieldSystem *fieldSystem, const int playerX, const int playerZ, const int playerDir);

void Field_TrySetMapConnection(FieldSystem *fieldSystem);

BOOL Field_DistortionInteract(FieldSystem *fieldSystem, MapObject **object);
