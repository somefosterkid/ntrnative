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

static BOOL InitFieldSystemContinue(ApplicationManager *appMan, int *state);
static BOOL InitFieldSystemNewGame(ApplicationManager *appMan, int *state);
static BOOL ExecuteFieldProcesses(ApplicationManager *appMan, int *state);
static BOOL ReturnToTitleScreen(ApplicationManager *appMan, int *state);
static FieldSystem *InitFieldSystem(ApplicationManager *appMan);
static void TeardownFieldSystem(ApplicationManager *appMan);
void ExecuteAndCleanupIfDone(ApplicationManager **appManPtr);
BOOL HandleInputsEventsAndProcesses(FieldSystem *fieldSystem);
void HandleFieldInput(FieldSystem *fieldSystem);

extern FieldSystem *sFieldSystem;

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

BOOL HandleInputsEventsAndProcesses(FieldSystem *fieldSystem)
{
    HandleFieldInput(fieldSystem);
    if (FieldTask_Run(fieldSystem) == TRUE && fieldSystem->unk_04 != NULL) {
        FieldSystem_SendPoketchEvent(fieldSystem, POKETCH_EVENT_SLEEP, 0);
    }

    if (fieldSystem->processManager->parent) {
        ExecuteAndCleanupIfDone(&fieldSystem->processManager->parent);

        if (fieldSystem->processManager->parent == NULL) {
            Overlay_UnloadByID(FS_OVERLAY_ID(overlay5));
        }
    } else if (fieldSystem->processManager->child) {
        ExecuteAndCleanupIfDone(&fieldSystem->processManager->child);
    }

    // Does not match with return (expression)
    if (fieldSystem->processManager->kill
        && !fieldSystem->task
        && !fieldSystem->processManager->parent
        && !fieldSystem->processManager->child) {
        return TRUE;
    }

    return FALSE;
}

void HandleFieldInput(FieldSystem *fieldSystem);

void FieldSystem_PauseProcessing(void);

void FieldSystem_ResumeProcessing(void);

struct PoketchSystem *FieldSystem_GetPoketchSystem(void);

BgConfig *FieldSystem_GetBgConfig(void *fieldSystem);

SaveData *FieldSystem_GetSaveData(void *fieldSystem);
