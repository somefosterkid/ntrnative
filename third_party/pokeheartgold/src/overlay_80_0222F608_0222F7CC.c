#include "global.h"

#include "constants/heap.h"

#include "frontier/frontier.h"

#include "bg_window.h"
#include "heap.h"
#include "overlay_80_0222F608.h"
#include "pm_string.h"
#include "pokemon_types_def.h"
#include "save.h"
#include "overlay_81_battle_factory_app_args.h"
#include "overlay_80_battle_factory.h"
#include "frontier/frontier_script_manager.h"
#include "frontier/frontier_menu_manager.h"

struct BattleFactory;
struct BattleFrontier;
struct FrontierMenuManager;
struct FrontierScriptContext;
struct FrontierScriptManager;
struct Menu;
struct MsgData;
struct MessageFormat;
void ov80_02230460(BattleFactory *battleFactory, BattleFactoryAppArgs *args);
typedef struct BattleFrontier BattleFrontier;
typedef struct Menu Menu;
void ov80_022307F0(BattleFactory *factory);
void ov80_022308C4(BattleFactory *factory);
void ov80_022309F8(BattleFactory *factory);
void ov80_02230A60(BattleFactory *factory);

BOOL FrtCmd_099(FrontierScriptContext *ctx);
BOOL FrtCmd_100(FrontierScriptContext *ctx);
BOOL FrtCmd_101(FrontierScriptContext *ctx);
BOOL FrtCmd_102(FrontierScriptContext *ctx);

void ov80_0222F7CC(void *data) {
    BattleFactoryAppArgs *args = data;
    ov80_02230460(args->battleFactory, data);
    Heap_Free(data);
}

BOOL FrtCmd_099(FrontierScriptContext *ctx) {
    BattleFactory *factory = Frontier_GetData(ctx->frontierSystem->frontier);
    ov80_022307F0(factory);

    return 0;
}

BOOL FrtCmd_100(FrontierScriptContext *ctx) {
    BattleFactory *factory = Frontier_GetData(ctx->frontierSystem->frontier);
    ov80_022308C4(factory);

    return 0;
}

BOOL FrtCmd_101(FrontierScriptContext *ctx) {
    BattleFactory *factory = Frontier_GetData(ctx->frontierSystem->frontier);
    ov80_022309F8(factory);

    return 0;
}

BOOL FrtCmd_102(FrontierScriptContext *ctx) {
    BattleFactory *factory = Frontier_GetData(ctx->frontierSystem->frontier);
    ov80_02230A60(factory);

    return 0;
}
