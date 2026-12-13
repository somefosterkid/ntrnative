/* BattlerData_SetTaskFuncs: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "battle/battle_system.h"
#include "battle/common.h"
#include "communication_system.h"
#include "constants/battle.h"
#include "struct_defs/battle_system.h"
#include "struct_defs/battler_data.h"
#include "sys_task_manager.h"

void Task_TrainerSetCommandSelection(SysTask *task, void *data);
void Task_TrainerShowMoveSelectMenu(SysTask *task, void *data);
void Task_TrainerShowTargetSelectMenu(SysTask *task, void *data);
void Task_TrainerShowBagMenu(SysTask *task, void *data);
void Task_TrainerShowPartyMenu(SysTask *task, void *data);
void Task_TrainerShowYesNoMenu(SysTask *task, void *data);
void Task_PlayerSetCommandSelection(SysTask *task, void *data);
void ov11_0225103C(SysTask *task, void *data);
void ov11_022512B4(SysTask *task, void *data);
void Task_PlayerShowBagMenu(SysTask *task, void *data);
void Task_PlayerShowPartyMenu(SysTask *task, void *data);
void ov11_02252544(SysTask *task, void *data);
void Task_LinkSetCommandSelection(SysTask *task, void *data);
void Task_LinkShowMoveSelectMenu(SysTask *task, void *data);
void Task_LinkShowTargetSelectMenu(SysTask *task, void *data);
void Task_LinkShowBagMenu(SysTask *task, void *data);
void Task_LinkShowPartyMenu(SysTask *task, void *data);
void Task_LinkShowYesNoMenu(SysTask *task, void *data);
void Task_PalParkPokemonSetCommandSelection(SysTask *task, void *data);
void Task_SafariPokemonSetCommandSelection(SysTask *task, void *data);

void BattlerData_SetTaskFuncs(BattleSystem *battleSys, BattlerData *battlerData) {
    u32 battleType = BattleSystem_GetBattleType(battleSys);

    if (battleType & BATTLE_TYPE_AI) {
        if (battlerData->battler) {
            battlerData->taskFuncs.setCommandSelection = Task_TrainerSetCommandSelection;
            battlerData->taskFuncs.showMoveSelectMenu = Task_TrainerShowMoveSelectMenu;
            battlerData->taskFuncs.showTargetSelectMenu = Task_TrainerShowTargetSelectMenu;
            battlerData->taskFuncs.showBagMenu = Task_TrainerShowBagMenu;
            battlerData->taskFuncs.showPartyMenu = Task_TrainerShowPartyMenu;
            battlerData->taskFuncs.showYesNoMenu = Task_TrainerShowYesNoMenu;
            battlerData->bootState = 1;
        } else {
            battlerData->taskFuncs.setCommandSelection = Task_PlayerSetCommandSelection;
            battlerData->taskFuncs.showMoveSelectMenu = ov11_0225103C;
            battlerData->taskFuncs.showTargetSelectMenu = ov11_022512B4;
            battlerData->taskFuncs.showBagMenu = Task_PlayerShowBagMenu;
            battlerData->taskFuncs.showPartyMenu = Task_PlayerShowPartyMenu;
            battlerData->taskFuncs.showYesNoMenu = ov11_02252544;
            battlerData->bootState = 0;
        }
    } else if ((battleType & (BATTLE_TYPE_2vs2 | BATTLE_TYPE_FRONTIER)) == (BATTLE_TYPE_2vs2 | BATTLE_TYPE_FRONTIER)) {
        if (battlerData->battlerType & BATTLER_THEM) {
            if (BattleSystem_IsInitialized(battleSys)) {
                battlerData->taskFuncs.setCommandSelection = Task_TrainerSetCommandSelection;
                battlerData->taskFuncs.showMoveSelectMenu = Task_TrainerShowMoveSelectMenu;
                battlerData->taskFuncs.showTargetSelectMenu = Task_TrainerShowTargetSelectMenu;
                battlerData->taskFuncs.showBagMenu = Task_TrainerShowBagMenu;
                battlerData->taskFuncs.showPartyMenu = Task_TrainerShowPartyMenu;
                battlerData->taskFuncs.showYesNoMenu = Task_TrainerShowYesNoMenu;
                battlerData->bootState = 1;
            } else {
                battlerData->taskFuncs.setCommandSelection = Task_LinkSetCommandSelection;
                battlerData->taskFuncs.showMoveSelectMenu = Task_LinkShowMoveSelectMenu;
                battlerData->taskFuncs.showTargetSelectMenu = Task_LinkShowTargetSelectMenu;
                battlerData->taskFuncs.showBagMenu = Task_LinkShowBagMenu;
                battlerData->taskFuncs.showPartyMenu = Task_LinkShowPartyMenu;
                battlerData->taskFuncs.showYesNoMenu = Task_LinkShowYesNoMenu;
                battlerData->bootState = 2;
            }
        } else if (battlerData->battlerType != BattleSystem_GetBattlerType(battleSys, CommSys_CurNetId() * 2)) {
            battlerData->taskFuncs.setCommandSelection = Task_LinkSetCommandSelection;
            battlerData->taskFuncs.showMoveSelectMenu = Task_LinkShowMoveSelectMenu;
            battlerData->taskFuncs.showTargetSelectMenu = Task_LinkShowTargetSelectMenu;
            battlerData->taskFuncs.showBagMenu = Task_LinkShowBagMenu;
            battlerData->taskFuncs.showPartyMenu = Task_LinkShowPartyMenu;
            battlerData->taskFuncs.showYesNoMenu = Task_LinkShowYesNoMenu;
            battlerData->bootState = 2;
        } else {
            battlerData->taskFuncs.setCommandSelection = Task_PlayerSetCommandSelection;
            battlerData->taskFuncs.showMoveSelectMenu = ov11_0225103C;
            battlerData->taskFuncs.showTargetSelectMenu = ov11_022512B4;
            battlerData->taskFuncs.showBagMenu = Task_PlayerShowBagMenu;
            battlerData->taskFuncs.showPartyMenu = Task_PlayerShowPartyMenu;
            battlerData->taskFuncs.showYesNoMenu = ov11_02252544;
            battlerData->bootState = 0;
        }
    } else if (battleType & BATTLE_TYPE_2vs2) {
        if (battlerData->battlerType != BattleSystem_GetBattlerType(battleSys, CommSys_CurNetId())) {
            battlerData->taskFuncs.setCommandSelection = Task_LinkSetCommandSelection;
            battlerData->taskFuncs.showMoveSelectMenu = Task_LinkShowMoveSelectMenu;
            battlerData->taskFuncs.showTargetSelectMenu = Task_LinkShowTargetSelectMenu;
            battlerData->taskFuncs.showBagMenu = Task_LinkShowBagMenu;
            battlerData->taskFuncs.showPartyMenu = Task_LinkShowPartyMenu;
            battlerData->taskFuncs.showYesNoMenu = Task_LinkShowYesNoMenu;
            battlerData->bootState = 2;
        } else {
            battlerData->taskFuncs.setCommandSelection = Task_PlayerSetCommandSelection;
            battlerData->taskFuncs.showMoveSelectMenu = ov11_0225103C;
            battlerData->taskFuncs.showTargetSelectMenu = ov11_022512B4;
            battlerData->taskFuncs.showBagMenu = Task_PlayerShowBagMenu;
            battlerData->taskFuncs.showPartyMenu = Task_PlayerShowPartyMenu;
            battlerData->taskFuncs.showYesNoMenu = ov11_02252544;
            battlerData->bootState = 0;
        }
    } else if (battleType & BATTLE_TYPE_LINK) {
        if (battlerData->battlerType & BATTLER_THEM) {
            battlerData->taskFuncs.setCommandSelection = Task_LinkSetCommandSelection;
            battlerData->taskFuncs.showMoveSelectMenu = Task_LinkShowMoveSelectMenu;
            battlerData->taskFuncs.showTargetSelectMenu = Task_LinkShowTargetSelectMenu;
            battlerData->taskFuncs.showBagMenu = Task_LinkShowBagMenu;
            battlerData->taskFuncs.showPartyMenu = Task_LinkShowPartyMenu;
            battlerData->taskFuncs.showYesNoMenu = Task_LinkShowYesNoMenu;
            battlerData->bootState = 2;
        } else {
            battlerData->taskFuncs.setCommandSelection = Task_PlayerSetCommandSelection;
            battlerData->taskFuncs.showMoveSelectMenu = ov11_0225103C;
            battlerData->taskFuncs.showTargetSelectMenu = ov11_022512B4;
            battlerData->taskFuncs.showBagMenu = Task_PlayerShowBagMenu;
            battlerData->taskFuncs.showPartyMenu = Task_PlayerShowPartyMenu;
            battlerData->taskFuncs.showYesNoMenu = ov11_02252544;
            battlerData->bootState = 0;
        }
    } else if (battleType & BATTLE_TYPE_PAL_PARK) {
        if (battlerData->battlerType & BATTLER_THEM) {
            battlerData->taskFuncs.setCommandSelection = Task_PalParkPokemonSetCommandSelection;
            battlerData->taskFuncs.showMoveSelectMenu = NULL;
            battlerData->taskFuncs.showTargetSelectMenu = NULL;
            battlerData->taskFuncs.showBagMenu = NULL;
            battlerData->taskFuncs.showPartyMenu = NULL;
            battlerData->taskFuncs.showYesNoMenu = NULL;
            battlerData->bootState = 1;
        } else {
            battlerData->taskFuncs.setCommandSelection = Task_PlayerSetCommandSelection;
            battlerData->taskFuncs.showMoveSelectMenu = NULL;
            battlerData->taskFuncs.showTargetSelectMenu = NULL;
            battlerData->taskFuncs.showBagMenu = NULL;
            battlerData->taskFuncs.showPartyMenu = NULL;
            battlerData->taskFuncs.showYesNoMenu = NULL;
            battlerData->bootState = 0;
        }
    } else if (battleType & BATTLE_TYPE_SAFARI) {
        if (battlerData->battlerType & BATTLER_THEM) {
            battlerData->taskFuncs.setCommandSelection = Task_SafariPokemonSetCommandSelection;
            battlerData->taskFuncs.showMoveSelectMenu = NULL;
            battlerData->taskFuncs.showTargetSelectMenu = NULL;
            battlerData->taskFuncs.showBagMenu = NULL;
            battlerData->taskFuncs.showPartyMenu = NULL;
            battlerData->taskFuncs.showYesNoMenu = NULL;
            battlerData->bootState = 1;
        } else {
            battlerData->taskFuncs.setCommandSelection = Task_PlayerSetCommandSelection;
            battlerData->taskFuncs.showMoveSelectMenu = NULL;
            battlerData->taskFuncs.showTargetSelectMenu = NULL;
            battlerData->taskFuncs.showBagMenu = NULL;
            battlerData->taskFuncs.showPartyMenu = NULL;
            battlerData->taskFuncs.showYesNoMenu = ov11_02252544;
            battlerData->bootState = 0;
        }
    } else {
        if (battlerData->battlerType & BATTLER_THEM) {
            battlerData->taskFuncs.setCommandSelection = Task_TrainerSetCommandSelection;
            battlerData->taskFuncs.showMoveSelectMenu = Task_TrainerShowMoveSelectMenu;
            battlerData->taskFuncs.showTargetSelectMenu = Task_TrainerShowTargetSelectMenu;
            battlerData->taskFuncs.showBagMenu = Task_TrainerShowBagMenu;
            battlerData->taskFuncs.showPartyMenu = Task_TrainerShowPartyMenu;
            battlerData->taskFuncs.showYesNoMenu = Task_TrainerShowYesNoMenu;
            battlerData->bootState = 1;
        } else {
            battlerData->taskFuncs.setCommandSelection = Task_PlayerSetCommandSelection;
            battlerData->taskFuncs.showMoveSelectMenu = ov11_0225103C;
            battlerData->taskFuncs.showTargetSelectMenu = ov11_022512B4;
            battlerData->taskFuncs.showBagMenu = Task_PlayerShowBagMenu;
            battlerData->taskFuncs.showPartyMenu = Task_PlayerShowPartyMenu;
            battlerData->taskFuncs.showYesNoMenu = ov11_02252544;
            battlerData->bootState = 0;
        }
    }
}
