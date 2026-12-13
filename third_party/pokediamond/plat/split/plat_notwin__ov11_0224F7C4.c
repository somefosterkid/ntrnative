/* ov11_0224F7C4: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "../notwin/naming_screen_dp.h"
#include "battle/battle_controller.h"
#include "battle/battle_system.h"
#include "battle_anim/battle_anim_system.h"
#include "battle_anim/ov12_02235E94.h"
#include "battle_anim/ov12_022380BC.h"
#include "battle_anim/struct_ball_rotation_decl.h"
#include "battle_anim/struct_ov12_02223764.h"
#include "battle_anim/struct_ov12_02235FE0_decl.h"
#include "battle_anim/struct_ov12_02236030.h"
#include "battle_anim/struct_ov12_02237728.h"
#include "battle_anim/struct_ov12_022380DC.h"
#include "constants/battle/battle_anim.h"
#include "constants/heap.h"
#include "constants/sound.h"
#include "generated/pokemon_sprite_attributes.h"
#include "heap.h"
#include "inlines.h"
#include "pokemon.h"
#include "pokemon_anim.h"
#include "pokemon_sprite.h"
#include "sound_playback.h"
#include "struct_defs/battle_system.h"
#include "struct_defs/battler_data.h"
#include "struct_defs/chatot_cry.h"
#include "struct_defs/move_animation.h"
#include "struct_defs/species.h"
#include "struct_defs/sprite_animation_frame.h"
#include "sys_task.h"
#include "sys_task_manager.h"

#include "../notwin/ov11_0224F7C4.h"

extern const s16 gEncounterCoords[6][3];
extern const s16 gBattlerEncounterX[6][2];
extern const u16 sFadeColors[];
PokemonSprite *BattleDisplay_NewPokemonSprite(BattleSystem *battleSys, PokemonSpriteManager *monSpriteMan, PokemonSpriteTemplate *spriteTemplate, int x, int y, int z, int yOffset, int height, int xOffset, int shadowSize, int battler, SpriteAnimFrame *animFrames, PokemonSpriteCallback *callback);
void BattleDisplay_PlayMoveAnimation(BattleSystem *battleSys, BattlerData *battlerData, BattleAnimSystem *battleAnimSystem, MoveAnimation *animation);
void sub_02069038(PokemonAnimManager *animMan, PokemonSprite *sprite, u16 species, int face, int nature, int unused, int battler);
void sub_02069FB0(ChatotCry *chatotCry, enum PokemonCryMod cryMod, u16 species, int pan, int volume, int unused, enum HeapID heapID);
extern const u8 sBallThrowTypes[];
void BattleDisplay_PopulateBattlerContext(BattleSystem *battleSys, MoveAnimation *animation, BattlerSpriteContext *battlerSpriteCtx, int battler);

void ov11_0224F7C4(SysTask *task, void *data)
{
    MonShowData *monShowData = data;
    BattleAnimSystem *battleAnimSys = BattleSystem_GetBattleAnimSystem(monShowData->battleSys);

    switch (monShowData->state) {
    case 0:
        BallThrow ballThrow;
        SpriteAnimFrame animFrames[5];
        PokemonSpriteManager *monSpriteMan;

        ballThrow.type = sBallThrowTypes[monShowData->battlerType];
        ballThrow.heapID = HEAP_ID_BATTLE;
        ballThrow.target = monShowData->battler;
        ballThrow.ballID = monShowData->capturedBall;
        ballThrow.cellActorSys = BattleSystem_GetSpriteSystem(monShowData->battleSys);
        ballThrow.paletteSys = BattleSystem_GetPaletteData(monShowData->battleSys);
        ballThrow.bgPrio = 1;
        ballThrow.surface = 0;

        if (monShowData->isQuickSendOut == 1) {
            ballThrow.mode = BALL_THROW_MODE_SEND_OUT_QUICK;
        } else {
            ballThrow.mode = BALL_THROW_MODE_SEND_OUT;
        }

        monShowData->ballRotation = ov12_02237728(&ballThrow);
        monSpriteMan = BattleSystem_GetPokemonSpriteManager(monShowData->battleSys);
        sub_02069010(animFrames, monShowData->species);
        monShowData->battlerData->monSprite = BattleDisplay_NewPokemonSprite(monShowData->battleSys,
            monSpriteMan,
            &monShowData->spriteTemplate,
            gBattlerEncounterX[monShowData->battlerType][0],
            gEncounterCoords[monShowData->battlerType][1],
            gEncounterCoords[monShowData->battlerType][2],
            monShowData->yOffset,
            monShowData->height,
            monShowData->shadowXOffset,
            monShowData->shadowSize,
            monShowData->battler,
            animFrames,
            NULL);

        PokemonSprite_SetAttribute(monShowData->battlerData->monSprite, MON_SPRITE_SCALE_X, 0);
        PokemonSprite_SetAttribute(monShowData->battlerData->monSprite, MON_SPRITE_SCALE_Y, 0);
        PokemonSprite_SetAttribute(monShowData->battlerData->monSprite, MON_SPRITE_SHADOW_SHOULD_FOLLOW_Y, FALSE);
        PokemonSprite_SetAttribute(monShowData->battlerData->monSprite, MON_SPRITE_HIDE, TRUE);
        monShowData->btlMonObjData = BattleMonOBJData_NewAll(monShowData->battleSys, HEAP_ID_BATTLE);
        monShowData->state++;
        break;
    case 1:
        BallCapsuleConfig ballCapCfg = { 0 };

        ballCapCfg.battlerType = monShowData->battlerType;
        ballCapCfg.mon = BattleSystem_GetPartyPokemon(monShowData->battleSys, monShowData->battler, monShowData->selectedPartySlot);
        ballCapCfg.ballTypeOverride = monShowData->capturedBall;
        monShowData->ballCapsuleSealEffect = ov12_02236004(HEAP_ID_BATTLE, &ballCapCfg);
        ov12_02236320(monShowData->ballCapsuleSealEffect);
        monShowData->state++;
        break;
    case 2:
        if (ov12_02237890(monShowData->ballRotation) != 0 && monShowData->isQuickSendOut == 0) {
            break;
        }

        if (ov12_02236374(monShowData->ballCapsuleSealEffect) != 1) {
            break;
        }

        if (ov12_02237810(monShowData->ballRotation) != 1) {
            break;
        }

        BattleMonOBJData_Free(monShowData->btlMonObjData);
        PokemonSprite_StartFade(monShowData->battlerData->monSprite, 16, 16, 0, sFadeColors[monShowData->capturedBall]);
        PokemonSprite_SetAttribute(monShowData->battlerData->monSprite, MON_SPRITE_HIDE, FALSE);
        ov12_022363B4(monShowData->ballCapsuleSealEffect);

        if (monShowData->face == FACE_FRONT) {
            Sound_PlayPannedEffect(SEQ_SE_DP_SLOT01_sseq_1, BATTLE_SOUND_PAN_RIGHT);
        } else {
            Sound_PlayPannedEffect(SEQ_SE_DP_SLOT01_sseq_1, BATTLE_SOUND_PAN_LEFT);
        }

        monShowData->state++;
        break;
    case 3:
        if (ov12_022377F8(monShowData->ballRotation) != 1) {
            monShowData->state++;
        }
    case 4:
        if (PokemonSprite_GetAttribute(monShowData->battlerData->monSprite, MON_SPRITE_SCALE_X) == 0x100 && ov12_022363C4(monShowData->ballCapsuleSealEffect) == 0) {
            if (monShowData->face == FACE_FRONT) {
                PokemonSprite_InitAnim(monShowData->battlerData->monSprite, 1);
                PokemonSprite_SetAttribute(monShowData->battlerData->monSprite, MON_SPRITE_SHADOW_IS_AFFINE, FALSE);
                sub_02069FB0(BattleSystem_GetChatotCry(monShowData->battleSys, monShowData->battler), monShowData->cryMod, monShowData->species, BATTLE_SOUND_PAN_RIGHT, 127, 0, HEAP_ID_BATTLE);
            } else {
                sub_02069FB0(BattleSystem_GetChatotCry(monShowData->battleSys, monShowData->battler), monShowData->cryMod, monShowData->species, BATTLE_SOUND_PAN_LEFT, 127, 0, HEAP_ID_BATTLE);
            }

            sub_02069038(BattleSystem_GetPokemonAnimManager(monShowData->battleSys), monShowData->battlerData->monSprite, monShowData->species, monShowData->face, monShowData->nature, 0, monShowData->battler);
            PokemonSprite_StartFade(monShowData->battlerData->monSprite, 16, 0, 0, sFadeColors[monShowData->capturedBall]);

            monShowData->state = 5;
        } else if (PokemonSprite_GetAttribute(monShowData->battlerData->monSprite, MON_SPRITE_SCALE_X) >= 0x100) {
            PokemonSprite_SetAttribute(monShowData->battlerData->monSprite, MON_SPRITE_SCALE_X, 0x100);
            PokemonSprite_SetAttribute(monShowData->battlerData->monSprite, MON_SPRITE_SCALE_Y, 0x100);

            if (monShowData->face == FACE_FRONT) {
                PokemonSprite_InitAnim(monShowData->battlerData->monSprite, 1);
                PokemonSprite_SetAttribute(monShowData->battlerData->monSprite, MON_SPRITE_SHADOW_IS_AFFINE, FALSE);
                sub_02069FB0(BattleSystem_GetChatotCry(monShowData->battleSys, monShowData->battler), monShowData->cryMod, monShowData->species, BATTLE_SOUND_PAN_RIGHT, 127, 0, HEAP_ID_BATTLE);
            } else {
                sub_02069FB0(BattleSystem_GetChatotCry(monShowData->battleSys, monShowData->battler), monShowData->cryMod, monShowData->species, BATTLE_SOUND_PAN_LEFT, 127, 0, HEAP_ID_BATTLE);
            }

            sub_02069038(BattleSystem_GetPokemonAnimManager(monShowData->battleSys), monShowData->battlerData->monSprite, monShowData->species, monShowData->face, monShowData->nature, 0, monShowData->battler);
            PokemonSprite_StartFade(monShowData->battlerData->monSprite, 16, 0, 1, sFadeColors[monShowData->capturedBall]);

            monShowData->state = 5;
        } else {
            PokemonSprite_AddAttribute(monShowData->battlerData->monSprite, MON_SPRITE_SCALE_X, 0x20);
            PokemonSprite_AddAttribute(monShowData->battlerData->monSprite, MON_SPRITE_SCALE_Y, 0x20);
            PokemonSprite_CalcScaledYOffset(monShowData->battlerData->monSprite, monShowData->height);
        }
        break;
    case 5:
        if (ov12_022363C4(monShowData->ballCapsuleSealEffect) == 0) {
            monShowData->state = 6;
        }
        break;
    case 6:
        if (PokemonAnimManager_HasAnimCompleted(BattleSystem_GetPokemonAnimManager(monShowData->battleSys), monShowData->battler) == TRUE
            && PokemonSprite_IsAnimActive(monShowData->battlerData->monSprite) == FALSE) {
            ov12_0223783C(monShowData->ballRotation);
            ov12_02236428(monShowData->ballCapsuleSealEffect);

            if (monShowData->isShiny) {
                MoveAnimation moveAnim;

                BattleController_SetMoveAnimation(monShowData->battleSys, NULL, &moveAnim, 1, 11, monShowData->battler, monShowData->battler, 0);
                BattleDisplay_PlayMoveAnimation(monShowData->battleSys, monShowData->battlerData, battleAnimSys, &moveAnim);
                monShowData->state = 7;
            } else {
                monShowData->state = 8;
            }
        }
        break;
    case 7:
    case 9:
    case 11:
        BattleAnimSystem_ExecuteScript(battleAnimSys);

        if (BattleAnimSystem_IsMoveActive(battleAnimSys) == FALSE) {
            BattleAnimSystem_FreeScriptData(battleAnimSys);
            monShowData->state++;
        }
        break;
    case 8:
        if (monShowData->isSubstitute) {
            MoveAnimation moveAnimSub;

            BattleController_SetMoveAnimation(monShowData->battleSys, NULL, &moveAnimSub, 1, 15, monShowData->battler, monShowData->battler, 0);
                BattleDisplay_PlayMoveAnimation(monShowData->battleSys, monShowData->battlerData, battleAnimSys, &moveAnimSub);
            monShowData->state++;
        } else {
            monShowData->state = 0xFF;
        }
        break;
    case 10:
        BattlerSpriteContext battlerSpriteCtx;
        MoveAnimation moveAnimOutline;

        BattleDisplay_PopulateBattlerContext(monShowData->battleSys, &monShowData->moveAnim, &battlerSpriteCtx, monShowData->battler);
        ov12_02238390(&battlerSpriteCtx, HEAP_ID_BATTLE);
        BattleController_SetMoveAnimation(monShowData->battleSys, NULL, &moveAnimOutline, 1, 16, monShowData->battler, monShowData->battler, 0);
                BattleDisplay_PlayMoveAnimation(monShowData->battleSys, monShowData->battlerData, battleAnimSys, &moveAnimOutline);

        monShowData->battlerData->isAlternateSprite = 1;
        monShowData->state++;
        break;
    default:
        BattleController_EmitClearCommand(monShowData->battleSys, monShowData->battler, monShowData->command);
        Heap_Free(data);
        SysTask_Done(task);
        break;
    }
}
