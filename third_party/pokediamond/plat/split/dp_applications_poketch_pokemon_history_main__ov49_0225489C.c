#include <nitro.h>

#include "applications/poketch/pokemon_history/graphics.h"
#include "applications/poketch/poketch_button.h"
#include "applications/poketch/poketch_system.h"

#include "bg_window.h"
#include "heap.h"
#include "poketch.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "touch_screen.h"

#include "notwin/poketch_pokemon_history_dp.h"


typedef BOOL (*StateFunc)(PoketchPokemonHistoryDP *);

/* rodata stays in the overlay's asm */
extern const StateFunc ov49_02254CE4[3];
extern const TouchScreenRect ov49_02254CF0[MAX_HISTORY_SIZE];

/* D/P PoketchSystem_PlayCry takes no form */
void ov20_02252B48(u32 species);

void ov49_02254920(PoketchPokemonHistoryDP *appData);
void ov49_02254984(PoketchPokemonHistoryDP *appData, int newState);
void ov49_0225497C(u32 buttonID, u32 buttonState, u32 touchState, void *appData);

/* Platinum: Init */
BOOL ov49_0225489C(PoketchPokemonHistoryDP *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID)
{
    Poketch *poketch = PoketchSystem_GetPoketchData(poketchSys);
    appData->history.count = Poketch_PokemonHistorySize(poketch);

    for (int i = 0; i < appData->history.count; i++) {
        Poketch_PokemonHistorySpeciesAndIcon(poketch, i, &appData->history.mons[i].species, &appData->history.mons[i].icon);
    }

    if (PoketchPokemonHistoryGraphics_New(&appData->graphics, (const HistoryData *)&appData->history, bgConfig)) {
        appData->state = 0;
        appData->subState = 0;
        appData->shouldExit = FALSE;
        appData->buttonManager = PoketchButtonManager_New(ov49_02254CF0, MAX_HISTORY_SIZE, ov49_0225497C, appData, HEAP_ID_POKETCH_APP);
        appData->buttonState = BUTTON_MANAGER_STATE_NULL;
        appData->pressedIdx = 0;
        appData->poketchSys = poketchSys;

        return TRUE;
    }

    return FALSE;
}

/* Platinum: Task_Main */
void ov49_02254938(SysTask *task, void *appData);

/* Platinum: TouchCallback */
void ov49_0225497C(u32 buttonID, u32 buttonState, u32 touchState, void *appData);

/* Platinum: State_UpdateApp */
BOOL ov49_022549D8(PoketchPokemonHistoryDP *appData);

/* Platinum: State_UnloadApp */
BOOL ov49_02254A10(PoketchPokemonHistoryDP *appData);
