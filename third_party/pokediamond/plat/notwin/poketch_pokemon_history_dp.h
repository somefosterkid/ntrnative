#ifndef DP_NOTWIN_POKETCH_POKEMON_HISTORY_DP_H
#define DP_NOTWIN_POKETCH_POKEMON_HISTORY_DP_H

/* D/P Pokemon History Poketch app: like Platinum's pokemon_history, but the
 * history entries have no form field (Platinum's HistoryData adds one). */

#include "applications/poketch/pokemon_history/graphics.h"
#include "applications/poketch/poketch_button.h"
#include "applications/poketch/poketch_system.h"

typedef struct HistoryDataDP {
    struct {
        int species;
        int icon;
    } mons[MAX_HISTORY_SIZE];
    u32 count;
} HistoryDataDP;

typedef struct PoketchPokemonHistoryDP {
    u8 state;
    u8 subState;
    u8 shouldExit;
    HistoryDataDP history;
    PokemonHistoryGraphics *graphics;
    PoketchSystem *poketchSys;
    PoketchButtonManager *buttonManager;
    u32 buttonState;
    u32 pressedIdx;
} PoketchPokemonHistoryDP;

#endif /* DP_NOTWIN_POKETCH_POKEMON_HISTORY_DP_H */
