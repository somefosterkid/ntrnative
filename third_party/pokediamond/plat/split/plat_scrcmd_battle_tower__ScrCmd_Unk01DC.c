#include "scrcmd_battle_tower.h"

#include <nitro.h>

#include "constants/battle_tower.h"
#include "constants/battle_tower_functions.h"
#include "generated/battle_tower_modes.h"
#include "generated/game_records.h"
#include "generated/items.h"
#include "generated/object_events_gfx.h"

#include "struct_defs/battle_tower.h"
#include "struct_defs/wifi_battle_tower_data.h"

#include "field/field_system.h"
#include "overlay005/field_menu.h"

#include "battle_frontier_stats.h"
#include "battle_tower.h"
#include "battle_tower_save.h"
#include "battle_tower_trainers.h"
#include "bg_window.h"
#include "communication_system.h"
#include "field_script_context.h"
#include "field_system.h"
#include "game_records.h"
#include "inlines.h"
#include "savedata.h"
#include "script_manager.h"
#include "unk_020363E8.h"
#include "unk_0206B9D8.h"
#include "unk_0209BA80.h"

u16 BattleTower_GetPartnerParam(BattleTower *battleTower, u8 param1);
static BOOL sub_02049A20(ScriptContext *ctx);

BOOL ScrCmd_Unk01DC(ScriptContext *ctx)
{
    BattleTower_Free(ctx->fieldSystem->battleTower);
    ctx->fieldSystem->battleTower = NULL;

    return FALSE;
}
