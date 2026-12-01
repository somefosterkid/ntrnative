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
typedef struct BattleTower {
    int sentinel;
    enum HeapID heapID;
    u32 rng;
    u8 nextOpponentNum;
    u8 currentBattle;
    u8 partySize;
    u8 challengeMode;
    u8 defeatedSevenTrainers : 1;
    u8 beatPalmer : 2;
    u8 isRetiring : 1;
    u8 ribbonsEarned : 1;
    u8 partnerID : 3;
    u8 playerGender;
    u8 partnerGender;
    u16 unk_14;
    u16 unk_16[2];
    u16 startingStreak;
    u16 roomNum;
    u32 victoryRecord;
    u16 unk_24;
    u16 unk_26;
    u16 unk_28;
    u8 partySlots[4];
    u16 selectedSpecies[4];
    u16 selectedItems[4];
    u16 trainerIDs[7 * 2];
    Location unused;
    BattleTowerSave *towerSave;
    WifiBattleTowerRecord *wifiRecord;
    FrontierOpponent opponents[2];
    FrontierOpponent partners[5];
    BattleTowerPartnerData unk_7E8[5];
    u8 partnerConflicts[5];
    u16 commPayload[35];
    u16 commBuffer[35];
    int wonBattle;
    FieldBattleDTO *dto;
    u8 msgsReceived;
    u8 unk_8D5;
    u8 unk_8D6;
    u8 unused2;
    u16 unk_8D8;
    u16 unk_8DA;
} BattleTower;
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
