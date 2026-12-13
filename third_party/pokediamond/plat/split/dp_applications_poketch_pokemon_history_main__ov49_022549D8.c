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
BOOL ov49_0225489C(PoketchPokemonHistoryDP *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);

/* Platinum: Task_Main */
void ov49_02254938(SysTask *task, void *appData);

/* Platinum: TouchCallback */
void ov49_0225497C(u32 buttonID, u32 buttonState, u32 touchState, void *appData);

/* Platinum: State_UpdateApp */
BOOL ov49_022549D8(PoketchPokemonHistoryDP *appData)
{
    if (appData->shouldExit) {
        ov49_02254984(appData, 2);
        return FALSE;
    }

    if (appData->buttonState == BUTTON_MANAGER_STATE_TOUCH) {
        int monIdx = MAX_HISTORY_SIZE - 1 - appData->pressedIdx;

        if (monIdx < appData->history.count) {
            ov20_02252B48(appData->history.mons[monIdx].species);
        }

        appData->buttonState = BUTTON_MANAGER_STATE_NULL;
    }

    return FALSE;
}

/* Platinum: State_UnloadApp */
BOOL ov49_02254A10(PoketchPokemonHistoryDP *appData)
{
    switch (appData->subState) {
    case 0:
        PoketchPokemonHistoryGraphics_StartTask(appData->graphics, POKEMON_HISTORY_GRAPHICS_FREE);
        appData->subState++;
        break;
    case 1:
        if (PoketchPokemonHistoryGraphics_NoActiveTasks(appData->graphics)) {
            return TRUE;
        }
        break;
    }

    return FALSE;
}
