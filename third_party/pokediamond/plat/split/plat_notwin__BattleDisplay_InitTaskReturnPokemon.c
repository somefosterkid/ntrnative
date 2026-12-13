/* BattleDisplay_InitTaskReturnPokemon: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "battle/message_defs.h"
#include "battle_anim/struct_ball_rotation_decl.h"
#include "constants/battle.h"
#include "constants/heap.h"
#include "heap.h"
#include "pokemon_sprite.h"
#include "struct_defs/battle_system.h"
#include "struct_defs/battler_data.h"
#include "struct_defs/move_animation.h"
#include "struct_defs/species.h"
#include "sys_task.h"
#include "sys_task_manager.h"

#include "../notwin/BattleDisplay_InitTaskReturnPokemon.h"

void Task_ReturnPokemon(SysTask *task, void *data);

void BattleDisplay_InitTaskReturnPokemon(BattleSystem *battleSys, BattlerData *battlerData, MonReturnMessage *message)
{
    int i;
    MonReturnDataDP *monReturnData = Heap_Alloc(HEAP_ID_BATTLE, sizeof(MonReturnDataDP));
    monReturnData->battleSys = battleSys;
    monReturnData->battlerData = battlerData;
    monReturnData->monSprite = battlerData->monSprite;
    monReturnData->command = message->command;
    monReturnData->battler = battlerData->battler;
    monReturnData->battlerType = battlerData->battlerType;
    monReturnData->state = 0;
    monReturnData->yOffset = message->yOffset;
    monReturnData->capturedBall = message->capturedBall;
    monReturnData->isSubstitute = message->isSubstitute;

    for (i = 0; i < MAX_BATTLERS; i++) {
        monReturnData->moveAnim.species[i] = message->battleMonSpecies[i];
        monReturnData->moveAnim.genders[i] = message->battleMonGenders[i];
        monReturnData->moveAnim.isShiny[i] = message->battleMonIsShiny[i];
        monReturnData->moveAnim.formNums[i] = message->battleMonFormNums[i];
        monReturnData->moveAnim.personalities[i] = message->battleMonPersonalities[i];
    }

    SysTask_Start(Task_ReturnPokemon, monReturnData, 0);
}
