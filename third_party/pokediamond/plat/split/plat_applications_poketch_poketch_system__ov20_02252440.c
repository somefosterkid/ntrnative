#include "applications/poketch/poketch_system.h"

#include <nitro.h>
#include <string.h>

#include "generated/genders.h"

#include "applications/poketch/poketch_button.h"
#include "applications/poketch/poketch_graphics.h"
#include "applications/poketch/poketch_task.h"
#include "field/field_system_decl.h"

#include "bg_window.h"
#include "enums.h"
#include "field_system.h"
#include "field_task.h"
#include "game_overlay.h"
#include "heap.h"
#include "inlines.h"
#include "poketch_memory.h"
#include "save_player.h"
#include "savedata.h"
#include "sound_playback.h"
#include "sys_task.h"
#include "touch_pad.h"
#include "touch_screen.h"
#include "trainer_info.h"

FS_EXTERN_OVERLAY(poketch_digital_watch);
FS_EXTERN_OVERLAY(poketch_stopwatch);
FS_EXTERN_OVERLAY(poketch_calculator);
FS_EXTERN_OVERLAY(poketch_memo_pad);
FS_EXTERN_OVERLAY(poketch_analog_watch);
FS_EXTERN_OVERLAY(poketch_dot_artist);
FS_EXTERN_OVERLAY(poketch_party_status);
FS_EXTERN_OVERLAY(poketch_friendship_checker);
FS_EXTERN_OVERLAY(poketch_dowsing_machine);
FS_EXTERN_OVERLAY(poketch_counter);
FS_EXTERN_OVERLAY(poketch_pedometer);
FS_EXTERN_OVERLAY(poketch_backlight_toggle);
FS_EXTERN_OVERLAY(poketch_unused_1);
FS_EXTERN_OVERLAY(poketch_unused_2);
FS_EXTERN_OVERLAY(poketch_daycare_checker);
FS_EXTERN_OVERLAY(poketch_roulette);
FS_EXTERN_OVERLAY(poketch_coin_toss);
FS_EXTERN_OVERLAY(poketch_move_tester);
FS_EXTERN_OVERLAY(poketch_matchup_checker);
FS_EXTERN_OVERLAY(poketch_alarm_clock);
FS_EXTERN_OVERLAY(poketch_kitchen_timer);
FS_EXTERN_OVERLAY(poketch_marking_map);
FS_EXTERN_OVERLAY(poketch_berry_searcher);
FS_EXTERN_OVERLAY(poketch_color_changer);
FS_EXTERN_OVERLAY(poketch_calendar);
FS_EXTERN_OVERLAY(poketch_link_searcher);
FS_EXTERN_OVERLAY(poketch_trainer_counter);
FS_EXTERN_OVERLAY(poketch_pokemon_history);
FS_EXTERN_OVERLAY(poketch_unused_4);

PoketchSystem *PoketchSystem_GetFromFieldSystem(void);
BOOL PoketchSystem_InitInternal(PoketchSystem *poketchSys);
void PoketchSystem_Shutdown(PoketchSystem *poketchSys);
void PoketchSystem_MainTask(SysTask *task, void *system);
void PoketchSystem_PostRender(SysTask *, void *system);
void PoketchSystem_SetState(PoketchSystem *poketchSys, u32 state);
void PoketchEvent_InitApp(PoketchSystem *poketchSys);
void PoketchEvent_UpdateApp(PoketchSystem *poketchSys);
void PoketchEvent_OnAppChange(PoketchSystem *poketchSys);
void PoketchEvent_OnShutdown(PoketchSystem *poketchSys);
void PoketchSystem_LoadApp(PoketchSystem *poketchSys, int appID);
void PoketchSystem_UnloadApp(PoketchSystem *poketchSys);
void PoketchSystem_InitApp(PoketchSystem *poketchSys, u32 param1);
BOOL PoketchSystem_IsAppInitialized(PoketchSystem *poketchSys);
void PoketchSystem_ShutdownApp(PoketchSystem *poketchSys);
BOOL PoketchSystem_IsAppShutdown(PoketchSystem *poketchSys);
BOOL PoketchSystem_ButtonInit(PoketchSystem *poketchSys);
void PoketchSystem_ButtonShutdown(PoketchSystem *poketchSys);
void PoketchSystem_ButtonUpdate(PoketchSystem *poketchSys);
void PoketchSystem_OnButtonEvent(u32 buttonID, u32 buttonEvent, u32 touchEvent, void *system);
BOOL PoketchSystem_StartTaskIfNotActive(PoketchGraphics_TaskData *taskData, u32 taskId);
static inline BOOL PoketchSystem_InsideScreenBounds(u32 x, u32 y);

// The order of this array determines the app order in the poketch.
static const struct {
    int appID;
    FSOverlayID overlayID;
} sAppOverlayIDs[] = {
    { POKETCH_APPID_DIGITALWATCH, FS_OVERLAY_ID(poketch_digital_watch) },
    { POKETCH_APPID_STOPWATCH, FS_OVERLAY_ID(poketch_stopwatch) },
    { POKETCH_APPID_CALCULATOR, FS_OVERLAY_ID(poketch_calculator) },
    { POKETCH_APPID_MEMOPAD, FS_OVERLAY_ID(poketch_memo_pad) },
    { POKETCH_APPID_ANALOGWATCH, FS_OVERLAY_ID(poketch_analog_watch) },
    { POKETCH_APPID_DOTART, FS_OVERLAY_ID(poketch_dot_artist) },
    { POKETCH_APPID_PARTYSTATUS, FS_OVERLAY_ID(poketch_party_status) },
    { POKETCH_APPID_FRIENDSHIPCHECKER, FS_OVERLAY_ID(poketch_friendship_checker) },
    { POKETCH_APPID_DOWSINGMACHINE, FS_OVERLAY_ID(poketch_dowsing_machine) },
    { POKETCH_APPID_COUNTER, FS_OVERLAY_ID(poketch_counter) },
    { POKETCH_APPID_PEDOMETER, FS_OVERLAY_ID(poketch_pedometer) },
    { POKETCH_APPID_DAYCARECHECKER, FS_OVERLAY_ID(poketch_daycare_checker) },
    { POKETCH_APPID_ROULETTE, FS_OVERLAY_ID(poketch_roulette) },
    { POKETCH_APPID_COINTOSS, FS_OVERLAY_ID(poketch_coin_toss) },
    { POKETCH_APPID_MOVETESTER, FS_OVERLAY_ID(poketch_move_tester) },
    { POKETCH_APPID_MATCHUPCHECKER, FS_OVERLAY_ID(poketch_matchup_checker) },
    { POKETCH_APPID_ALARMCLOCK, FS_OVERLAY_ID(poketch_alarm_clock) },
    { POKETCH_APPID_KITCHENTIMER, FS_OVERLAY_ID(poketch_kitchen_timer) },
    { POKETCH_APPID_MARKINGMAP, FS_OVERLAY_ID(poketch_marking_map) },
    { POKETCH_APPID_BERRYSEARCHER, FS_OVERLAY_ID(poketch_berry_searcher) },
    { POKETCH_APPID_COLORCHANGER, FS_OVERLAY_ID(poketch_color_changer) },
    { POKETCH_APPID_CALENDAR, FS_OVERLAY_ID(poketch_calendar) },
    { POKETCH_APPID_LINKSEARCHER, FS_OVERLAY_ID(poketch_link_searcher) },
    { POKETCH_APPID_TRAINERCOUNTER, FS_OVERLAY_ID(poketch_trainer_counter) },
    { POKETCH_APPID_POKEMONHISTORY, FS_OVERLAY_ID(poketch_pokemon_history) }
};

PoketchSystem *PoketchSystem_GetFromFieldSystem(void)
{
    return FieldSystem_GetPoketchSystem();
}

void PoketchSystem_Create(FieldSystem *fieldSystem, PoketchSystem **poketchSys, SaveData *saveData, BgConfig *bgl, NNSG2dOamManagerInstance *oamManager)
{
    Heap_Create(HEAP_ID_APPLICATION, HEAP_ID_POKETCH_MAIN, HEAP_SIZE_POKETCH_MAIN);
    Heap_Create(HEAP_ID_APPLICATION, HEAP_ID_POKETCH_APP, HEAP_SIZE_POKETCH_APP);

    PoketchSystem *new_system = Heap_Alloc(HEAP_ID_POKETCH_MAIN, sizeof(PoketchSystem));

    if (new_system != NULL) {
        *poketchSys = new_system;

        new_system->fieldSystem = fieldSystem;
        new_system->saveData = saveData;
        new_system->poketch = SaveData_GetPoketch(saveData);
        new_system->bgl = bgl;
        new_system->oamManager = oamManager;

        if (PoketchSystem_InitInternal(new_system)) {
            EnableTouchPad();
            InitializeTouchPad(4);

            new_system->poketchSysPtr = poketchSys;
            new_system->postRenderTask = SysTask_Start(PoketchSystem_PostRender, new_system, 4);

            SysTask_Start(PoketchSystem_MainTask, new_system, 0);
        }
    }
}

void PoketchSystem_StartShutdown(PoketchSystem *poketchSys)
{
    if (poketchSys->systemState != POKETCH_SYSTEM_SHUTDOWN && poketchSys->systemState != POKETCH_SYSTEM_UNLOAD) {
        PoketchSystem_SetState(poketchSys, POKETCH_SYSTEM_SHUTDOWN);
    }
}

BOOL PoketchSystem_IsSystemShutdown(PoketchSystem *poketchSys)
{
    return poketchSys == NULL;
}

void PoketchSystem_SendEvent(PoketchSystem *poketchSys, enum PoketchEventID eventID, u32)
{
    switch (eventID) {
    case POKETCH_EVENT_SLEEP:
        break;
    case POKETCH_EVENT_PLAYER_MOVED:
        poketchSys->playerMoving = TRUE;
        break;
    case POKETCH_EVENT_PEDOMETER: {
        u32 step_count = Poketch_StepCount(poketchSys->poketch);

        if (++step_count > POKETCH_PEDOMETER_MAX) {
            step_count = 0;
        }

        Poketch_SetStepCount(poketchSys->poketch, step_count);
        poketchSys->pedometerUpdated = TRUE;
    } break;
    case POKETCH_EVENT_SAVE:
        if (poketchSys->appState == POKETCH_APP_STATE_UPDATE && poketchSys->currAppSave) {
            poketchSys->currAppSave(poketchSys->appSaveData);
        }
        break;
    }
}

BOOL PoketchSystem_IsTapped(PoketchSystem *poketchSys)
{
    return poketchSys->touchingScreen;
}

enum PoketchAppID PoketchSystem_CurrentAppID(PoketchSystem *poketchSys)
{
    return poketchSys->loadedAppID;
}

BOOL PoketchSystem_InitInternal(PoketchSystem *poketchSys);

void PoketchSystem_Shutdown(PoketchSystem *poketchSys);

typedef void (*const PoketchEvent)(PoketchSystem *poketchSys);
extern PoketchEvent sPoketchEvents[4];

void PoketchSystem_MainTask(SysTask *task, void *system);

void PoketchSystem_PostRender(SysTask *, void *system);

void PoketchSystem_SetState(PoketchSystem *poketchSys, u32 state);

void PoketchEvent_InitApp(PoketchSystem *poketchSys);

void PoketchEvent_UpdateApp(PoketchSystem *poketchSys);

void PoketchEvent_OnAppChange(PoketchSystem *poketchSys);

void PoketchEvent_OnShutdown(PoketchSystem *poketchSys);

void PoketchSystem_LoadApp(PoketchSystem *poketchSys, int appID);

void PoketchSystem_UnloadApp(PoketchSystem *poketchSys);

void PoketchSystem_InitApp(PoketchSystem *poketchSys, u32);

BOOL PoketchSystem_IsAppInitialized(PoketchSystem *poketchSys);

void PoketchSystem_ShutdownApp(PoketchSystem *poketchSys);

BOOL PoketchSystem_IsAppShutdown(PoketchSystem *poketchSys);

void PoketchSystem_SetAppFunctions(PoketchAppInitFunction appInit, PoketchAppShutdownFunction appShutdown);

void PoketchSystem_NotifyAppLoaded(PoketchSystem *poketchSys);

void PoketchSystem_NotifyAppUnloaded(PoketchSystem *poketchSys);

void PoketchSystem_SetSaveFunction(PoketchAppSaveFunction saveFunction, void *saveData);

extern const TouchScreenHitTable sMainPoketchButtons[];

BOOL PoketchSystem_ButtonInit(PoketchSystem *poketchSys);

void PoketchSystem_ButtonShutdown(PoketchSystem *poketchSys);

void PoketchSystem_ButtonUpdate(PoketchSystem *poketchSys);

void PoketchSystem_OnButtonEvent(u32 buttonID, u32 buttonEvent, u32 touchEvent, void *system);

BOOL PoketchSystem_StartTaskIfNotActive(PoketchGraphics_TaskData *taskData, u32 taskId);

PoketchGraphics_TaskData *PoketchSystem_GetTaskData(void);

void PoketchSystem_PlaySoundEffect(u32 soundID);

void PoketchSystem_PlayCry(u32 species, u32 form);

static inline BOOL PoketchSystem_InsideScreenBounds(u32 x, u32 y)
{
    if ((u32)(x - POKETCH_SCREEN_MIN_X) < (u32)(POKETCH_SCREEN_MAX_X - POKETCH_SCREEN_MIN_X) & (u32)(y - POKETCH_SCREEN_MIN_Y) < (u32)(POKETCH_SCREEN_MAX_Y - POKETCH_SCREEN_MIN_Y)) {
        return TRUE;
    }

    return FALSE;
}

BOOL PoketchSystem_GetDisplayHeldCoords(u32 *x, u32 *y);

BOOL PoketchSystem_GetDisplayTappedCoords(u32 *x, u32 *y);

BOOL PoketechSystem_IsRunningTask(const PoketchSystem *poketchSys);

void PoketechSystem_UpdateButtonManager(const PoketchSystem *poketchSys, PoketchButtonManager *buttonManager);

BOOL PoketchSystem_IsPlayerMoving(const PoketchSystem *poketchSys);

BOOL PoketchSystem_PedometerUpdated(const PoketchSystem *poketchSys);

FieldSystem *PoketchSystem_GetFieldSystem(const PoketchSystem *poketchSys);

Poketch *PoketchSystem_GetPoketchData(const PoketchSystem *poketchSys);

SaveData *PoketchSystem_GetSaveData(const PoketchSystem *poketchSys);

int PoketchSystem_GetBorderColor(const PoketchSystem *poketchSys);
