/* Task_PlayFaintingSequence: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "../notwin/naming_screen_dp.h"
#include "battle/battle_controller.h"
#include "battle/battle_system.h"
#include "battle_anim/battle_anim_system.h"
#include "battle_anim/struct_ov12_022380DC.h"
#include "constants/battle/battle_anim.h"
#include "constants/graphics.h"
#include "constants/heap.h"
#include "constants/sound.h"
#include "constants/sound_volume.h"
#include "generated/pokemon_sprite_attributes.h"
#include "heap.h"
#include "inlines.h"
#include "pokemon.h"
#include "pokemon_sprite.h"
#include "sound_playback.h"
#include "struct_defs/battle_system.h"
#include "struct_defs/battler_data.h"
#include "struct_defs/move_animation.h"
#include "sys_task.h"
#include "sys_task_manager.h"

#include "../notwin/ov11_02252B30.h"

void Task_PlayFaintingSequence(SysTask *task, void *data);
void sub_02069FB0(void *chatotCry, int cryType, int species, int pan, int volume, int isTransformed, int heapID);

void Task_PlayFaintingSequence(SysTask *task, void *data)
{
    FaintingSequenceData *faintingSequenceData = data;
    BattleAnimSystem *battleAnimSys = BattleSystem_GetBattleAnimSystem(faintingSequenceData->battleSys);
    int y;
    int height;

    switch (faintingSequenceData->state) {
    case 0:
        if (faintingSequenceData->isSubstitute) {
            MoveAnimation moveAnim;

            BattleController_SetMoveAnimation(faintingSequenceData->battleSys, NULL, &moveAnim, 1, 15, faintingSequenceData->battler, faintingSequenceData->battler, NULL);
            BattleDisplay_PlayMoveAnimation(faintingSequenceData->battleSys, faintingSequenceData->battlerData, battleAnimSys, &moveAnim);
            faintingSequenceData->state++;
        } else {
            faintingSequenceData->state = 4;
        }
        break;
    case 2:
        BattlerSpriteContext battlerSpriteCtx;
        MoveAnimation moveAnim;

        BattleDisplay_PopulateBattlerContext(faintingSequenceData->battleSys, &faintingSequenceData->moveAnim, &battlerSpriteCtx, faintingSequenceData->battler);
        ov08_0222A494(&battlerSpriteCtx, HEAP_ID_BATTLE);

        BattleController_SetMoveAnimation(faintingSequenceData->battleSys, NULL, &moveAnim, 1, 16, faintingSequenceData->battler, faintingSequenceData->battler, NULL);
        BattleDisplay_PlayMoveAnimation(faintingSequenceData->battleSys, faintingSequenceData->battlerData, battleAnimSys, &moveAnim);
        faintingSequenceData->battlerData->isAlternateSprite = 0;
        faintingSequenceData->state++;
        break;
    case 1:
    case 3:
        BattleAnimSystem_ExecuteScript(battleAnimSys);

        if (BattleAnimSystem_IsMoveActive(battleAnimSys) == FALSE) {
            BattleAnimSystem_FreeScriptData(battleAnimSys);
            faintingSequenceData->state++;
        }
        break;
    case 4: {
        int pan;

        if (faintingSequenceData->face == FACE_FRONT) {
            pan = BATTLE_SOUND_PAN_RIGHT;
        } else {
            pan = BATTLE_SOUND_PAN_LEFT;
        }

        sub_02069FB0(BattleSystem_GetChatotCry(faintingSequenceData->battleSys, faintingSequenceData->battler),
            POKECRY_FAINT,
            faintingSequenceData->species,
            pan,
            SOUND_VOLUME_MAX,
            faintingSequenceData->isTransformed,
            HEAP_ID_BATTLE);
        faintingSequenceData->state++;
    }
    case 5:
        if (Sound_IsPokemonCryPlaying() == FALSE) {
            faintingSequenceData->state++;
        }
        break;
    case 6:
        if (faintingSequenceData->face == FACE_FRONT) {
            Sound_PlayPannedEffect(SEQ_SE_DP_POKE_DEAD3_sseq, BATTLE_SOUND_PAN_RIGHT);
        } else {
            Sound_PlayPannedEffect(SEQ_SE_DP_POKE_DEAD3_sseq, BATTLE_SOUND_PAN_LEFT);
        }

        if (PokemonSprite_GetAttribute(faintingSequenceData->monSprite, MON_SPRITE_SHADOW_HEIGHT) > 0) {
            faintingSequenceData->state = 7;
        } else {
            faintingSequenceData->state = 8;
        }
        break;
    case 7:
        height = PokemonSprite_GetAttribute(faintingSequenceData->monSprite, MON_SPRITE_SHADOW_HEIGHT);
        height -= 8;

        if (height < 0) {
            height = 0;
        }

        PokemonSprite_SetAttribute(faintingSequenceData->monSprite, MON_SPRITE_SHADOW_HEIGHT, height);

        if (height) {
            break;
        }

        faintingSequenceData->state++;
    case 8:
        height = LoadPokemonSpriteYOffset(faintingSequenceData->species, faintingSequenceData->gender, faintingSequenceData->face, faintingSequenceData->form, faintingSequenceData->personality);
        height = MON_SPRITE_FRAME_HEIGHT - height;
        PokemonSprite_SetPartialDraw(faintingSequenceData->monSprite, 0, 0, MON_SPRITE_FRAME_WIDTH, height);
        faintingSequenceData->state++;
        break;
    case 9:
        y = PokemonSprite_GetAttribute(faintingSequenceData->monSprite, MON_SPRITE_Y_CENTER);
        y += 8;
        PokemonSprite_SetAttribute(faintingSequenceData->monSprite, MON_SPRITE_Y_CENTER, y);
        height = PokemonSprite_GetAttribute(faintingSequenceData->monSprite, MON_SPRITE_DRAW_HEIGHT);
        height -= 8;

        if (height < 0) {
            height = 0;
        }

        PokemonSprite_SetAttribute(faintingSequenceData->monSprite, MON_SPRITE_DRAW_HEIGHT, height);

        if (height == 0) {
            PokemonSprite_Delete(faintingSequenceData->monSprite);
            faintingSequenceData->state++;
        }
        break;
    case 10:
        BattleController_EmitClearCommand(faintingSequenceData->battleSys, faintingSequenceData->battler, faintingSequenceData->command);
        Heap_Free(data);
        SysTask_Done(task);
        break;
    }
}
