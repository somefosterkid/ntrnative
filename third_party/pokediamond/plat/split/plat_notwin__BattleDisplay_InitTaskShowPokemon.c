/* BattleDisplay_InitTaskShowPokemon: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand (Platinum battle_display.c + D/P asm)), matched to the D/P asm by tools/dp/dpmatch.py */
#include "battle/battle_display.h"
#include "battle/battle_system.h"
#include "battle/common.h"
#include "battle/message_defs.h"
#include "constants/battle.h"
#include "constants/heap.h"
#include "constants/narc.h"
#include "constants/sound.h"
#include "heap.h"
#include "narc.h"
#include "pokemon.h"
#include "pokemon_sprite.h"
#include "struct_defs/battle_system.h"
#include "struct_defs/battler_data.h"
#include "sys_task.h"
#include "sys_task_manager.h"

#include "../notwin/ov11_0224D574.h"

void ov11_0224F2DC(SysTask *task, void *data);
void ov11_0224F7C4(SysTask *task, void *data);

void BattleDisplay_InitTaskShowPokemon(BattleSystem *battleSys, BattlerData *battlerData, MonShowMessage *message)
{
    BOOL isShiny;
    MonShowData *monShowData;
    int battleType = BattleSystem_GetBattleType(battleSys);
    monShowData = Heap_Alloc(HEAP_ID_BATTLE, sizeof(MonShowData));
    monShowData->state = 0;

    if (battlerData->battlerType & BATTLER_THEM) {
        monShowData->face = FACE_FRONT;
    } else {
        monShowData->face = FACE_BACK;
    }

    isShiny = !!message->isShiny;

    BuildPokemonSpriteTemplate(&monShowData->spriteTemplate, message->species, message->gender, monShowData->face, isShiny, message->formNum, message->personality);
    monShowData->yOffset = LoadPokemonSpriteYOffset(message->species, message->gender, monShowData->face, message->formNum, message->personality);

    NARC_ReadFromMemberByIndexPair(&monShowData->height, NARC_INDEX_POKETOOL__POKEGRA__POKE_YOFS, 0, message->species, 1);
    NARC_ReadFromMemberByIndexPair(&monShowData->shadowXOffset, NARC_INDEX_POKETOOL__POKEGRA__POKE_SHADOW_OFX, 0, message->species, 1);
    NARC_ReadFromMemberByIndexPair(&monShowData->shadowSize, NARC_INDEX_POKETOOL__POKEGRA__POKE_SHADOW, 0, message->species, 1);
    BattlerData_ClearSavedCursorPosition(battlerData);

    monShowData->battleSys = battleSys;
    monShowData->battlerData = battlerData;
    monShowData->command = message->command;
    monShowData->battler = battlerData->battler;
    monShowData->species = message->species;
    monShowData->battlerType = battlerData->battlerType;
    monShowData->cryMod = message->cryModulation;
    monShowData->selectedPartySlot = message->selectedPartySlot;
    monShowData->nature = Pokemon_GetNatureOf(message->personality);
    monShowData->capturedBall = message->capturedBall;
    monShowData->isShiny = message->isShiny;
    monShowData->isQuickSendOut = message->isQuickSendOut;
    monShowData->delay = 0;
    monShowData->isSubstitute = message->isSubstitute;

    for (int i = 0; i < MAX_BATTLERS; i++) {
        monShowData->moveAnim.species[i] = message->battleMonSpecies[i];
        monShowData->moveAnim.genders[i] = message->battleMonGenders[i];
        monShowData->moveAnim.isShiny[i] = message->battleMonIsShiny[i];
        monShowData->moveAnim.formNums[i] = message->battleMonFormNums[i];
        monShowData->moveAnim.personalities[i] = message->battleMonPersonalities[i];
    }

    SysTask_Start(ov11_0224F7C4, monShowData, 0);
}
