/* ov11_0224FD90: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "../notwin/BattleDisplay_InitTaskReturnPokemon.h"
#include "battle/battle_system.h"
#include "struct_defs/battle_system.h"
#include "battle/battle_controller.h"
#include "battle/common.h"
#include "battle_anim/battle_anim_system.h"
#include "battle_anim/struct_ball_rotation_decl.h"
#include "battle_anim/struct_ov12_02237728.h"
#include "battle_anim/struct_ov12_022380DC.h"
#include "constants/battle/battle_anim.h"
#include "constants/heap.h"
#include "generated/pokemon_sprite_attributes.h"
#include "heap.h"
#include "pokemon_sprite.h"
#include "sound_playback.h"
#include "struct_defs/battler_data.h"
#include "struct_defs/move_animation.h"
#include "sys_task.h"
#include "sys_task_manager.h"

extern const u8 sBallThrowTypes[];
extern const u16 sFadeColors[];
BallRotation *ov08_02229918(BallThrow *ballThrow);
BOOL ov08_022299E8(BallRotation *ballRotation);
void ov08_02229A2C(BallRotation *ballRotation);
void ov08_0222A494(BattlerSpriteContext *battlerSpriteCtx, enum HeapID heapID);
void sub_02007534(PokemonSprite *sprite);
void BattleDisplay_PlayMoveAnimation(BattleSystem *battleSys, BattlerData *battlerData, BattleAnimSystem *battleAnimSystem, MoveAnimation *animation);
void BattleDisplay_PopulateBattlerContext(BattleSystem *battleSys, MoveAnimation *animation, BattlerSpriteContext *battlerSpriteCtx, int battler);

void ov11_0224FD90(SysTask *task, void *data)
{
    MonReturnDataDP *monReturnData = data;
    BattleAnimSystem *battleAnimSys = BattleSystem_GetBattleAnimSystem(monReturnData->battleSys);

    switch (monReturnData->state) {
    case 0:
        if (monReturnData->isSubstitute) {
            MoveAnimation moveAnim;

            BattleController_SetMoveAnimation(monReturnData->battleSys, NULL, &moveAnim, 1, 15, monReturnData->battler, monReturnData->battler, 0);
            BattleDisplay_PlayMoveAnimation(monReturnData->battleSys, monReturnData->battlerData, battleAnimSys, &moveAnim);
            monReturnData->state++;
        } else {
            monReturnData->state = 4;
        }
        break;
    case 2:
        BattlerSpriteContext battlerSpriteCtx;
        MoveAnimation moveAnim;

        BattleDisplay_PopulateBattlerContext(monReturnData->battleSys, &monReturnData->moveAnim, &battlerSpriteCtx, monReturnData->battler);
        ov08_0222A494(&battlerSpriteCtx, HEAP_ID_BATTLE);
        BattleController_SetMoveAnimation(monReturnData->battleSys, NULL, &moveAnim, 1, 16, monReturnData->battler, monReturnData->battler, 0);
        BattleDisplay_PlayMoveAnimation(monReturnData->battleSys, monReturnData->battlerData, battleAnimSys, &moveAnim);
        monReturnData->battlerData->isAlternateSprite = 0;
        monReturnData->state++;
        break;
    case 1:
    case 3:
        BattleAnimSystem_ExecuteScript(battleAnimSys);

        if (BattleAnimSystem_IsMoveActive(battleAnimSys) == FALSE) {
            BattleAnimSystem_FreeScriptData(battleAnimSys);
            monReturnData->state++;
        }
        break;
    case 4:
        if (monReturnData->battlerType & BATTLER_THEM) {
            BallThrow ballThrow;

            ballThrow.type = sBallThrowTypes[monReturnData->battlerType];
            ballThrow.heapID = HEAP_ID_BATTLE;
            ballThrow.mode = BALL_THROW_MODE_RECALL;
            ballThrow.target = monReturnData->battler;
            ballThrow.ballID = monReturnData->capturedBall;
            ballThrow.cellActorSys = BattleSystem_GetSpriteSystem(monReturnData->battleSys);
            ballThrow.paletteSys = BattleSystem_GetPaletteData(monReturnData->battleSys);
            ballThrow.bgPrio = 1;
            ballThrow.surface = 0;
            monReturnData->ballRotation = ov08_02229918(&ballThrow);
        }

        monReturnData->state = 5;
        PokemonSprite_StartFade(monReturnData->monSprite, 0, 16, 0, sFadeColors[monReturnData->capturedBall]);

        switch (monReturnData->battlerType) {
        case 0:
        case 2:
        case 4:
            Sound_PlayPannedEffect(0x706, BATTLE_SOUND_PAN_LEFT);
            break;
        case 1:
        case 3:
        case 5:
            Sound_PlayPannedEffect(0x706, BATTLE_SOUND_PAN_RIGHT);
            break;
        }
        break;
    case 5:
        if (PokemonSprite_IsFadeActive(monReturnData->monSprite) == FALSE) {
            monReturnData->state++;
        }
        break;
    case 6:
        PokemonSprite_AddAttribute(monReturnData->monSprite, MON_SPRITE_SCALE_X, -0x20);
        PokemonSprite_AddAttribute(monReturnData->monSprite, MON_SPRITE_SCALE_Y, -0x20);
        PokemonSprite_CalcScaledYOffset(monReturnData->monSprite, monReturnData->yOffset);

        if (PokemonSprite_GetAttribute(monReturnData->monSprite, MON_SPRITE_SCALE_X) <= 0) {
            sub_02007534(monReturnData->monSprite);

            if (monReturnData->battlerType & BATTLER_THEM) {
                monReturnData->state = 7;
            } else {
                monReturnData->state = 8;
            }
        }

        break;
    case 7:
        if (ov08_022299E8(monReturnData->ballRotation) == 0) {
            ov08_02229A2C(monReturnData->ballRotation);
            monReturnData->state = 8;
        }
        break;
    case 8:
        BattleController_EmitClearCommand(monReturnData->battleSys, monReturnData->battler, monReturnData->command);
        Heap_Free(data);
        SysTask_Done(task);
        break;
    }
}
