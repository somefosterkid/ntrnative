#ifndef DP_NOTWIN_BATTLE_LIB_DP_H
#define DP_NOTWIN_BATTLE_LIB_DP_H

/* h1k: Diamond/Pearl signatures of battle_lib functions that Platinum (battle/battle_lib.h) changed.
 * The D/P link names carry a _DP suffix so they never collide with Platinum's declarations in the same TU. */
#include "struct_decls/battle_system.h"

/* D/P: the move-only check (Platinum: Move_CanBeMetronomed(battleSys, battleCtx, battler, move) also checks the battler) */
BOOL Move_CanBeMetronomed_DP(u16 move);

/* D/P: LCRandom-based, no BattleSystem (Platinum: BattleSystem_CalcDamageVariance(battleSys, battleCtx, damage)) */
int BattleSystem_CalcDamageVariance_DP(BattleContext *battleCtx, int damage);

/* D/P: LCRandom-based, no BattleSystem (Platinum: BattleSystem_CanWhirlwind(battleSys, battleCtx)) */
BOOL BattleSystem_CanWhirlwind_DP(BattleContext *battleCtx);

/* D/P: LCRandom-based, no BattleSystem (Platinum: BattleSystem_TriggerTurnEndAbility(battleSys, battleCtx, battler)) */
BOOL BattleSystem_TriggerTurnEndAbility_DP(BattleContext *battleCtx, int battler);

#endif // DP_NOTWIN_BATTLE_LIB_DP_H
