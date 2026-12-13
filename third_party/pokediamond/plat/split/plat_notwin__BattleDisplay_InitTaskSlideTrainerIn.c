/* BattleDisplay_InitTaskSlideTrainerIn: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "battle/battle_system.h"
#include "battle/common.h"
#include "battle/message_defs.h"
#include "constants/heap.h"
#include "heap.h"
#include "pokemon.h"
#include "pokemon_sprite.h"
#include "struct_defs/battle_system.h"
#include "struct_defs/battler_data.h"
#include "struct_defs/species.h"
#include "sys_task.h"
#include "sys_task_manager.h"

#include "../notwin/ov11_0224DD8C.h"

void sub_02068FE0(PokemonSpriteTemplate *spriteTemplate, u16 trainerType, s32 face, u8 gender);
void Task_SlideTrainerIn(SysTask *task, void *data);
extern const s16 gBattlerEncounterX[6][2];
extern const s16 gSlideTrainerInCoords[6][3];

void BattleDisplay_InitTaskSlideTrainerIn(BattleSystem *battleSys, BattlerData *battlerData, TrainerSlideInMessage *message)
{
    PokemonSpriteTemplate spriteTemplate;
    PokemonSpriteManager *monSpriteMan = BattleSystem_GetPokemonSpriteManager(battleSys);
    SlideTrainerInData *slideTrainerInData = Heap_Alloc(HEAP_ID_BATTLE, sizeof(SlideTrainerInData));
    slideTrainerInData->phase = 0;

    if (battlerData->battlerType & BATTLER_THEM) {
        slideTrainerInData->face = FACE_FRONT;
    } else {
        slideTrainerInData->face = FACE_BACK;
    }

    sub_02068FE0(&spriteTemplate, message->trainerType, slideTrainerInData->face, BattleSystem_GetTrainerGender(battleSys, battlerData->battler));

    slideTrainerInData->monSprite = battlerData->monSpriteBackup = PokemonSpriteManager_CreateSprite(monSpriteMan,
        &spriteTemplate,
        gSlideTrainerInCoords[battlerData->battlerType][0],
        gSlideTrainerInCoords[battlerData->battlerType][1],
        gSlideTrainerInCoords[battlerData->battlerType][2],
        battlerData->battler,
        NULL,
        NULL);
    slideTrainerInData->x = gBattlerEncounterX[battlerData->battlerType & BATTLER_THEM][message->posIn];
    slideTrainerInData->battleSys = battleSys;
    slideTrainerInData->command = message->command;
    slideTrainerInData->battler = battlerData->battler;

    SysTask_Start(Task_SlideTrainerIn, slideTrainerInData, 0);
}
