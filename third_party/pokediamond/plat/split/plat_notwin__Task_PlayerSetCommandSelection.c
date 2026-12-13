/* Task_PlayerSetCommandSelection: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "../notwin/ov11_0224DF60.h"
#include "bag.h"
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
#include "global/assert.h"
#include "heap.h"
#include "message.h"
#include "nitro/pad/common/pad.h"
#include "sound_playback.h"
#include "struct_defs/battle_system.h"
#include "struct_defs/battler_data.h"
#include "struct_defs/pokemon.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "system.h"
#include "text.h"

#include "../notwin/ov11_0224DF60.h"
#include "battle/battle_controller.h"
#include "battle/battle_subscreen.h"
#include "battle/battle_system.h"
#include "battle/healthbox.h"
#include "battle/idle_bounce_anim.h"
#include "constants/battle.h"
#include "constants/sound.h"
#include "heap.h"
#include "sound_playback.h"
#include "sys_task.h"
#include "system.h"
#include "text.h"
void Task_PlayerSetCommandSelection(SysTask *task, void *data);
void BattleController_EmitSelectedCommand(BattleSystem *battleSys, int battler, int command);

void Task_PlayerSetCommandSelection(SysTask *task, void *data)
{
    CommandSetData *commandSetData = data;
    BgConfig *bgConfig = BattleSystem_GetBgConfig(commandSetData->battleSys);
    BattleSubscreen *btlSubscreen = BattleSystem_GetBattleSubscreen(commandSetData->battleSys);
    BattlerData *battlerData = BattleSystem_GetBattlerData(commandSetData->battleSys, commandSetData->battler);
    u32 battleType = BattleSystem_GetBattleType(commandSetData->battleSys);
    int partner = BattleSystem_GetPartner(commandSetData->battleSys, commandSetData->battler);
    HealthBox *healthbox;

    if (partner != commandSetData->battler) {
        healthbox = BattleSystem_GetHealthBox(commandSetData->battleSys, partner);
    } else {
        healthbox = NULL;
    }

    switch (commandSetData->state) {
    case 0:
        MoveDisplayInfo moveDisplayInfo;
        int i;

        for (i = 0; i < LEARNED_MOVES_MAX; i++) {
            moveDisplayInfo.move[i] = commandSetData->moves[i];
            moveDisplayInfo.curPP[i] = commandSetData->curPP[i];
            moveDisplayInfo.maxPP[i] = commandSetData->maxPP[i];
        }

        BattleSubscreen_UpdateMoveDisplay(BattleSystem_GetBattleSubscreen(commandSetData->battleSys), commandSetData->battlerType, &moveDisplayInfo);
        commandSetData->state++;

    case 1: {
        MessageLoader *msgLoader = BattleSystem_GetMessageLoader(commandSetData->battleSys);
        BattleMessage battleMsg;

        if (battleType & BATTLE_TYPE_CATCH_TUTORIAL) {
            switch (BattleSystem_GetCatchingTutorialLowHP(commandSetData->battleSys)) {
            case FALSE:
                battleMsg.tags = TAG_NICKNAME;
                battleMsg.params[0] = commandSetData->battler | (commandSetData->partySlot << 8);
                battleMsg.id = 0x399;
                BattleMessage_Print(commandSetData->battleSys, msgLoader, &battleMsg, 0);
                commandSetData->state = 3;
                break;
            case TRUE:
                battleMsg.tags = TAG_NONE;
                battleMsg.id = 0x4CA + BattleSystem_GetTrainerGender(commandSetData->battleSys, 0);
                commandSetData->msgIdx = BattleMessage_Print(commandSetData->battleSys, msgLoader, &battleMsg, BattleSystem_GetTextSpeed(commandSetData->battleSys));
                commandSetData->state = 2;
                break;
            }
        } else {
            if (battleType & BATTLE_TYPE_SAFARI) {
                battleMsg.tags = TAG_TRNAME;
                battleMsg.params[0] = Battler_GetTrainerID(commandSetData->battleSys, commandSetData->battler);
                battleMsg.id = 0x39A;
            } else if (battleType & BATTLE_TYPE_PAL_PARK) {
                battleMsg.tags = TAG_TRNAME;
                battleMsg.params[0] = Battler_GetTrainerID(commandSetData->battleSys, commandSetData->battler);
                battleMsg.id = 0x4C6;
            } else {
                battleMsg.tags = TAG_NICKNAME;
                battleMsg.params[0] = commandSetData->battler | (commandSetData->partySlot << 8);
                battleMsg.id = 0x399;
            }

            BattleMessage_Print(commandSetData->battleSys, msgLoader, &battleMsg, 0);
            commandSetData->state = 3;
        }
    } break;
    case 2:
        if (Text_IsPrinterActive(commandSetData->msgIdx) == FALSE) {
            commandSetData->state = 3;
        }
        break;
    case 3:
        Healthbox_Activate(commandSetData->healthbox);
        BattlerData_StartIdleBounceAnim(battlerData, commandSetData->battleSys);
        commandSetData->state = 4;
    case 4:
        if (BattleSubscreen_IsReady(btlSubscreen) == 0) {
            break;
        }

        ActionSelectData actionData;

        actionData.battler = commandSetData->battler;
        actionData.battlerType = commandSetData->battlerType;
        actionData.partySlot = commandSetData->partySlot;
        actionData.curHp = commandSetData->curHP;
        actionData.maxHp = commandSetData->maxHP;
        actionData.ballStatusBattler = commandSetData->ballStatusBattler;

        if (battlerData->commandUIReady) {
            ov16_Dummy3(btlSubscreen, 1);

            if (BattleSystem_GetBattleStatusMask(commandSetData->battleSys) & BATTLE_STATUS_FIRST_BATTLE) {
                BattleSubscreen_SetupBackground(btlSubscreen, 6, 0, &actionData);
            } else if (BattleSystem_GetBattleType(commandSetData->battleSys) & BATTLE_TYPE_PAL_PARK) {
                BattleSubscreen_SetupBackground(btlSubscreen, 10, 0, &actionData);
            } else if (BattleSystem_GetBattleType(commandSetData->battleSys) & BATTLE_TYPE_SAFARI) {
                BattleSubscreen_SetupBackground(btlSubscreen, 8, 0, &actionData);
            } else if (actionData.battlerType == 4 && (BattleSystem_GetBattleType(commandSetData->battleSys) & BATTLE_TYPE_2vs2) == FALSE) {
                BattleSubscreen_SetupBackground(btlSubscreen, 4, 0, &actionData);
            } else {
                BattleSubscreen_SetupBackground(btlSubscreen, 3, 0, &actionData);
            }

            BattleSystem_SetCommandSelectionFlags(commandSetData->battleSys, 1);
        } else {
            if (BattleSystem_GetBattleStatusMask(commandSetData->battleSys) & BATTLE_STATUS_FIRST_BATTLE) {
                BattleSubscreen_SetupBackground(btlSubscreen, 5, 0, &actionData);
            } else if (BattleSystem_GetBattleType(commandSetData->battleSys) & BATTLE_TYPE_PAL_PARK) {
                BattleSubscreen_SetupBackground(btlSubscreen, 9, 0, &actionData);
            } else if (BattleSystem_GetBattleType(commandSetData->battleSys) & BATTLE_TYPE_SAFARI) {
                BattleSubscreen_SetupBackground(btlSubscreen, 7, 0, &actionData);
            } else if (actionData.battlerType != 4) {
                BattleSubscreen_SetupBackground(btlSubscreen, 1, 0, &actionData);
            } else {
                BattleSubscreen_SetupBackground(btlSubscreen, 2, 0, &actionData);
            }

            battlerData->commandUIReady = 1;
        }

        BattleSubscreen_SetExpPercents(btlSubscreen, commandSetData->expPercents);
        BattleSubscreen_SetBallStatus(btlSubscreen, commandSetData->ballStatus[0], commandSetData->ballStatus[1]);
        BattleSubscreen_ShowBallSprites(btlSubscreen);

        if (healthbox != NULL) {
            dummy_02268468(healthbox);
        }

        commandSetData->state = 5;
        break;
    case 5:
        if (gSystem.pressedKeys & PAD_BUTTON_START) {
            BattlerData *battlerData;

            for (int i = 0; i < BattleSystem_GetMaxBattlers(commandSetData->battleSys); i++) {
                battlerData = BattleSystem_GetBattlerData(commandSetData->battleSys, i);
                Healthbox_ToggleHPDisplayMode(&battlerData->healthbox);
            }
        }

        commandSetData->input = BattleSystem_MenuInput(btlSubscreen);

        if (commandSetData->input != 0xFFFFFFFF) {
            commandSetData->unused_0B = 10;
            Sound_PlayEffect(SEQ_SE_DP_DECIDE_sseq);
            commandSetData->state = 6;
        }
        break;
    case 6:
        if (BattleSubscreen_IsReady(btlSubscreen) == 1 || commandSetData->input == 1) {
            switch (commandSetData->input) {
            case 1: // Fight
                if (BattleSystem_GetBattleType(commandSetData->battleSys) & (BATTLE_TYPE_SAFARI | BATTLE_TYPE_PAL_PARK)) {
                    commandSetData->state = 7;
                }
                break;
            case 2: // Bag
                BattleSubscreen_SetupBackground(btlSubscreen, 0, 0, NULL);
                ov16_Dummy3(btlSubscreen, 0);
                dummy_0226846C(healthbox);
                Healthbox_Deactivate(commandSetData->healthbox);
                BattlerData_StopIdleBounceAnim(battlerData);
                break;
            case 3: // Pokemon
                BattleSubscreen_SetupBackground(btlSubscreen, 0, 0, NULL);
                ov16_Dummy3(btlSubscreen, 0);
                dummy_0226846C(healthbox);
                Healthbox_Deactivate(commandSetData->healthbox);
                BattlerData_StopIdleBounceAnim(battlerData);
                break;
            case 4: // Run
                if (BattleSystem_IsSlot2WaitingForPartner(commandSetData->battleSys, commandSetData->battler) == 1) {
                    dummy_0226846C(healthbox);
                    commandSetData->input = 0xFF;
                }

                BattleSubscreen_SetupBackground(btlSubscreen, 0, 0, NULL);
                break;
            case 0:
            default:
                GF_ASSERT(FALSE);
                break;
            }

            BattleSubscreen_HideBallSprites(btlSubscreen);
            commandSetData->state = 8;
        }
        break;
    case 7:
        if (BattleSubscreen_IsReady(btlSubscreen) == 1) {
            BattleSubscreen_SetupBackground(btlSubscreen, 0, 0, NULL);
            ov16_Dummy3(btlSubscreen, 0);
            dummy_0226846C(healthbox);
            Healthbox_Deactivate(commandSetData->healthbox);
            BattlerData_StopIdleBounceAnim(battlerData);
            BattleSubscreen_HideBallSprites(btlSubscreen);

            commandSetData->state = 8;
        }
        break;
    case 8:
        if (useless_0226BCD0(btlSubscreen) == 1) {
            BattleController_EmitSelectedCommand(commandSetData->battleSys, commandSetData->battler, commandSetData->input);
            BattleController_EmitClearCommand(commandSetData->battleSys, commandSetData->battler, commandSetData->command);
            Heap_Free(data);
            SysTask_Done(task);
        }
        break;
    }
}
