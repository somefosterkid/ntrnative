#include "global.h"

#include "constants/heap.h"

#include "bg_window.h"
#include "heap.h"
#include "overlay_80_02231BF8.h"
#include "pm_string.h"
#include "save.h"
#include "overlay_80_battle_castle.h"
#include "pokemon_types_def.h"
#include "overlay_12_field_battle_dto.h"
#include "battle_castle_app_args.h"
#include "battle_castle_save.h"
#include "frontier/frontier_script_manager.h"
#include "frontier/frontier_menu_manager.h"

struct BattleCastle;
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
void ov80_02232AEC(BattleCastle *battleCastle, BattleCastleAppArgs *args);
typedef struct BattleFrontier BattleFrontier;
typedef struct Menu Menu;
#if defined(SDK_PORT) || defined(NONMATCHING)
void ov80_02232F00(BattleCastle *castle);
#else
void ov80_02232F00(BattleCastle *castle);
#endif
void *Frontier_GetData(BattleFrontier *frontier);
void ov80_02232F08(BattleCastle *castle);

void ov80_02231E4C(BattleCastleAppArgs *args, BattleCastle *battleCastle);
BOOL FrtCmd_158(FrontierScriptContext *ctx);
BOOL FrtCmd_159(FrontierScriptContext *ctx);

void ov80_02231E4C(BattleCastleAppArgs *args, BattleCastle *battleCastle) {
    args->challengeType = battleCastle->challengeType;
    args->party = battleCastle->playersParty;
    args->opponentsParty = battleCastle->opponentsParty;
    args->battleCastle = battleCastle;
    args->partnersCP = battleCastle->partnersCP;

    for (int i = 0; i < 4; i++) {
        args->identityUnlocked[i] = battleCastle->appIdentityUnlocked[i];
        args->levelAdjustments[i] = battleCastle->levelAdjustments[i];
        args->statsUnlocked[i] = battleCastle->appStatsUnlocked[i];
        args->movesUnlocked[i] = battleCastle->appMovesUnlocked[i];
    }
}

void ov80_02231E94(void *data) {
    BattleCastleAppArgs *args = data;
    ov80_02232AEC(args->battleCastle, data);
    Heap_Free(data);
}

BOOL FrtCmd_158(FrontierScriptContext *ctx) {
    BattleCastle *castle = Frontier_GetData(ctx->frontierSystem->frontier);
    ov80_02232F00(castle);

    return 0;
}

BOOL FrtCmd_159(FrontierScriptContext *ctx) {
    BattleCastle *castle = Frontier_GetData(ctx->frontierSystem->frontier);
    ov80_02232F08(castle);

    return 0;
}
