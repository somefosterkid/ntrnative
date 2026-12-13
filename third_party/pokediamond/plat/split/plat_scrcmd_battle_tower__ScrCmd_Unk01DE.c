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

BOOL ScrCmd_InitBattleTower(ScriptContext *ctx);

BOOL ScrCmd_SetBattleTowerNull(ScriptContext *ctx);

BOOL ScrCmd_FreeBattleTower(ScriptContext *ctx);

BOOL ScrCmd_CallBattleTowerFunction(ScriptContext *ctx);

BOOL ScrCmd_GetBattleTowerPartnerSpeciesAndMove(ScriptContext *ctx)
{
    u16 partnerID, monID;
    u16 *destVar1, *destVar2;
    BattleTower *battleTower = ctx->fieldSystem->battleTower;

    partnerID = ScriptContext_GetVar(ctx);
    monID = ScriptContext_GetVar(ctx);
    destVar1 = FieldSystem_GetVarPointer(ctx->fieldSystem, ScriptContext_ReadHalfWord(ctx));
    destVar2 = FieldSystem_GetVarPointer(ctx->fieldSystem, ScriptContext_ReadHalfWord(ctx));

    *destVar1 = battleTower->partners[partnerID].pokemon[monID].species;
    *destVar2 = battleTower->partners[partnerID].pokemon[monID].moves[0];

    return FALSE;
}

BOOL ScrCmd_1DF(ScriptContext *ctx)
{
    u16 v0 = ScriptContext_ReadHalfWord(ctx);
    u16 *v3 = FieldSystem_GetVarPointer(ctx->fieldSystem, v0);
    *v3 = sub_0206BDBC(ctx->fieldSystem->saveData);

    return FALSE;
}

BOOL ScrCmd_1E0(ScriptContext *ctx)
{
    u16 v0 = ScriptContext_ReadHalfWord(ctx);
    u16 *v3 = FieldSystem_GetVarPointer(ctx->fieldSystem, v0);
    *v3 = sub_0206BF04(ctx->fieldSystem->saveData);

    return FALSE;
}

BOOL ScrCmd_BattleTower_SendCommMessage(ScriptContext *ctx);

BOOL ScrCmd_1E2(ScriptContext *ctx);

BOOL sub_02049A20(ScriptContext *ctx);

BOOL ScrCmd_GetBattleTowerMatchIndices(ScriptContext *ctx);

BOOL ScrCmd_BattleTower_CheckHasMatchListData(ScriptContext *ctx);

u16 BattleTower_GetPartnerParam(BattleTower *battleTower, u8 param);

BOOL ScrCmd_ShowBattlePoints(ScriptContext *ctx);

BOOL ScrCmd_HideBattlePoints(ScriptContext *ctx);

BOOL ScrCmd_UpdateBPDisplay(ScriptContext *ctx);

BOOL ScrCmd_GetBattlePoints(ScriptContext *ctx);

BOOL ScrCmd_GiveBattlePoints(ScriptContext *ctx);

BOOL ScrCmd_RemoveBattlePoints(ScriptContext *ctx);

BOOL ScrCmd_CheckBattlePoints(ScriptContext *ctx);

#define FRONTIER_MART_ITEMS_START_ID 0
#define FRONTIER_MART_TMS_START_ID   26

BOOL ScrCmd_GetExchangeServiceCornerItemAndCost(ScriptContext *ctx);
