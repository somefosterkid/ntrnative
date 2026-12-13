/* ov11_02252544: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "../notwin/naming_screen_dp.h"
#include "battle/battle_context.h"
#include "battle/battle_controller.h"
#include "battle/battle_subscreen.h"
#include "battle/battle_system.h"
#include "battle/healthbox.h"
#include "battle/idle_bounce_anim.h"
#include "bg_window.h"
#include "generated/battle_message_tags.h"
#include "global/assert.h"
#include "heap.h"
#include "message.h"
#include "sound_playback.h"
#include "struct_defs/battle_system.h"
#include "struct_defs/battler_data.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "text.h"

#include "../notwin/ov11_02252544.h"

void ov11_02252544(SysTask *task, void *data);
void BattleController_EmitSelectedCommand(BattleSystem *battleSys, int battler, int command);

void ov11_02252544(SysTask *task, void *data)
{
    YesNoMenuData *yesNoMenuData = data;
    BgConfig *bgConfig = BattleSystem_GetBgConfig(yesNoMenuData->battleSys);
    BattleSubscreen *btlSubscreen = BattleSystem_GetBattleSubscreen(yesNoMenuData->battleSys);
    int partner;
    HealthBox *healthbox;
    BattlerData *battlerData = BattleSystem_GetBattlerData(yesNoMenuData->battleSys, yesNoMenuData->battler);
    partner = BattleSystem_GetPartner(yesNoMenuData->battleSys, yesNoMenuData->battler);

    if (partner != yesNoMenuData->battler) {
        healthbox = BattleSystem_GetHealthBox(yesNoMenuData->battleSys, partner);
    } else {
        healthbox = NULL;
    }

    switch (yesNoMenuData->state) {
    case 0:
        if (BattleSubscreen_IsReady(btlSubscreen) == 0) {
            break;
        }

        if (yesNoMenuData->promptMsg) {
            MessageLoader *msgLoader = BattleSystem_GetMessageLoader(yesNoMenuData->battleSys);
            BattleMessage battleMsg;

            if (yesNoMenuData->yesNoType == 5) {
                battleMsg.tags = TAG_NICKNAME | 0x80;
                battleMsg.params[0] = yesNoMenuData->nickname;
            } else {
                battleMsg.tags = TAG_NONE;
            }

            battleMsg.id = yesNoMenuData->promptMsg;
            yesNoMenuData->msgIdx = BattleMessage_Print(yesNoMenuData->battleSys, msgLoader, &battleMsg, BattleSystem_GetTextSpeed(yesNoMenuData->battleSys));
        }

        yesNoMenuData->state = 1;
        break;
    case 1:
        if (Text_IsPrinterActive(yesNoMenuData->msgIdx) == FALSE || yesNoMenuData->promptMsg == NULL) {
            GiveUpMoveData giveUpMoveData;

            BattleSubscreen_HideBallSprites(btlSubscreen);

            giveUpMoveData.move = yesNoMenuData->move;

            switch (yesNoMenuData->yesNoType) {
            case 0:
            case 5:
                BattleSubscreen_SetupBackground(btlSubscreen, 13, 0, &giveUpMoveData);
                break;
            case 1:
                BattleSubscreen_SetupBackground(btlSubscreen, 14, 0, &giveUpMoveData);
                break;
            case 2:
                BattleSubscreen_SetupBackground(btlSubscreen, 15, 0, &giveUpMoveData);
                break;
            case 3:
                BattleSubscreen_SetupBackground(btlSubscreen, 16, 0, &giveUpMoveData);
                break;
            case 4:
                BattleSubscreen_SetupBackground(btlSubscreen, 17, 0, &giveUpMoveData);
                break;
            default:
                GF_ASSERT(FALSE);
                break;
            }

            yesNoMenuData->state = 2;

        }
        break;
    case 2:
        yesNoMenuData->input = BattleSystem_MenuInput(btlSubscreen);

        if (yesNoMenuData->input != 0xFFFFFFFF) {
            Sound_PlayEffect(SEQ_SE_DP_DECIDE_sseq);
            yesNoMenuData->state = 3;
        }
        break;
    case 3:
        if (BattleSubscreen_IsReady(btlSubscreen) == 1) {

            Healthbox_Deactivate(yesNoMenuData->healthbox);
            BattlerData_StopIdleBounceAnim(battlerData);
            dummy_0226846C(healthbox);
            BattleSubscreen_HideBallSprites(btlSubscreen);
            BattleSubscreen_SetupBackground(btlSubscreen, 0, 0, NULL);

            if (yesNoMenuData->input == 1) {
                ov16_Dummy3(btlSubscreen, 0);
            }

            yesNoMenuData->state = 4;

        }
        break;
    case 4:
        if (useless_0226BCD0(btlSubscreen) == 1) {
            BattleController_EmitSelectedCommand(yesNoMenuData->battleSys, yesNoMenuData->battler, yesNoMenuData->input);
            BattleController_EmitClearCommand(yesNoMenuData->battleSys, yesNoMenuData->battler, yesNoMenuData->command);
            Heap_Free(data);
            SysTask_Done(task);
        }
        break;
    }
}
