#include "pch/global_pch.h"
#define LCRNG_Next LCRandom
#include "battle/battle_lib.h"
#include <nitro.h>
#include <string.h>
#include "constants/battle.h"
#include "constants/battle/battle_script.h"
#include "constants/communication/comm_error.h"
#include "constants/flavor.h"
#include "constants/heap.h"
#include "constants/items.h"
#include "constants/sound.h"
#include "constants/species.h"
#include "constants/string.h"
#include "generated/abilities.h"
#include "generated/game_records.h"
#include "generated/genders.h"
#include "struct_decls/battle_system.h"
#include "struct_defs/battler_data.h"
#include "struct_defs/fraction.h"
#include "battle/battle_context.h"
#include "battle/battle_controller.h"
#include "battle/battle_controller_player.h"
#include "battle/battle_display.h"
#include "battle/battle_mon.h"
#include "battle/battle_system.h"
#include "battle/common.h"
#include "charcode_util.h"
#include "comm_manager.h"
#include "flags.h"
#include "heap.h"
#include "item.h"
#include "move_table.h"
#include "narc.h"
#include "party.h"
#include "pokedex_data_index.h"
#include "pokedex_heightweight.h"
#include "pokemon.h"
#include "string_gf.h"
#include "trainer_data.h"
#include "trainer_info.h"
#include "unk_0208C098.h"
#include "res/battle/scripts/sub_seq.naix"
#include "res/text/bank/battle_strings.h"
#include "constants/battle.h"
#include "res/battle/scripts/sub_seq.naix"
u16 LCRandom(void);
int ChooseTraceTarget(BattleContext *battleCtx, int defender1, int defender2)
{
    int trace = BATTLER_NONE;

    if (battleCtx->battleMons[defender1].ability != ABILITY_FORECAST
        && battleCtx->battleMons[defender1].ability != ABILITY_TRACE
        && battleCtx->battleMons[defender1].ability != ABILITY_MULTITYPE
        && battleCtx->battleMons[defender2].ability != ABILITY_FORECAST
        && battleCtx->battleMons[defender2].ability != ABILITY_TRACE
        && battleCtx->battleMons[defender2].ability != ABILITY_MULTITYPE) {
        // Both targets are eligible; choose randomly
        if (LCRNG_Next() & 1) {
            trace = defender2;
        } else {
            trace = defender1;
        }
    } else if (battleCtx->battleMons[defender1].ability != ABILITY_FORECAST
        && battleCtx->battleMons[defender1].ability != ABILITY_TRACE
        && battleCtx->battleMons[defender1].ability != ABILITY_MULTITYPE) {
        trace = defender1;
    } else if (battleCtx->battleMons[defender2].ability != ABILITY_FORECAST
        && battleCtx->battleMons[defender2].ability != ABILITY_TRACE
        && battleCtx->battleMons[defender2].ability != ABILITY_MULTITYPE) {
        trace = defender2;
    }

    return trace;
}
