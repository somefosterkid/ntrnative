#include "pch/global_pch.h"
#define FieldInput_Process ov05_021D8320
#define FieldInput_Process_Colosseum NintendoWFC_SetVoiceChatEnabled
#define FieldSystem_IsRunningTask sub_0204646C
#define ov5_021E0EEC ov05_021E7138
#define sub_0205805C sub_0204D6C0
#define sub_02058C40 sub_0204E2FC
#include "field/field_system.h"

#include <nitro.h>
#include <string.h>

#include "constants/field/map_load.h"
#include "constants/fieldmap.h"
#include "constants/heap.h"
#include "generated/signpost_commands.h"

#include "applications/poketch/poketch_system.h"
#include "applications/title_screen.h"
#include "field/field_system_sub2_t.h"
#include "overlay005/field_control.h"
#include "overlay005/fieldmap.h"
#include "overlay005/map_name_popup.h"
#include "overlay005/ov5_021DFB54.h"
#include "overlay005/ov5_021EA714.h"
#include "overlay005/signpost.h"

#include "bag.h"
#include "bg_window.h"
#include "comm_player_manager.h"
#include "communication_system.h"
#include "field_map_change.h"
#include "field_overworld_state.h"
#include "field_system.h"
#include "field_task.h"
#include "game_overlay.h"
#include "heap.h"
#include "main.h"
#include "map_header_data.h"
#include "map_matrix.h"
#include "overlay_manager.h"
#include "player_move.h"
#include "pokedex_memory.h"
#include "pokeradar.h"
#include "savedata.h"
#include "system.h"
#include "unk_0209C370.h"

FS_EXTERN_OVERLAY(overlay5);
FS_EXTERN_OVERLAY(game_opening);

BOOL InitFieldSystemContinue(ApplicationManager *appMan, int *state);
BOOL InitFieldSystemNewGame(ApplicationManager *appMan, int *state);
BOOL ExecuteFieldProcesses(ApplicationManager *appMan, int *state);
BOOL ReturnToTitleScreen(ApplicationManager *appMan, int *state);
FieldSystem *InitFieldSystem(ApplicationManager *appMan);
void TeardownFieldSystem(ApplicationManager *appMan);
void ExecuteAndCleanupIfDone(ApplicationManager **appManPtr);
BOOL HandleInputsEventsAndProcesses(FieldSystem *fieldSystem);
void HandleFieldInput(FieldSystem *fieldSystem);

#if defined(SDK_PORT) || defined(NONMATCHING)
extern FieldSystem *sFieldSystem __asm__("dp_plat_field_system_sFieldSystem");
#else
extern FieldSystem *sFieldSystem;
#endif

BOOL InitFieldSystemContinue(ApplicationManager *appMan, int *state);

BOOL InitFieldSystemNewGame(ApplicationManager *appMan, int *state);

BOOL ExecuteFieldProcesses(ApplicationManager *appMan, int *state);

BOOL ReturnToTitleScreen(ApplicationManager *appMan, int *state);

extern const ApplicationManagerTemplate gFieldSystemNewGameTemplate;

extern const ApplicationManagerTemplate gFieldSystemContinueTemplate;

void FieldSystem_StartFieldMapInner(FieldSystem *fieldSystem);

void FieldSystem_FlagNotRunningFieldMap(FieldSystem *fieldSystem);

BOOL FieldSystem_HasParentProcess(FieldSystem *fieldSystem);

BOOL FieldSystem_IsRunningFieldMapInner(FieldSystem *fieldSystem);

BOOL FieldSystem_HasChildProcess(FieldSystem *fieldSystem);

void FieldSystem_StartChildProcess(FieldSystem *fieldSystem, const ApplicationManagerTemplate *appTemplate, void *appArgs);

FieldSystem *InitFieldSystem(ApplicationManager *appMan);

void TeardownFieldSystem(ApplicationManager *appMan);

void ExecuteAndCleanupIfDone(ApplicationManager **appManPtr);

BOOL HandleInputsEventsAndProcesses(FieldSystem *fieldSystem);

void HandleFieldInput(FieldSystem *fieldSystem)
{
    BOOL processInput = FALSE;
    if (!fieldSystem->processManager->pause && fieldSystem->runningFieldMap && FieldSystem_IsRunningTask(fieldSystem) == FALSE) {
        processInput = TRUE;
    }

    FieldInput fieldInput;
    if (processInput) {
        PlayerAvatar_UpdatePlayerMoveState(fieldSystem->playerAvatar);
        FieldInput_Update(&fieldInput, fieldSystem, gSystem.pressedKeys, gSystem.heldKeys);
    }

    enum MapLoadType loadType = fieldSystem->mapLoadType;
    if (fieldSystem->location->mapHeaderID == MAP_HEADER_BATTLE_TOWER) {
        loadType = MAP_LOAD_TYPE_OVERWORLD;
    }

    switch (loadType) {
    case MAP_LOAD_TYPE_UNDERGROUND:
        if (processInput && sub_02058C40()) {
            FieldInput_Process_Underground(&fieldInput, fieldSystem);
        }

        sub_0205805C(fieldSystem, processInput);
        break;

    case MAP_LOAD_TYPE_COLOSSEUM:
        if (processInput) {
            if (sub_02058C40()) {
                if (FieldInput_Process_Colosseum(&fieldInput, fieldSystem) == TRUE) {
                    processInput = FALSE;
                }
            } else {
                processInput = FALSE;
            }
        }

        sub_0205805C(fieldSystem, processInput);
        break;

    case MAP_LOAD_TYPE_UNION:
        if (processInput) {
            if (FieldInput_Process_UnionRoom(&fieldInput, fieldSystem) != TRUE) {
                PlayerAvatar_MoveMain(fieldSystem->playerAvatar, fieldSystem->landDataMan, -1, fieldInput.pressedKeys, fieldInput.heldKeys, 0);
            }
        }
        break;

    case MAP_LOAD_TYPE_BATTLE_TOWER:
        if (processInput) {
            if (FieldInput_Process_BattleTower(&fieldInput, fieldSystem) == TRUE) {
                MapNamePopUp_Hide(fieldSystem->unk_04->mapPopup);
                Signpost_DoCommand(fieldSystem, SIGNPOST_CMD_REMOVE);
                ov5_021E0EEC(fieldSystem->playerAvatar);
                FieldSystem_SendPoketchEvent(fieldSystem, POKETCH_EVENT_SLEEP, 1);
            } else {
                if (gSystem.pressedKeys & PAD_BUTTON_A) {
                    MapNamePopUp_Hide(fieldSystem->unk_04->mapPopup);
                }

                BOOL tappedPoketch = FALSE;
                PoketchSystem *poketchSys = FieldSystem_GetPoketchSystem();
                if (poketchSys != NULL) {
                    tappedPoketch = PoketchSystem_IsTapped(poketchSys);
                }

                PlayerAvatar_MoveMain(fieldSystem->playerAvatar, fieldSystem->landDataMan, -1, fieldInput.pressedKeys, fieldInput.heldKeys, tappedPoketch);
            }
        }
        break;

    default:
        if (processInput) {
            if (FieldInput_Process(&fieldInput, fieldSystem) == TRUE) {
                MapNamePopUp_Hide(fieldSystem->unk_04->mapPopup);
                Signpost_DoCommand(fieldSystem, SIGNPOST_CMD_REMOVE);
                PlayerAvatar_ClearMoveState(fieldSystem->playerAvatar);
                ov5_021E0EEC(fieldSystem->playerAvatar);
                FieldSystem_SendPoketchEvent(fieldSystem, POKETCH_EVENT_SLEEP, 1);
            } else {
                if (gSystem.pressedKeys & PAD_BUTTON_A) {
                    MapNamePopUp_Hide(fieldSystem->unk_04->mapPopup);
                }

                BOOL tappedPoketch = 0;
                PoketchSystem *poketchSys = FieldSystem_GetPoketchSystem();
                if (poketchSys != NULL) {
                    tappedPoketch = PoketchSystem_IsTapped(poketchSys);
                }

                PlayerAvatar_MoveMain(fieldSystem->playerAvatar, fieldSystem->landDataMan, -1, fieldInput.pressedKeys, fieldInput.heldKeys, tappedPoketch);
            }
        }
        break;
    }
}

void FieldSystem_PauseProcessing(void);

void FieldSystem_ResumeProcessing(void);

struct PoketchSystem *FieldSystem_GetPoketchSystem(void);

BgConfig *FieldSystem_GetBgConfig(void *fieldSystem);

SaveData *FieldSystem_GetSaveData(void *fieldSystem);
