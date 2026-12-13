/* ov11_022512B4: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "../notwin/naming_screen_dp.h"
#include "battle/battle_controller.h"
#include "battle/battle_subscreen.h"
#include "battle/battle_system.h"
#include "battle/healthbox.h"
#include "battle/idle_bounce_anim.h"
#include "bg_window.h"
#include "constants/battle.h"
#include "heap.h"
#include "sound_playback.h"
#include "struct_defs/battle_system.h"
#include "struct_defs/battler_data.h"
#include "struct_defs/species.h"
#include "sys_task.h"
#include "sys_task_manager.h"

#include "../notwin/ov11_022512B4.h"

void ov11_022512B4(SysTask *task, void *data);
void BattleController_EmitSelectedTarget(BattleSystem *battleSys, int battler, int command);

void ov11_022512B4(SysTask *task, void *data)
{
    TargetSelectMenuData *targetSelectMenuData = data;
    BgConfig *bgConfig = BattleSystem_GetBgConfig(targetSelectMenuData->battleSys);
    HealthBox *healthbox;
    BattlerData *battlerData = BattleSystem_GetBattlerData(targetSelectMenuData->battleSys, targetSelectMenuData->battler);
    BattleSubscreen *btlSubscreen = BattleSystem_GetBattleSubscreen(targetSelectMenuData->battleSys);
    int partner = BattleSystem_GetPartner(targetSelectMenuData->battleSys, targetSelectMenuData->battler);

    if (partner != targetSelectMenuData->battler) {
        healthbox = BattleSystem_GetHealthBox(targetSelectMenuData->battleSys, partner);
    } else {
        healthbox = NULL;
    }

    switch (targetSelectMenuData->state) {
    case 0:
        if (BattleSubscreen_IsReady(btlSubscreen) == 0) {
            break;
        }

        TargetSelectData targetSelectData;

        for (int i = 0; i < 4; i++) {
            targetSelectData.targetMonData[i] = targetSelectMenuData->targetMon[i];
        }

        targetSelectData.battlerType = targetSelectMenuData->battlerType;
        targetSelectData.targetingLayout = GetTargetSelectLayout(targetSelectMenuData->range, targetSelectMenuData->battlerType);

        BattleSubscreen_SetupBackground(btlSubscreen, 12, 0, &targetSelectData);

        targetSelectMenuData->state++;
        break;
    case 1:
        targetSelectMenuData->input = BattleSystem_MenuInput(btlSubscreen);

        if (targetSelectMenuData->input != 0xFFFFFFFF) {
            Sound_PlayEffect(SEQ_SE_DP_DECIDE_sseq);
            targetSelectMenuData->state++;
        }
        break;
    case 2:
        if (targetSelectMenuData->input != 0xFF) {
            Healthbox_Deactivate(targetSelectMenuData->healthbox);
            BattlerData_StopIdleBounceAnim(battlerData);
            dummy_0226846C(healthbox);

            if (targetSelectMenuData->shouldHidePanel == 1) {
                ov16_Dummy3(btlSubscreen, 0);
            }
        }

        targetSelectMenuData->state++;
        break;
    case 3:
        targetSelectMenuData->state++;
    default:
        if (useless_0226BCD0(btlSubscreen) == 1) {
            u8 v10[6];
            int input = targetSelectMenuData->input;
            u32 battleType = BattleSystem_GetBattleType(targetSelectMenuData->battleSys);

            if (input != 0xFF) {
                BattleSystem_SetBattlersByType(targetSelectMenuData->battleSys, &v10[0]);

                if (battleType & BATTLE_TYPE_DOUBLES) {
                    input = v10[2 + (targetSelectMenuData->input - 1)] + 1;
                } else {
                    input = v10[0 + (targetSelectMenuData->input - 1)] + 1;
                }
            }

            BattleController_EmitSelectedTarget(targetSelectMenuData->battleSys, targetSelectMenuData->battler, input);
            BattleController_EmitClearCommand(targetSelectMenuData->battleSys, targetSelectMenuData->battler, targetSelectMenuData->command);
            Heap_Free(data);
            SysTask_Done(task);
        }
        break;
    }
}
