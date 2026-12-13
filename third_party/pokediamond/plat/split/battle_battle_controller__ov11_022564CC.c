#include "pch/global_pch.h"
#include "constants/battle/battle_controller.h"
#include <nitro.h>
#include <string.h>
#include "constants/pokemon.h"
#include "constants/species.h"
#include "generated/genders.h"
#include "struct_decls/battle_system.h"
#include "struct_defs/battle_system.h"
#include "struct_defs/battler_data.h"
#include "struct_defs/move_animation.h"
#include "battle/battle_context.h"
#include "battle/battle_controller.h"
#include "battle/battle_controller_player.h"
#include "battle/battle_lib.h"
#include "battle/battle_system.h"
#include "battle/common.h"
#include "battle/message_defs.h"
#include "communication_system.h"
#include "flags.h"
#include "move_table.h"
#include "party.h"
#include "pokemon.h"
#include "unk_0202F1D4.h"
#include "unk_0207A6DC.h"
void SendMessage(BattleSystem *battleSys, int recipient, int battler, void *message, u8 size);

void ov11_022564CC(BattleSystem *battleSys, int battler)
{
    int command = BATTLE_COMMAND_PRINT_LINK_WAIT_MESSAGE;

    if (BattleSystem_GetBattleType(battleSys) & BATTLE_TYPE_LINK) {
        SendMessage(battleSys, COMM_RECIPIENT_CLIENT, battler, &command, sizeof(command));
    }
}

void ov11_022567E0(BattleSystem *battleSys, void *data);
