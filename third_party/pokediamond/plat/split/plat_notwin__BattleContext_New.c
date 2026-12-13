/* BattleContext_New: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "battle/battle_context.h"
#include "battle/battle_lib.h"
#include "comm_manager.h"
#include "constants/heap.h"
#include "heap.h"
#include "item.h"
#include "move_table.h"
#include "nitro/mi/memory.h"
#include "struct_defs/battle_system.h"

void BattleControllerPlayer_InitAI(BattleSystem *battleSys, BattleContext *battleCtx, int unused0, int unused1);

BattleContext *BattleContext_New(BattleSystem *battleSys)
{
    BattleContext *battleCtx = Heap_Alloc(HEAP_ID_BATTLE, sizeof(BattleContext));

    MI_CpuClearFast(battleCtx, sizeof(BattleContext));
    BattleContext_Init(battleCtx);
    BattleContext_InitCounters(battleSys, battleCtx);

    if (CommManager_IsConnectedToWifi() == FALSE) {
        BattleControllerPlayer_InitAI(battleSys, battleCtx, 0, 0);
    }

    MoveTable_Load(battleCtx->aiContext.moveTable);
    battleCtx->aiContext.itemTable = ItemTable_Load(HEAP_ID_BATTLE);

    return battleCtx;
}
