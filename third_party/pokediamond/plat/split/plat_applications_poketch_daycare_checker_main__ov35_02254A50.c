#include <nitro.h>
/* nitro/sinit.h: the .sinit entry stays in the overlay's own sinit object */

#include "struct_defs/daycare.h"

#include "applications/poketch/daycare_checker/graphics.h"
#include "applications/poketch/poketch_system.h"
#include "overlay005/daycare.h"

#include "bg_window.h"
#include "daycare_save.h"
#include "heap.h"
#include "pokemon.h"
#include "pokemon_icon.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "touch_screen.h"

typedef struct PoketchDaycare {
    u8 state;
    u8 subState;
    u8 shouldExit;
    DaycareStatus daycareStatus;
    DaycareCheckerGraphics *graphics;
    PoketchSystem *poketchSys;
    Daycare *daycareSaveData;
} PoketchDaycareChecker;

typedef BOOL (*StateFunc)(PoketchDaycareChecker *);

enum DaycareCheckerState {
    STATE_LOAD_APP = 0,
    STATE_UPDATE_LOOP,
    STATE_SHUTDOWN,
};

static void NitroStaticInit(void);

BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);
BOOL Init(PoketchDaycareChecker *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);
void Free(PoketchDaycareChecker *appData);
void Task_Main(SysTask *task, void *appData);
void Exit(void *appData);
void ChangeState(PoketchDaycareChecker *appData, u32 newState);
BOOL State_LoadApp(PoketchDaycareChecker *appData);
BOOL State_UpdateApp(PoketchDaycareChecker *appData);
BOOL State_UnloadApp(PoketchDaycareChecker *appData);
BOOL ScreenIsPressed(PoketchDaycareChecker *appData);
void LoadDaycareSummary(DaycareStatus *daycareStatus, Daycare *daycare);

void NitroStaticInit(void);

BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);

BOOL Init(PoketchDaycareChecker *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);

void Free(PoketchDaycareChecker *appData);

void Task_Main(SysTask *task, void *appData);

void Exit(void *appData);

void ChangeState(PoketchDaycareChecker *appData, u32 newState);

BOOL State_LoadApp(PoketchDaycareChecker *appData);

BOOL State_UpdateApp(PoketchDaycareChecker *appData);

BOOL State_UnloadApp(PoketchDaycareChecker *appData);

BOOL ScreenIsPressed(PoketchDaycareChecker *apData);

void LoadDaycareSummary(DaycareStatus *daycareStatus, Daycare *daycare)
{
    DaycareMon *daycareMon;
    BoxPokemon *boxMon;
    BOOL reencrypt;

    daycareStatus->numMons = Daycare_CountMons(daycare);
    daycareStatus->hasEgg = Daycare_HasEgg(daycare);

    for (int slot = 0; slot < daycareStatus->numMons; slot++) {
        daycareMon = Daycare_GetDaycareMon(daycare, slot);
        boxMon = DaycareMon_GetBoxMon(daycareMon);
        reencrypt = BoxPokemon_EnterDecryptionContext(boxMon);

        daycareStatus->iconSpriteIndices[slot] = BoxPokemon_IconSpriteIndex(boxMon);
        daycareStatus->species[slot] = BoxPokemon_GetValue(boxMon, MON_DATA_SPECIES, NULL);
        daycareStatus->forms[slot] = BoxPokemon_GetValue(boxMon, MON_DATA_FORM, NULL);
        daycareStatus->levels[slot] = DaycareMon_GiveExperience(daycareMon);
        daycareStatus->genders[slot] = BoxPokemon_GetGender(boxMon);

        BoxPokemon_ExitDecryptionContext(boxMon, reencrypt);
    }
}
