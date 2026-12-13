/* Task_SetTrainerEncounter: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "battle/battle_controller.h"
#include "battle/battle_system.h"
#include "battle/terrain.h"
#include "bg_window.h"
#include "generated/pokemon_sprite_attributes.h"
#include "heap.h"
#include "pokemon_sprite.h"
#include "sprite_system.h"
#include "struct_defs/battle_system.h"
#include "sys_task.h"
#include "sys_task_manager.h"

#include "../notwin/ov11_02250060.h"

void Task_SetTrainerEncounter(SysTask *task, UnkStruct_Task_SetTrainerEncounter *data)
{
    s16 x, y;
    u32 battleType = BattleSystem_GetBattleType(data->battleSys);

    if (data->enterFrameCount < 33 && data->state >= 2 && (data->battlerType == 0 || data->battlerType == 2)) {
        Bg_SetOffset(BattleSystem_GetBgConfig(data->battleSys), 3, 1, 4);
        data->enterFrameCount++;
    }

    switch (data->state) {
    case 0:
        data->delay = 28;
        data->state++;
    case 1:
        if (--data->delay != 0) {
            break;
        }
        data->state++;
    case 2:
        if (data->face == 2) {
            ManagedSprite_GetPositionXY(data->terrain->managedSprite, &x, &y);
            if (data->battlerType == 1 || data->battlerType == 3) {
                if (x < 0xC0) {
                    ManagedSprite_OffsetPositionXY(data->terrain->managedSprite, 8, 0);
                } else {
                    ManagedSprite_SetPositionXY(data->terrain->managedSprite, 0xC0, 0x58);
                }
            }
            ManagedSprite_GetPositionXY(data->terrain->managedSprite, &x, &y);
            if (data->battlerType == 1 || (data->battlerType == 3 && (battleType == 3 || battleType == 0x83 || battleType == 7))) {
                PokemonSprite_SetAttribute(data->sprite, MON_SPRITE_X_CENTER, x);
            } else if (data->battlerType == 3) {
                x = PokemonSprite_GetAttribute(data->sprite, MON_SPRITE_X_CENTER) - x;
                x -= 0x18;
                PokemonSprite_AddAttribute(data->sprite, MON_SPRITE_X_CENTER, -x);
            } else if (data->battlerType == 5) {
                x = x - PokemonSprite_GetAttribute(data->sprite, MON_SPRITE_X_CENTER);
                x -= 0x10;
                PokemonSprite_AddAttribute(data->sprite, MON_SPRITE_X_CENTER, x);
            }
            {
                s16 targetX = data->targetX;
                if (PokemonSprite_GetAttribute(data->sprite, MON_SPRITE_X_CENTER) < targetX) {
                    break;
                }
                PokemonSprite_SetAttribute(data->sprite, MON_SPRITE_X_CENTER, targetX);
            }
            if (data->battlerType == 1 || data->battlerType == 3) {
                ManagedSprite_SetPositionXY(data->terrain->managedSprite, 0xC0, 0x58);
            }
            data->state++;
        } else {
            ManagedSprite_GetPositionXY(data->terrain->managedSprite, &x, &y);
            if (data->battlerType == 0 || data->battlerType == 2) {
                if (x > 0x40) {
                    ManagedSprite_OffsetPositionXY(data->terrain->managedSprite, -8, 0);
                } else {
                    ManagedSprite_SetPositionXY(data->terrain->managedSprite, 0x40, 0x88);
                }
            }
            ManagedSprite_GetPositionXY(data->terrain->managedSprite, &x, &y);
            if (data->battlerType == 0 || (data->battlerType == 2 && (battleType == 3 || battleType == 0x83 || battleType == 0x13 || battleType == 7))) {
                PokemonSprite_SetAttribute(data->sprite, MON_SPRITE_X_CENTER, x);
            } else if (data->battlerType == 2) {
                x = x - PokemonSprite_GetAttribute(data->sprite, MON_SPRITE_X_CENTER);
                x -= 0x18;
                PokemonSprite_AddAttribute(data->sprite, MON_SPRITE_X_CENTER, x);
            } else if (data->battlerType == 4) {
                x = PokemonSprite_GetAttribute(data->sprite, MON_SPRITE_X_CENTER) - x;
                x -= 0x10;
                PokemonSprite_AddAttribute(data->sprite, MON_SPRITE_X_CENTER, -x);
            }
            {
                s16 targetX = data->targetX;
                if (PokemonSprite_GetAttribute(data->sprite, MON_SPRITE_X_CENTER) > targetX) {
                    break;
                }
                PokemonSprite_SetAttribute(data->sprite, MON_SPRITE_X_CENTER, targetX);
            }
            if (data->battlerType == 0 || data->battlerType == 2) {
                ManagedSprite_SetPositionXY(data->terrain->managedSprite, 0x40, 0x88);
            }
            data->state++;
        }
        break;
    case 3:
        BattleController_EmitClearCommand(data->battleSys, data->battler, data->command);
        Heap_Free(data);
        SysTask_Done(task);
        break;
    case 4:
        if (data->face == 2) {
            PokemonSprite_SetAttribute(data->sprite, MON_SPRITE_X_CENTER, data->targetX);
            if (data->battlerType == 1 || data->battlerType == 3) {
                ManagedSprite_SetPositionXY(data->terrain->managedSprite, 0xC0, 0x58);
            }
        } else {
            PokemonSprite_SetAttribute(data->sprite, MON_SPRITE_X_CENTER, data->targetX);
            if (data->battlerType == 0 || data->battlerType == 2) {
                ManagedSprite_SetPositionXY(data->terrain->managedSprite, 0x40, 0x88);
            }
        }
        data->state = 3;
        break;
    }
}
