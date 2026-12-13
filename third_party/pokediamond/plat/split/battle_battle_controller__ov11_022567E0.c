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

void ov11_022564CC(BattleSystem *battleSys, int battler);

void ov11_022567E0(BattleSystem *battleSys, void *data)
{
    u8 *src = (u8 *)data;
    u8 recipient;
    u8 battler;
    int size;
    int i;

    recipient = src[0];
    battler = src[1];
    size = src[2] | (src[3] << 8);

    src += sizeof(BattleMessageInfo);

    if (recipient == COMM_RECIPIENT_SERVER) {
        for (i = 0; i < size; i++) {
            battleSys->battleCtx->ioBuffer[battler][i] = src[i];
        }
    } else if (recipient == COMM_RECIPIENT_CLIENT) {
        for (i = 0; i < size; i++) {
            battleSys->battlers[battler]->data[i] = src[i];
        }
    } else if (recipient == COMM_RECIPIENT_QUEUE) {
        int val = src[0];
        int id = src[1];

        if (BattleSystem_IsInitialized(battleSys)) {
            BattleIO_DequeueVal(battleSys->battleCtx, id, battler, val);
        }
    }
}
