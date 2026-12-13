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
static BOOL Field_CheckWildEncounter(FieldSystem *fieldSystem);
static BOOL Field_ProcessStep(FieldSystem *fieldSystem);
static BOOL Field_CheckCoordEvent(FieldSystem *fieldSystem);
static BOOL Field_CheckTransition(FieldSystem *fieldSystem, const int playerX, const int playerZ, const u8 curTileBehavior);
static BOOL Field_UpdateDaycare(FieldSystem *fieldSystem);
static BOOL Field_UpdatePoison(FieldSystem *fieldSystem);
static BOOL Field_UpdateSafari(FieldSystem *fieldSystem);
static BOOL Field_UpdateVsSeeker(FieldSystem *fieldSystem);
static BOOL Field_UpdatePokeRadar(FieldSystem *fieldSystem);
static BOOL Field_CheckSign(FieldSystem *fieldSystem);
static BOOL Field_UpdateRepel(FieldSystem *fieldSystem);
static BOOL Field_UpdateFriendship(FieldSystem *fieldSystem);
static void Field_CalculateFriendship(FieldSystem *fieldSystem);
static void Field_GetPlayerPos(const FieldSystem *fieldSystem, int *playerX, int *playerZ);
static void Field_Step(const FieldSystem *fieldSystem, int *playerX, int *playerZ);
static void Field_StepInDirection(const FieldSystem *fieldSystem, int playerDir, int *playerX, int *playerZ);
static u8 Field_CurrentTileBehavior(const FieldSystem *fieldSystem);
u8 Field_NextTileBehavior(const FieldSystem *fieldSystem);
static BOOL Field_MapConnection(const FieldSystem *fieldSystem, int playerX, int playerZ, Location *nextMap);
static void Field_TrySetMapConnection(FieldSystem *fieldSystem);
static BOOL Field_DistortionInteract(FieldSystem *fieldSystem, MapObject **object);
static int Field_CheckTrainerInfo(void);

void FieldInput_Clear(FieldInput *input);

void FieldInput_Update(FieldInput *input, FieldSystem *fieldSystem, u16 pressedKeys, u16 heldKeys);

BOOL FieldInput_Process(const FieldInput *input, FieldSystem *fieldSystem);

BOOL Field_CheckSign(FieldSystem *fieldSystem);

BOOL FieldInput_Process_Underground(FieldInput *input, FieldSystem *fieldSystem);

BOOL FieldInput_Process_Colosseum(FieldInput *input, FieldSystem *fieldSystem);

int Field_CheckTrainerInfo(void);

BOOL FieldInput_Process_UnionRoom(const FieldInput *input, FieldSystem *fieldSystem);

int FieldInput_Process_BattleTower(const FieldInput *input, FieldSystem *fieldSystem)
{
    if (input->dummy5 == FALSE && FieldSystem_RunInitScript(fieldSystem, INIT_SCRIPT_ON_FRAME_TABLE) == TRUE) {
        return TRUE;
    }

    if (input->interact) {
        MapObject *object;

        if (sub_02037090(fieldSystem, &object) == TRUE) {
            if (PlayerAvatar_CheckForceStopMovement(fieldSystem->playerAvatar) == TRUE) {
                PlayerAvatar_ForceStopMovement(fieldSystem->playerAvatar, PlayerAvatar_GetFacingDir(fieldSystem->playerAvatar));
            }

            if (MapObject_GetTrainerType(object) != 0x9) {
                ScriptManager_Set(fieldSystem, MapObject_GetScript(object), object);
            } else {
                ScriptManager_Set(fieldSystem, 0, object);
            }

            return TRUE;
        }

        int v2 = FieldEvent_GetInteractedBgEventScript(fieldSystem, MapHeaderData_GetBgEvents(fieldSystem), sub_02034AF8(fieldSystem));

        if (v2 != 0xffff) {
            ScriptManager_Set(fieldSystem, v2, NULL);
            return TRUE;
        }

        int tileScript = Field_TileBehaviorToScript(fieldSystem, Field_NextTileBehavior(fieldSystem));

        if (tileScript != 0xffff) {
            ScriptManager_Set(fieldSystem, tileScript, NULL);
            return TRUE;
        }
    }

    if (input->mapTransition && Field_CheckMapTransition(fieldSystem, input) == TRUE) {
        return TRUE;
    }

    if (input->registeredItem && sub_0205DB44(fieldSystem) == TRUE) {
        return TRUE;
    }

    if (input->menu) {
        Sound_PlayEffect(SEQ_SE_DP_WIN_OPEN_sseq);
        StartMenu_Open(fieldSystem);
        return TRUE;
    }

    return FALSE;
}

BOOL Field_CheckWildEncounter(FieldSystem *fieldSystem);

BOOL Field_CheckMapTransition(FieldSystem *fieldSystem, const FieldInput *input);

u16 Field_TileBehaviorToScript(FieldSystem *fieldSystem, u8 behavior);

BOOL Field_ProcessStep(FieldSystem *fieldSystem);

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
