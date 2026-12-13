/* ov11_0225103C: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "../notwin/naming_screen_dp.h"
#include "battle/battle_context.h"
#include "battle/battle_controller.h"
#include "battle/battle_subscreen.h"
#include "battle/battle_system.h"
#include "battle/healthbox.h"
#include "battle/idle_bounce_anim.h"
#include "bg_window.h"
#include "constants/battle.h"
#include "constants/moves.h"
#include "generated/battle_message_tags.h"
#include "heap.h"
#include "message.h"
#include "sound_playback.h"
#include "struct_defs/battle_system.h"
#include "struct_defs/battler_data.h"
#include "sys_task.h"
#include "sys_task_manager.h"

#include "../notwin/ov11_0225103C.h"

void ov11_0225103C(SysTask *task, void *data);
void BattleController_EmitSelectedMove(BattleSystem *battleSys, int battler, int command);

void ov11_0225103C(SysTask *task, void *data)
{
    MoveSelectMenuData *moveSelectMenuData = data;
    BgConfig *bgConfig = BattleSystem_GetBgConfig(moveSelectMenuData->battleSys);
    HealthBox *healthbox;

    BattleSubscreen *btlSubscreen = BattleSystem_GetBattleSubscreen(moveSelectMenuData->battleSys);
    BattlerData *battlerData = BattleSystem_GetBattlerData(moveSelectMenuData->battleSys, moveSelectMenuData->battler);
    int partner = BattleSystem_GetPartner(moveSelectMenuData->battleSys, moveSelectMenuData->battler);

    if (partner != moveSelectMenuData->battler) {
        healthbox = BattleSystem_GetHealthBox(moveSelectMenuData->battleSys, partner);
    } else {
        healthbox = NULL;
    }

    switch (moveSelectMenuData->state) {
    case 0:
        if (BattleSubscreen_IsReady(btlSubscreen) == 0) {
            break;
        }

        MessageLoader *msgLoader = BattleSystem_GetMessageLoader(moveSelectMenuData->battleSys);
        BattleMessage battleMsg;

        battleMsg.tags = TAG_NICKNAME;
        battleMsg.params[0] = moveSelectMenuData->battler | (moveSelectMenuData->partySlot << 8);
        battleMsg.id = 0x399;

        BattleMessage_Print(moveSelectMenuData->battleSys, msgLoader, &battleMsg, 0);

        BattleSubscreen_HideBallSprites(btlSubscreen);

        MoveSelectData moveSelectData;

        for (int i = 0; i < LEARNED_MOVES_MAX; i++) {
            moveSelectData.moveIDs[i] = moveSelectMenuData->moves[i];
            moveSelectData.currPP[i] = moveSelectMenuData->ppCur[i];
            moveSelectData.maxPP[i] = moveSelectMenuData->ppMax[i];
        }

        moveSelectData.battlerType = moveSelectMenuData->battlerType;

        BattleSubscreen_SetupBackground(btlSubscreen, 11, 0, &moveSelectData);
        moveSelectMenuData->state++;
        break;
    case 1:
        moveSelectMenuData->input = BattleSystem_MenuInput(btlSubscreen);

        if (moveSelectMenuData->input != 0xFFFFFFFF) {
            Sound_PlayEffect(SEQ_SE_DP_DECIDE_sseq);
            moveSelectMenuData->state++;
        }
        break;
    case 2:
        if (moveSelectMenuData->input != 0xFF) {
            if ((BattleSystem_GetBattleType(moveSelectMenuData->battleSys) & BATTLE_TYPE_DOUBLES) == FALSE) {
                ov16_Dummy3(btlSubscreen, 0);
                dummy_0226846C(healthbox);
                Healthbox_Deactivate(moveSelectMenuData->healthbox);
                BattlerData_StopIdleBounceAnim(battlerData);
            }
        }

        BattleController_EmitSelectedMove(moveSelectMenuData->battleSys, moveSelectMenuData->battler, moveSelectMenuData->input);
        moveSelectMenuData->state++;
        break;
    case 3:
        moveSelectMenuData->state++;
    default:
        if (useless_0226BCD0(btlSubscreen) == 1) {
            BattleSystem_SetCatchingTutorialLowHP(moveSelectMenuData->battleSys, TRUE);
            BattleController_EmitClearCommand(moveSelectMenuData->battleSys, moveSelectMenuData->battler, moveSelectMenuData->command);
            Heap_Free(data);
            SysTask_Done(task);
        }
        break;
    }
}
