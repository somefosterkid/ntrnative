#include "pch/global_pch.h"
#define BattleSystem_GetPartner ov11_022302BC
#define ZeroDataBuffer ov11_0224D548
#include "battle/battle_io_command.h"
#include <nitro.h>
#include <string.h>
#include "constants/battle/battle_controller.h"
#include "generated/battle_boot_states.h"
#include "struct_decls/battle_system.h"
#include "struct_defs/battler_data.h"
#include "struct_defs/move_animation.h"
#include "battle/battle_context.h"
#include "battle/battle_controller.h"
#include "battle/battle_display.h"
#include "battle/battle_subscreen.h"
#include "battle/battle_system.h"
#include "battle/common.h"
#include "battle/healthbox.h"
#include "battle/idle_bounce_anim.h"
#include "battle/message_defs.h"
#include "battle/party_gauge.h"
#include "battle_anim/ov12_02235E94.h"
#include "battle_anim/ov12_022380BC.h"
#include "battle_anim/struct_ov12_02237728.h"
#include "bg_window.h"
#include "character_sprite.h"
#include "flags.h"
#include "heap.h"
#include "narc.h"
#include "palette.h"
#include "party.h"
#include "pokemon.h"
#include "pokemon_sprite.h"
#include "sprite_system.h"
void ZeroDataBuffer(BattlerData *battlerData);

void BtlIOCmd_ClearTouchScreen(BattleSystem *battleSys, BattlerData *battlerData)
{
    if (battlerData->bootState == BATTLER_BOOT_STATE_NORMAL) {
        BattleSubscreen *btlSubscreen;
        int partner;
        HealthBox *healthbox;
        btlSubscreen = BattleSystem_GetBattleSubscreen(battleSys);

        BattleSubscreen_SetupBackground(btlSubscreen, 0, 0, NULL);
        ov16_Dummy3(btlSubscreen, 0);

        partner = BattleSystem_GetPartner(battleSys, battlerData->battler);

        if (partner != battlerData->battler) {
            healthbox = BattleSystem_GetHealthBox(battleSys, partner);
            dummy_0226846C(healthbox);
        }

        Healthbox_Deactivate(&battlerData->healthbox);
        BattleSubscreen_HideBallSprites(btlSubscreen);
        BattlerData_StopIdleBounceAnim(battlerData);
    }

    BattleController_EmitClearCommand(battleSys, battlerData->battler, BATTLE_COMMAND_CLEAR_TOUCH_SCREEN);
    ZeroDataBuffer(battlerData);
}
