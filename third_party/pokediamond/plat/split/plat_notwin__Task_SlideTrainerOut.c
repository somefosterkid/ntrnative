/* Task_SlideTrainerOut: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "battle/battle_controller.h"
#include "generated/pokemon_sprite_attributes.h"
#include "heap.h"
#include "pokemon.h"
#include "pokemon_sprite.h"
#include "struct_defs/battle_system.h"
#include "struct_defs/battler_data.h"
#include "sys_task.h"
#include "sys_task_manager.h"

#include "../notwin/Task_ThrowTrainerBall.h"

void Task_SlideTrainerOut(SysTask *task, void *data)
{
    SlideTrainerOutDataDP *slideTrainerOutData = data;

    switch (slideTrainerOutData->state) {
    case 0:
        if (slideTrainerOutData->face == FACE_FRONT) {
            PokemonSprite_AddAttribute(slideTrainerOutData->battlerData->monSpriteBackup, MON_SPRITE_X_CENTER, 5);

            if (PokemonSprite_GetAttribute(slideTrainerOutData->battlerData->monSpriteBackup, MON_SPRITE_X_CENTER) >= 256 + 40) {
                slideTrainerOutData->state++;
            }
        } else {
            PokemonSprite_AddAttribute(slideTrainerOutData->battlerData->monSpriteBackup, MON_SPRITE_X_CENTER, -5);

            if (PokemonSprite_GetAttribute(slideTrainerOutData->battlerData->monSpriteBackup, MON_SPRITE_X_CENTER) <= -40) {
                slideTrainerOutData->state++;
            }
        }
        break;
    case 1:
        PokemonSprite_Delete(slideTrainerOutData->battlerData->monSpriteBackup);
        slideTrainerOutData->battlerData->monSpriteBackup = NULL;
        BattleController_EmitClearCommand(slideTrainerOutData->battleSys, slideTrainerOutData->battler, slideTrainerOutData->command);
        Heap_Free(slideTrainerOutData);
        SysTask_Done(task);
        break;
    }
}
