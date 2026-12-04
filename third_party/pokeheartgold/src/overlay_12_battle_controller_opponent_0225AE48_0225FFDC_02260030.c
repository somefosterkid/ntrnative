#include "global.h"

#include "battle/battle.h"
#include "battle/battle_controller.h"

#include "bg_window.h"
#include "overlay_12_battle_controller_opponent.h"
#include "sprite.h"
#include "sys_task.h"
#include "sys_task_api.h"
#include "unk_02005D10.h"


#include "battle/battle_hp_bar.h"

void ov12_02260030(SysTask *task, void *data) {
    BattleHpBar *healthbox = data;
    int result;

    switch (healthbox->script) {
    case 0:
        healthbox->expSoundTimer = 0;
        PlaySE(1803);
        ov12_02264E34(healthbox, healthbox->gainedExp);
        healthbox->script++;
    case 1:
        if (healthbox->expSoundTimer < 8) {
            healthbox->expSoundTimer++;
        }

        result = ov12_02264E68(healthbox);

        if (result == -1) {
            if (healthbox->expSoundTimer >= 8) {
                StopSE(1803, 0);
                healthbox->script = 100;
            } else {
                healthbox->script++;
            }
        }
        break;
    case 2:
        healthbox->expSoundTimer++;

        if (healthbox->expSoundTimer >= 8) {
            StopSE(1803, 0);
            healthbox->script = 100;
        }
        break;
    default:
        BattleController_EmitClearCommand(healthbox->battleSystem, healthbox->battlerId, healthbox->unk4C);
        healthbox->unk10 = 0L;
        SysTask_Destroy(task);
        break;
    }
}
