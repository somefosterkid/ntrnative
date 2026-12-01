#include "global.h"

#include "constants/heap.h"

#include "bg_window.h"
#include "pm_string.h"
#include "save.h"
#include "overlay_80_battle_castle.h"
#include "pokemon_types_def.h"
#include "overlay_12_field_battle_dto.h"
#include "battle_castle_save.h"
#include "frontier/frontier_script_manager.h"
#include "frontier/frontier_menu_manager.h"

struct BattleCastle;
struct BattleCastleSave;
struct BattleFrontier;
struct FieldBattleDTO;
struct FrontierMenuManager;
struct FrontierScriptContext;
struct FrontierScriptManager;
struct Menu;
struct MsgData;
struct Party;
struct MessageFormat;
typedef struct BattleFrontier BattleFrontier;
typedef struct Menu Menu;
u16 *FrontierScript_ReadVarPtr(FrontierScriptContext *ctx);
void *Frontier_GetData(BattleFrontier *frontier);
BOOL ov80_02233280(BattleCastle *castle, u16 command, u16 arg);
u16 FrontierScript_ReadVar(FrontierScriptContext *ctx);
void FrontierScriptContext_Pause(FrontierScriptContext *ctx, FrontierShouldResumeScriptFunc shouldResume);
u16 FrontierScriptContext_ReadHalfWord(FrontierScriptContext *ctx);
BOOL ov80_02232318(FrontierScriptContext *ctx);

BOOL FrtCmd_161(FrontierScriptContext *ctx);
BOOL FrtCmd_162(FrontierScriptContext *ctx);
BOOL FrtCmd_163(FrontierScriptContext *ctx);

BOOL FrtCmd_161(FrontierScriptContext *ctx) {
    u16 *destVar = FrontierScript_ReadVarPtr(ctx);

    BattleCastle *battleCastle = Frontier_GetData(ctx->frontierSystem->frontier);
    *destVar = battleCastle->wonBattle;

    return 0;
}

BOOL FrtCmd_162(FrontierScriptContext *ctx) {
    u16 command = FrontierScript_ReadVar(ctx);
    u16 arg = FrontierScript_ReadVar(ctx);
    u16 *success = FrontierScript_ReadVarPtr(ctx);

    BattleCastle *castle = Frontier_GetData(ctx->frontierSystem->frontier);
    *success = ov80_02233280(castle, command, arg);

    return 1;
}

BOOL FrtCmd_163(FrontierScriptContext *ctx) {
    ctx->data[0] = FrontierScriptContext_ReadHalfWord(ctx);
    FrontierScriptContext_Pause(ctx, ov80_02232318);

    return 1;
}
