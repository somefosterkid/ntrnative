/* ov11_0224EEA0: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "../notwin/ov11_0224D574.h"
#include "battle/battle_controller.h"
#include "battle/battle_system.h"
#include "battle_anim/battle_anim_system.h"
#include "constants/battle.h"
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
#include "sprite_system.h"
#include "struct_defs/chatot_cry.h"
#include "struct_defs/move_animation.h"
#include "sys_task.h"
#include "sys_task_manager.h"

void ov11_0224EEA0(SysTask *task, void *data);
void sub_02069038(PokemonAnimManager *animMan, PokemonSprite *sprite, u16 species, int face, int nature, int flip, int frame);
void sub_02069FB0(ChatotCry *chatotCry, enum PokemonCryMod cryMod, u16 species, int pan, int volume, int forceDefaultChatot, enum HeapID heapID);

void ov11_0224EEA0(SysTask *task, void *data)
{
    MonEncounterData *monEncounterData = data;
    BattleAnimSystem *battleAnimSys = BattleSystem_GetBattleAnimSystem(monEncounterData->battleSys);
    s16 x, y;

    switch (monEncounterData->state) {
    case 0:
        monEncounterData->delay = 28;
        monEncounterData->state++;
    case 1:
        if (--monEncounterData->delay) {
            break;
        }

        monEncounterData->state++;
    case 2:
        if (monEncounterData->face == FACE_FRONT) {
            ManagedSprite_GetPositionXY(monEncounterData->terrain->managedSprite, &x, &y);

            if (monEncounterData->battlerType == BATTLER_TYPE_SOLO_ENEMY || monEncounterData->battlerType == BATTLER_TYPE_ENEMY_SIDE_SLOT_1) {
                if (x < (24 * 8)) {
                    ManagedSprite_OffsetPositionXY(monEncounterData->terrain->managedSprite, 8, 0);
                } else {
                    ManagedSprite_SetPositionXY(monEncounterData->terrain->managedSprite, 24 * 8, 8 * 11);
                }
            }

            ManagedSprite_GetPositionXY(monEncounterData->terrain->managedSprite, &x, &y);

            if (monEncounterData->battlerType == BATTLER_TYPE_SOLO_ENEMY) {
                PokemonSprite_SetAttribute(monEncounterData->sprite, MON_SPRITE_X_CENTER, x);
            } else if (monEncounterData->battlerType == BATTLER_TYPE_ENEMY_SIDE_SLOT_1) {
                x = PokemonSprite_GetAttribute(monEncounterData->sprite, MON_SPRITE_X_CENTER) - x;
                x -= 24;

                PokemonSprite_AddAttribute(monEncounterData->sprite, MON_SPRITE_X_CENTER, -x);
            } else if (monEncounterData->battlerType == BATTLER_TYPE_ENEMY_SIDE_SLOT_2) {
                x = x - PokemonSprite_GetAttribute(monEncounterData->sprite, MON_SPRITE_X_CENTER);
                x -= 16;

                PokemonSprite_AddAttribute(monEncounterData->sprite, MON_SPRITE_X_CENTER, x);
            }

            if (PokemonSprite_GetAttribute(monEncounterData->sprite, MON_SPRITE_X_CENTER) >= monEncounterData->targetPos) {
                PokemonSprite_InitAnim(monEncounterData->sprite, 1);
                PokemonSprite_SetAttribute(monEncounterData->sprite, MON_SPRITE_SHADOW_SHOULD_FOLLOW_Y, FALSE);
                PokemonSprite_SetAttribute(monEncounterData->sprite, MON_SPRITE_SHADOW_IS_AFFINE, FALSE);
                PokemonSprite_SetAttribute(monEncounterData->sprite, MON_SPRITE_X_CENTER, monEncounterData->targetPos);
                sub_02069038(BattleSystem_GetPokemonAnimManager(monEncounterData->battleSys), monEncounterData->sprite, monEncounterData->species, monEncounterData->face, monEncounterData->nature, 0, monEncounterData->battler);
                sub_02069FB0(BattleSystem_GetChatotCry(monEncounterData->battleSys, monEncounterData->battler), monEncounterData->cryMod, monEncounterData->species, BATTLE_SOUND_PAN_RIGHT, SOUND_VOLUME_MAX, 0, HEAP_ID_BATTLE);

                if (monEncounterData->battlerType == BATTLER_TYPE_SOLO_ENEMY || monEncounterData->battlerType == BATTLER_TYPE_ENEMY_SIDE_SLOT_1) {
                    ManagedSprite_SetPositionXY(monEncounterData->terrain->managedSprite, 24 * 8, 8 * 11);
                }

                PokemonSprite_StartFade(monEncounterData->sprite, 8, 0, 0, 0);
                monEncounterData->state++;
            }
        } else {
            ManagedSprite_GetPositionXY(monEncounterData->terrain->managedSprite, &x, &y);

            if (monEncounterData->battlerType == BATTLER_TYPE_SOLO_PLAYER || monEncounterData->battlerType == BATTLER_TYPE_PLAYER_SIDE_SLOT_1) {
                if (x > 64) {
                    ManagedSprite_OffsetPositionXY(monEncounterData->terrain->managedSprite, -8, 0);
                } else {
                    ManagedSprite_SetPositionXY(monEncounterData->terrain->managedSprite, 64, 128 + 8);
                }
            }

            ManagedSprite_GetPositionXY(monEncounterData->terrain->managedSprite, &x, &y);

            if (monEncounterData->battlerType == BATTLER_TYPE_SOLO_PLAYER) {
                PokemonSprite_SetAttribute(monEncounterData->sprite, MON_SPRITE_X_CENTER, x);
            } else if (monEncounterData->battlerType == BATTLER_TYPE_PLAYER_SIDE_SLOT_1) {
                x = x - PokemonSprite_GetAttribute(monEncounterData->sprite, MON_SPRITE_X_CENTER);
                x -= 24;
                PokemonSprite_AddAttribute(monEncounterData->sprite, MON_SPRITE_X_CENTER, x);
            } else if (monEncounterData->battlerType == BATTLER_TYPE_PLAYER_SIDE_SLOT_2) {
                x = PokemonSprite_GetAttribute(monEncounterData->sprite, MON_SPRITE_X_CENTER) - x;
                x -= 16;
                PokemonSprite_AddAttribute(monEncounterData->sprite, MON_SPRITE_X_CENTER, -x);
            }

            if (PokemonSprite_GetAttribute(monEncounterData->sprite, MON_SPRITE_X_CENTER) <= monEncounterData->targetPos) {
                PokemonSprite_SetAttribute(monEncounterData->sprite, MON_SPRITE_X_CENTER, monEncounterData->targetPos);
                sub_02069038(BattleSystem_GetPokemonAnimManager(monEncounterData->battleSys), monEncounterData->sprite, monEncounterData->species, monEncounterData->face, monEncounterData->nature, 0, monEncounterData->battler);
                sub_02069FB0(BattleSystem_GetChatotCry(monEncounterData->battleSys, monEncounterData->battler), monEncounterData->cryMod, monEncounterData->species, BATTLE_SOUND_PAN_LEFT, SOUND_VOLUME_MAX, 0, HEAP_ID_BATTLE);

                if (monEncounterData->battlerType == BATTLER_TYPE_SOLO_PLAYER || monEncounterData->battlerType == BATTLER_TYPE_PLAYER_SIDE_SLOT_1) {
                    ManagedSprite_SetPositionXY(monEncounterData->terrain->managedSprite, 64, 128 + 8);
                }

                monEncounterData->state++;
            }
        }
        break;
    case 3:
        if (PokemonAnimManager_HasAnimCompleted(BattleSystem_GetPokemonAnimManager(monEncounterData->battleSys), monEncounterData->battler) == TRUE
            && PokemonSprite_IsAnimActive(monEncounterData->sprite) == FALSE) {
            if (monEncounterData->isShiny) {
                MoveAnimation moveAnim;

                BattleController_SetMoveAnimation(monEncounterData->battleSys, NULL, &moveAnim, 1, 11, monEncounterData->battler, monEncounterData->battler, 0);
                BattleDisplay_PlayMoveAnimation(monEncounterData->battleSys, monEncounterData->battlerData, battleAnimSys, &moveAnim);
                monEncounterData->state = 4;
            } else {
                monEncounterData->state = 0xFF;
            }
        }
        break;
    case 4:
        BattleAnimSystem_ExecuteScript(battleAnimSys);

        if (BattleAnimSystem_IsMoveActive(battleAnimSys) == FALSE) {
            BattleAnimSystem_FreeScriptData(battleAnimSys);
            monEncounterData->state = 0xFF;
        }
        break;
    case 5: {
        u8 face = monEncounterData->face;

        if (face == FACE_FRONT) {
            PokemonSprite_InitAnim(monEncounterData->sprite, 1);
            PokemonSprite_SetAttribute(monEncounterData->sprite, MON_SPRITE_SHADOW_SHOULD_FOLLOW_Y, FALSE);
            PokemonSprite_SetAttribute(monEncounterData->sprite, MON_SPRITE_SHADOW_IS_AFFINE, FALSE);
            PokemonSprite_SetAttribute(monEncounterData->sprite, MON_SPRITE_X_CENTER, monEncounterData->targetPos);
            sub_02069038(BattleSystem_GetPokemonAnimManager(monEncounterData->battleSys), monEncounterData->sprite, monEncounterData->species, monEncounterData->face, monEncounterData->nature, 0, monEncounterData->battler);
            sub_02069FB0(BattleSystem_GetChatotCry(monEncounterData->battleSys, monEncounterData->battler), monEncounterData->cryMod, monEncounterData->species, BATTLE_SOUND_PAN_RIGHT, SOUND_VOLUME_MAX, 0, HEAP_ID_BATTLE);

            if (monEncounterData->battlerType == BATTLER_TYPE_SOLO_ENEMY || monEncounterData->battlerType == BATTLER_TYPE_ENEMY_SIDE_SLOT_1) {
                ManagedSprite_SetPositionXY(monEncounterData->terrain->managedSprite, 24 * 8, 8 * 11);
            }

            PokemonSprite_StartFade(monEncounterData->sprite, 8, 0, 0, 0);
        } else {
            sub_02069038(BattleSystem_GetPokemonAnimManager(monEncounterData->battleSys), monEncounterData->sprite, monEncounterData->species, face, monEncounterData->nature, 0, monEncounterData->battler);
            sub_02069FB0(BattleSystem_GetChatotCry(monEncounterData->battleSys, monEncounterData->battler), monEncounterData->cryMod, monEncounterData->species, BATTLE_SOUND_PAN_LEFT, SOUND_VOLUME_MAX, 0, HEAP_ID_BATTLE);
            PokemonSprite_SetAttribute(monEncounterData->sprite, MON_SPRITE_X_CENTER, monEncounterData->targetPos);

            if (monEncounterData->battlerType == BATTLER_TYPE_SOLO_PLAYER || monEncounterData->battlerType == BATTLER_TYPE_PLAYER_SIDE_SLOT_1) {
                ManagedSprite_SetPositionXY(monEncounterData->terrain->managedSprite, 64, 128 + 8);
            }
        }

        monEncounterData->state = 3;
        break;
    }
    default:
        BattleController_EmitClearCommand(monEncounterData->battleSys, monEncounterData->battler, monEncounterData->command);
        Heap_Free(data);
        SysTask_Done(task);
        break;
    }
}
