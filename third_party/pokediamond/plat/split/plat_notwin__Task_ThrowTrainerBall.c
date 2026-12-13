/* Task_ThrowTrainerBall: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "struct_defs/battle_system.h"
#include "battle_anim/struct_ball_rotation_decl.h"
#include "constants/battle.h"
#include "generated/pokemon_sprite_attributes.h"
#include "heap.h"
#include "pokemon.h"
#include "pokemon_sprite.h"
#include "sound_playback.h"
#include "sprite.h"
#include "sprite_system.h"
#include "sys_task_manager.h"

#include "../notwin/Task_ThrowTrainerBall.h"

BallRotation *ov08_02229918(BallThrow *ballThrow);
int ov08_022299E8(BallRotation *rot);
void ov08_02229A2C(BallRotation *rot);
void ov08_02229A5C(BallRotation *rot, int value);
int ov08_02229A80(BallRotation *rot);
void ov08_02229FE4(BallRotation *rot, int value);
void ov08_02229FF0(BallRotation *rot, s16 x, s16 y);
void ov08_0222A008(BallRotation *rot, int value);
void ov08_0222A00C(BallRotation *rot, int value);
void ov08_0222A018(BallRotation *rot, int value);
void ov08_0222A024(BallRotation *rot, int value);
int ov11_022302BC(BattleSystem *battleSys, int battler);
DpBattlerData *BattleSystem_GetBattlerData(BattleSystem *battleSys, int battler);
int BattleSystem_GetBattlerType(BattleSystem *battleSys, int battler);
int BattleSystem_GetBattleType(BattleSystem *battleSys);
void *BattleSystem_GetSpriteSystem(BattleSystem *battleSys);
void *BattleSystem_GetPaletteData(BattleSystem *battleSys);
SpriteManager *BattleSystem_GetSpriteManager(BattleSystem *battleSys);
ManagedSprite *BattleDisplay_NewManagedSpriteTrainer(BattleSystem *battleSys, int a, int b, int c);
void BattleController_EmitClearCommand(BattleSystem *battleSys, int battler, int command);
void sub_02007534(PokemonSprite *sprite);
void SysTask_Destroy(SysTask *task);

void Task_ThrowTrainerBall(SysTask *task, void *data)
{
    TrainerThrowBallData *trainerThrowBallData = data;
    s16 x, y;
    int animFrame;
    u32 battleType;
    s16 v5[8][5][2] = {
        { { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
        { { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
        { { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
        { { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
        { { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
        { { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
        { { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
        { { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
    };

    battleType = BattleSystem_GetBattleType(trainerThrowBallData->battleSys);

    switch (trainerThrowBallData->state) {
    case 0:
        if (trainerThrowBallData->ballTypeIn == 0) {
            trainerThrowBallData->state = 1;
        } else {
            BallThrow ballThrow;

            switch (trainerThrowBallData->ballTypeIn) {
            default:
            case 1:
                ballThrow.type = 15;
                trainerThrowBallData->ballTargetState = 3;
                ballThrow.ballID = 5;
                break;
            case 2:
                ballThrow.type = 12;
                trainerThrowBallData->ballTargetState = 0;
                ballThrow.ballID = 0x111;
                break;
            case 3:
                ballThrow.type = 13;
                trainerThrowBallData->ballTargetState = 0;
                ballThrow.ballID = 0x112;
                break;
            case 4:
                ballThrow.type = 15;
                trainerThrowBallData->ballTargetState = 3;
                ballThrow.ballID = 0x110;
                break;
            }

            ballThrow.heapID = 5;
            ballThrow.mode = 4;
            ballThrow.target = trainerThrowBallData->battler;
            ballThrow.cellActorSys = BattleSystem_GetSpriteSystem(trainerThrowBallData->battleSys);
            ballThrow.paletteSys = BattleSystem_GetPaletteData(trainerThrowBallData->battleSys);
            ballThrow.surface = 0;
            ballThrow.battleSys = trainerThrowBallData->battleSys;

            trainerThrowBallData->battlerData->ballRotation = ov08_02229918(&ballThrow);
            ov08_0222A00C(trainerThrowBallData->battlerData->ballRotation, 100);
            ov08_0222A018(trainerThrowBallData->battlerData->ballRotation, 2);
            ov08_0222A008(trainerThrowBallData->battlerData->ballRotation, 0);

            trainerThrowBallData->battlerData->managedSprite = BattleDisplay_NewManagedSpriteTrainer(trainerThrowBallData->battleSys, 0, trainerThrowBallData->backSpriteIdx, 0);
            x = PokemonSprite_GetAttribute(trainerThrowBallData->battlerData->monSprite, MON_SPRITE_X_CENTER);
            y = PokemonSprite_GetAttribute(trainerThrowBallData->battlerData->monSprite, MON_SPRITE_Y_CENTER);
            ManagedSprite_SetPositionXY(trainerThrowBallData->battlerData->managedSprite, x, y);
            ManagedSprite_SetAnimationFrame(trainerThrowBallData->battlerData->managedSprite, 0);
            ManagedSprite_SetAnim(trainerThrowBallData->battlerData->managedSprite, 0);
            PokemonSprite_SetAttribute(trainerThrowBallData->battlerData->monSprite, MON_SPRITE_HIDE, 1);

            trainerThrowBallData->state = 3;
        }
        break;
    case 1:
        if (trainerThrowBallData->face == FACE_FRONT) {
            PokemonSprite_AddAttribute(trainerThrowBallData->battlerData->monSprite, MON_SPRITE_X_CENTER, 5);

            if (PokemonSprite_GetAttribute(trainerThrowBallData->battlerData->monSprite, MON_SPRITE_X_CENTER) >= 0x114 && ov08_02229A80(trainerThrowBallData->battlerData->ballRotation) != 0) {
                ov08_02229FE4(trainerThrowBallData->battlerData->ballRotation, 1);
                ov08_02229A5C(trainerThrowBallData->battlerData->ballRotation, 0);

                if (battleType & BATTLE_TYPE_DOUBLES && (battleType & BATTLE_TYPE_2vs2) == 0) {
                    DpBattlerData *battlerData = BattleSystem_GetBattlerData(trainerThrowBallData->battleSys, ov11_022302BC(trainerThrowBallData->battleSys, trainerThrowBallData->battler));

                    ov08_02229FE4(battlerData->ballRotation, 1);
                    ov08_02229A5C(battlerData->ballRotation, 0);
                    ov08_0222A024(battlerData->ballRotation, 12);
                }
            } else if (PokemonSprite_GetAttribute(trainerThrowBallData->battlerData->monSprite, MON_SPRITE_X_CENTER) >= 0x128) {
                sub_02007534(trainerThrowBallData->battlerData->monSprite);
                trainerThrowBallData->battlerData->monSprite = NULL;
                trainerThrowBallData->state = 6;
            }
        } else {
            x = PokemonSprite_GetAttribute(trainerThrowBallData->battlerData->monSprite, MON_SPRITE_X_CENTER);
            y = PokemonSprite_GetAttribute(trainerThrowBallData->battlerData->monSprite, MON_SPRITE_Y_CENTER);
            ManagedSprite_SetPositionXY(trainerThrowBallData->battlerData->managedSprite, x, y);
            ManagedSprite_SetAnimationFrame(trainerThrowBallData->battlerData->managedSprite, 0);
            ManagedSprite_SetAnim(trainerThrowBallData->battlerData->managedSprite, 0);
            trainerThrowBallData->state = 2;
            sub_02007534(trainerThrowBallData->battlerData->monSprite);
            trainerThrowBallData->battlerData->monSprite = NULL;
        }
        break;
    case 2:
        ManagedSprite_TickFrame(trainerThrowBallData->battlerData->managedSprite);
        ManagedSprite_OffsetPositionXY(trainerThrowBallData->battlerData->managedSprite, -5, 0);
        ManagedSprite_GetPositionXY(trainerThrowBallData->battlerData->managedSprite, &x, &y);

        if (trainerThrowBallData->battlerData->ballRotation) {
            animFrame = ManagedSprite_GetAnimationFrame(trainerThrowBallData->battlerData->managedSprite);

            if (v5[trainerThrowBallData->backSpriteIdx][animFrame][0] != 0x7FFF) {
                ov08_02229FE4(trainerThrowBallData->battlerData->ballRotation, 1);
                ov08_02229FF0(trainerThrowBallData->battlerData->ballRotation, x + v5[trainerThrowBallData->backSpriteIdx][animFrame][0], y + v5[trainerThrowBallData->backSpriteIdx][animFrame][1]);

                if (animFrame == 3 && ov08_02229A80(trainerThrowBallData->battlerData->ballRotation) != 0) {
                    ov08_02229A5C(trainerThrowBallData->battlerData->ballRotation, 0);
                    ov08_0222A008(trainerThrowBallData->battlerData->ballRotation, 1);

                    if (battleType & BATTLE_TYPE_DOUBLES && (battleType & BATTLE_TYPE_2vs2) == 0) {
                        DpBattlerData *battlerData = BattleSystem_GetBattlerData(trainerThrowBallData->battleSys, ov11_022302BC(trainerThrowBallData->battleSys, trainerThrowBallData->battler));

                        ov08_02229FF0(battlerData->ballRotation, x + v5[trainerThrowBallData->backSpriteIdx][animFrame][0], y + v5[trainerThrowBallData->backSpriteIdx][animFrame][1]);
                        ov08_02229FE4(battlerData->ballRotation, 1);
                        ov08_02229A5C(battlerData->ballRotation, 0);
                        ov08_0222A008(battlerData->ballRotation, 1);
                    }
                }
            }
        }

        if (x <= -40) {
            SpriteManager *spriteMan = BattleSystem_GetSpriteManager(trainerThrowBallData->battleSys);
            int battlerSlot = BattleSystem_GetBattlerType(trainerThrowBallData->battleSys, trainerThrowBallData->battler) >> 1;

            Sprite_DeleteAndFreeResources(trainerThrowBallData->battlerData->managedSprite);
            SpriteManager_UnloadCharObjById(spriteMan, 20015 + battlerSlot);
            SpriteManager_UnloadPlttObjById(spriteMan, 20010 + battlerSlot);
            SpriteManager_UnloadCellObjById(spriteMan, 20007 + battlerSlot);
            SpriteManager_UnloadAnimObjById(spriteMan, 20007 + battlerSlot);
            trainerThrowBallData->state = 6;
        }
        break;
    case 3:
        ManagedSprite_TickFrame(trainerThrowBallData->battlerData->managedSprite);
        ManagedSprite_GetPositionXY(trainerThrowBallData->battlerData->managedSprite, &x, &y);
        animFrame = ManagedSprite_GetAnimationFrame(trainerThrowBallData->battlerData->managedSprite);

        if (trainerThrowBallData->battlerData->ballRotation != NULL) {
            if (v5[trainerThrowBallData->backSpriteIdx][animFrame][0] != 0x7FFF) {
                ov08_02229FF0(trainerThrowBallData->battlerData->ballRotation, x + v5[trainerThrowBallData->backSpriteIdx][animFrame][0], y + v5[trainerThrowBallData->backSpriteIdx][animFrame][1]);

                if (animFrame == 3) {
                    int target = trainerThrowBallData->ballTargetState;

                    if (target != ov08_02229A80(trainerThrowBallData->battlerData->ballRotation)) {
                        ov08_02229A5C(trainerThrowBallData->battlerData->ballRotation, target);
                        ov08_0222A018(trainerThrowBallData->battlerData->ballRotation, 1);
                        ov08_0222A008(trainerThrowBallData->battlerData->ballRotation, 1);

                        if (trainerThrowBallData->ballTargetState != 3) {
                            Sound_PlayEffect(0x70A);
                        }
                    }
                }
            }
        }

        if (animFrame == 4) {
            trainerThrowBallData->delay = 8;
            trainerThrowBallData->state = 4;
        }
        break;
    case 4:
        trainerThrowBallData->delay--;

        if (trainerThrowBallData->delay == 0) {
            SpriteManager *spriteMan = BattleSystem_GetSpriteManager(trainerThrowBallData->battleSys);

            Sprite_DeleteAndFreeResources(trainerThrowBallData->battlerData->managedSprite);
            SpriteManager_UnloadCharObjById(spriteMan, 20015);
            SpriteManager_UnloadPlttObjById(spriteMan, 20010);
            SpriteManager_UnloadCellObjById(spriteMan, 20007);
            SpriteManager_UnloadAnimObjById(spriteMan, 20007);
            PokemonSprite_SetAttribute(trainerThrowBallData->battlerData->monSprite, MON_SPRITE_HIDE, 0);

            if (trainerThrowBallData->ballTargetState == 3) {
                trainerThrowBallData->state = 6;
            } else {
                trainerThrowBallData->state = 5;
            }
        }
        break;
    case 5:
        if (ov08_022299E8(trainerThrowBallData->battlerData->ballRotation) != 1) {
            ov08_02229A2C(trainerThrowBallData->battlerData->ballRotation);
            trainerThrowBallData->battlerData->ballRotation = NULL;
            trainerThrowBallData->state = 6;
        }
        break;
    case 6:
        BattleController_EmitClearCommand(trainerThrowBallData->battleSys, trainerThrowBallData->battler, trainerThrowBallData->command);
        Heap_Free(trainerThrowBallData);
        SysTask_Destroy(task);
        break;
    }
}
