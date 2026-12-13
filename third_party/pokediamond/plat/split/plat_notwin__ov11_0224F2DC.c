/* ov11_0224F2DC: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "../notwin/ov11_0224D574.h"
#include "battle/battle_controller.h"
#include "battle/battle_system.h"
#include "battle_anim/battle_anim_system.h"
#include "battle_anim/ov12_02235E94.h"
#include "battle_anim/ov12_022380BC.h"
#include "battle_anim/struct_ov12_02236030.h"
#include "constants/battle/battle_anim.h"
#include "constants/heap.h"
#include "constants/sound.h"
#include "constants/sound_volume.h"
#include "generated/pokemon_sprite_attributes.h"
#include "heap.h"
#include "inlines.h"
#include "pokemon.h"
#include "pokemon_anim.h"
#include "pokemon_sprite.h"
#include "sound_playback.h"
#include "struct_defs/chatot_cry.h"
#include "struct_defs/move_animation.h"
#include "struct_defs/sprite_animation_frame.h"
#include "sys_task_manager.h"

#include "../notwin/ov11_0224D574.h"
#include "battle/battle_controller.h"
#include "battle_anim/battle_anim_system.h"
#include "battle_anim/ov12_02235E94.h"
#include "battle_anim/ov12_022380BC.h"
#include "constants/heap.h"
#include "constants/sound.h"
#include "pokemon_sprite.h"
#include "sound_playback.h"
#include "sys_task.h"
#include "heap.h"
void sub_02069010(SpriteAnimFrame *frames, u16 species);
void sub_02069038(PokemonAnimManager *animMan, PokemonSprite *sprite, u16 species, int face, int nature, int flip, int frame);
void sub_02069FB0(ChatotCry *chatotCry, enum PokemonCryMod cryMod, u16 species, int pan, int volume, int forceDefaultChatot, enum HeapID heapID);
extern const s16 ov08_0222D552[][3];
extern const s16 ov08_0222D554[][3];
extern const s16 gBattlerEncounterX[6][2];
extern const u16 sFadeColors[17];
void ov11_0224F2DC(SysTask *task, void *data);

void ov11_0224F2DC(SysTask *task, void *data)
{
    MonShowData *monShowData = data;

    switch (monShowData->state) {
    case 0:
        monShowData->delay = 0;
        monShowData->state++;
    case 1:
        BallCapsuleConfig ballCapCfg = { 0 };

        ballCapCfg.battlerType = monShowData->battlerType;
        ballCapCfg.mon = BattleSystem_GetPartyPokemon(monShowData->battleSys, monShowData->battler, monShowData->selectedPartySlot);

        monShowData->ballCapsuleSealEffect = ov12_02236004(HEAP_ID_BATTLE, &ballCapCfg);
        ov12_02236320(monShowData->ballCapsuleSealEffect);
        monShowData->state++;
        break;
    case 2:
        if (ov12_02237890(monShowData->battlerData->ballRotation) == 0
            && ov12_02236374(monShowData->ballCapsuleSealEffect) == 1
            && ov12_02237810(monShowData->battlerData->ballRotation) == 1) {
            if (monShowData->battlerType == 4) {
                monShowData->delay++;

                if (monShowData->delay < 12) {
                    break;
                }

                monShowData->delay = 0;
            }

            PokemonSpriteManager *monSpriteMan = BattleSystem_GetPokemonSpriteManager(monShowData->battleSys);
            SpriteAnimFrame animFrames[5];

            sub_02069010(&animFrames[0], monShowData->species);
            monShowData->battlerData->monSprite = BattleDisplay_NewPokemonSprite(monShowData->battleSys,
                monSpriteMan,
                &monShowData->spriteTemplate,
                gBattlerEncounterX[monShowData->battlerType][0],
                ov08_0222D552[monShowData->battlerType][0],
                ov08_0222D554[monShowData->battlerType][0],
                monShowData->yOffset,
                monShowData->height,
                monShowData->shadowXOffset,
                monShowData->shadowSize,
                monShowData->battler,
                &animFrames[0],
                NULL);

            PokemonSprite_SetAttribute(monShowData->battlerData->monSprite, MON_SPRITE_SCALE_X, 0);
            PokemonSprite_SetAttribute(monShowData->battlerData->monSprite, MON_SPRITE_SCALE_Y, 0);
            PokemonSprite_SetAttribute(monShowData->battlerData->monSprite, MON_SPRITE_SHADOW_SHOULD_FOLLOW_Y, FALSE);
            PokemonSprite_SetAttribute(monShowData->battlerData->monSprite, MON_SPRITE_HIDE, TRUE);
            PokemonSprite_StartFade(monShowData->battlerData->monSprite, 16, 16, 0, sFadeColors[monShowData->capturedBall]);
            PokemonSprite_SetAttribute(monShowData->battlerData->monSprite, MON_SPRITE_HIDE, FALSE);

            ov12_022363B4(monShowData->ballCapsuleSealEffect);

            if (monShowData->face == FACE_FRONT) {
                Sound_PlayPannedEffect(SEQ_SE_DP_SLOT01_sseq_1, BATTLE_SOUND_PAN_RIGHT);
            } else {
                Sound_PlayPannedEffect(SEQ_SE_DP_SLOT01_sseq_1, BATTLE_SOUND_PAN_LEFT);
            }

            monShowData->state++;
        }
        break;
    case 3:
        if (ov12_022377F8(monShowData->battlerData->ballRotation) != 1) {
            monShowData->state++;
        }
    case 4:
        if (PokemonSprite_GetAttribute(monShowData->battlerData->monSprite, MON_SPRITE_SCALE_X) == 0x100 && ov12_022363C4(monShowData->ballCapsuleSealEffect) == 0) {
            if (monShowData->face == FACE_FRONT) {
                PokemonSprite_InitAnim(monShowData->battlerData->monSprite, 1);
                PokemonSprite_SetAttribute(monShowData->battlerData->monSprite, MON_SPRITE_SHADOW_IS_AFFINE, FALSE);
                sub_02069FB0(BattleSystem_GetChatotCry(monShowData->battleSys, monShowData->battler),
                    monShowData->cryMod,
                    monShowData->species,
                    BATTLE_SOUND_PAN_RIGHT,
                    SOUND_VOLUME_MAX,
                    0,
                    HEAP_ID_BATTLE);
            } else {
                sub_02069FB0(BattleSystem_GetChatotCry(monShowData->battleSys, monShowData->battler),
                    monShowData->cryMod,
                    monShowData->species,
                    BATTLE_SOUND_PAN_LEFT,
                    SOUND_VOLUME_MAX,
                    0,
                    HEAP_ID_BATTLE);
            }

            sub_02069038(BattleSystem_GetPokemonAnimManager(monShowData->battleSys),
                monShowData->battlerData->monSprite,
                monShowData->species,
                monShowData->face,
                monShowData->nature,
                0,
                monShowData->battler);
            PokemonSprite_StartFade(monShowData->battlerData->monSprite, 16, 0, 0, sFadeColors[monShowData->capturedBall]);
            monShowData->state = 5;
        } else if (PokemonSprite_GetAttribute(monShowData->battlerData->monSprite, MON_SPRITE_SCALE_X) >= 0x100) {
            PokemonSprite_SetAttribute(monShowData->battlerData->monSprite, MON_SPRITE_SCALE_X, 0x100);
            PokemonSprite_SetAttribute(monShowData->battlerData->monSprite, MON_SPRITE_SCALE_Y, 0x100);

            if (monShowData->face == FACE_FRONT) {
                PokemonSprite_InitAnim(monShowData->battlerData->monSprite, 1);
                PokemonSprite_SetAttribute(monShowData->battlerData->monSprite, MON_SPRITE_SHADOW_IS_AFFINE, FALSE);
                sub_02069FB0(BattleSystem_GetChatotCry(monShowData->battleSys, monShowData->battler),
                    monShowData->cryMod,
                    monShowData->species,
                    BATTLE_SOUND_PAN_RIGHT,
                    SOUND_VOLUME_MAX,
                    0,
                    HEAP_ID_BATTLE);
            } else {
                sub_02069FB0(BattleSystem_GetChatotCry(monShowData->battleSys, monShowData->battler),
                    monShowData->cryMod,
                    monShowData->species,
                    BATTLE_SOUND_PAN_LEFT,
                    SOUND_VOLUME_MAX,
                    0,
                    HEAP_ID_BATTLE);
            }

            sub_02069038(BattleSystem_GetPokemonAnimManager(monShowData->battleSys),
                monShowData->battlerData->monSprite,
                monShowData->species,
                monShowData->face,
                monShowData->nature,
                0,
                monShowData->battler);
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
            ov12_0223783C(monShowData->battlerData->ballRotation);
            monShowData->battlerData->ballRotation = NULL;
            ov12_02236428(monShowData->ballCapsuleSealEffect);

            if (monShowData->isShiny) {
                MoveAnimation moveAnim;

                monShowData->battleAnimSys = BattleAnimSystem_New(HEAP_ID_BATTLE);
                BattleController_SetMoveAnimation(monShowData->battleSys, NULL, &moveAnim, 1, 11, monShowData->battler, monShowData->battler, 0);
                BattleDisplay_PlayMoveAnimation(monShowData->battleSys, monShowData->battlerData, monShowData->battleAnimSys, &moveAnim);
                monShowData->state = 7;
            } else {
                monShowData->state = 0xFF;
            }
        }
        break;
    case 7:
        BattleAnimSystem_ExecuteScript(monShowData->battleAnimSys);

        if (BattleAnimSystem_IsMoveActive(monShowData->battleAnimSys) == FALSE) {
            BattleAnimSystem_FreeScriptData(monShowData->battleAnimSys);
            BattleAnimSystem_Delete(monShowData->battleAnimSys);
            monShowData->state = 0xFF;
        }
        break;
    default:
        BattleController_EmitClearCommand(monShowData->battleSys, monShowData->battler, monShowData->command);
        Heap_Free(monShowData);
        SysTask_Destroy(task);
        break;
    }
}
