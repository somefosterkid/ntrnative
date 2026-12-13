/* SysTask_UpdateRedHPSound: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "battle/battle_display.h"
#include "battle/battle_system.h"
#include "battle/healthbox.h"
#include "constants/battle.h"
#include "flags.h"
#include "generated/battle_boot_states.h"
#include "sound_playback.h"
#include "spl_resource.h"
#include "struct_defs/battle_system.h"
#include "struct_defs/battler_data.h"
#include "sys_task_manager.h"
#include "unk_0208C098.h"

void SysTask_UpdateRedHPSound(SysTask *task, void *inBattleSys)
{
    BattleSystem *battleSys = inBattleSys;
    BattlerData *battlerData;
    HealthBox *healthbox;
    int i;
    int maxBattlers = BattleSystem_GetMaxBattlers(battleSys);
    int flags = 0;
    int redHPSoundFlag = BattleSystem_GetRedHPSoundFlag(battleSys);

    if (BattleSystem_GetBattleType(battleSys) & (BATTLE_TYPE_SAFARI | BATTLE_TYPE_PAL_PARK)) {
        return;
    }

    if (redHPSoundFlag & 2) {
        if (redHPSoundFlag & 1) {
            Sound_StopEffect(SEQ_SE_DP_HINSI_sseq, 0);
            BattleSystem_SetRedHPSoundFlag(battleSys, 2);
        }

        return;
    }

    for (i = 0; i < maxBattlers; i++) {
        battlerData = BattleSystem_GetBattlerData(battleSys, i);

        if (BattlerData_GetBootState(battlerData) == BATTLER_BOOT_STATE_NORMAL) {
            healthbox = BattlerData_GetHealthBox(battlerData);

            if (healthbox != NULL) {
                if (HealthBar_Color(healthbox->curHP, healthbox->maxHP, 8 * 6) == BARCOLOR_RED) {
                    flags |= FlagIndex(i);
                }
            }
        }
    }

    if (flags && BattleSystem_GetRedHPSoundFlag(battleSys) == FALSE) {
        Sound_PlayEffect(SEQ_SE_DP_HINSI_sseq);
        BattleSystem_SetRedHPSoundFlag(battleSys, 1);
        BattleSystem_SetRedHPSoundEffectDelay(battleSys, 4);
    } else if (flags == 0 && BattleSystem_GetRedHPSoundFlag(battleSys)) {
        Sound_StopEffect(SEQ_SE_DP_HINSI_sseq, 0);
        BattleSystem_SetRedHPSoundFlag(battleSys, 0);
    }

    if (BattleSystem_GetRedHPSoundFlag(battleSys)) {
        int delay = BattleSystem_GetRedHPSoundEffectDelay(battleSys);

        if (Sound_IsEffectPlaying(SEQ_SE_DP_HINSI_sseq) == FALSE) {
            if (--delay == 0) {
                Sound_PlayEffect(SEQ_SE_DP_HINSI_sseq);
                BattleSystem_SetRedHPSoundEffectDelay(battleSys, 4);
            } else {
                BattleSystem_SetRedHPSoundEffectDelay(battleSys, delay);
            }
        }
    }
}
