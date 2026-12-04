#include "global.h"

#include "constants/heap.h"

#include "bg_window.h"
#include "field_types_def.h"
#include "pm_string.h"
#include "overlay_80_frontier_opponent.h"
#include "frontier/frontier_script_manager.h"
#include "frontier/frontier_menu_manager.h"
#include "overlay_12_field_battle_dto.h"
#include "save_frontier.h"
#include "overlay_80_battle_tower.h"

struct BattleFrontier;
struct BattleTowerSave;
struct FieldBattleDTO;
struct FrontierMenuManager;
struct FrontierScriptContext;
struct FrontierScriptManager;
struct Menu;
struct MsgData;
struct MessageFormat;
struct WifiBattleTowerRecord;
typedef struct BattleFrontier BattleFrontier;
typedef struct Menu Menu;
void *Frontier_GetData(BattleFrontier *frontier);

BOOL ov80_02235F90(FrontierScriptContext *ctx);

BOOL ov80_02235F90(FrontierScriptContext *ctx) {
    BattleTower *battleTower = Frontier_GetData(ctx->frontierSystem->frontier);

    if (battleTower->msgsReceived < 2) {
        return 0;
    }

    battleTower->msgsReceived = 0;
    return 1;
}
