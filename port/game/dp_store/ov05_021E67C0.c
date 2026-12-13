// ov05_021E67C0: the field task of a player stuck in deep mud (Platinum's FieldTask_StuckInDeepMud): turning on the spot
// five times frees him; each turn in deep grass mud can start a wild battle. Stands for the function in
// arm9/overlays/05/asm/ov05_021E67A0.s. From the asm; the environment is the struct FieldSystem_CreateTaskStuckInDeepMud
// fills.
#include "field/field_system.h"
#include "overlay006/wild_encounters.h"

#include "field_battle_data_transfer.h"
#include "field_task.h"
#include "map_object.h"
#include "map_tile_behavior.h"
#include "player_avatar.h"
#include "player_move.h"
#include "system.h"

typedef struct StuckInDeepMudTaskEnv {
    int state;
    int turns;
    FieldSystem *fieldSystem;
    PlayerAvatar *playerAvatar;
} StuckInDeepMudTaskEnv;

void MapObject_SetFlag27(MapObject *mapObj, int set);
void MonRideTaskEnv_Free(void *taskEnv);
int PlayerAvatar_GetFacingDirection(PlayerAvatar *playerAvatar);
void PlayerAvatar_SetFlag4(PlayerAvatar *playerAvatar, int set);
int sub_02057020(PlayerAvatar *playerAvatar, u16 pressedKeys, u16 heldKeys);
void sub_02057260(PlayerAvatar *playerAvatar, int animation);
int sub_0205AD98(MapObject *mapObj);
int sub_0205AFDC(int direction, int animation);
BOOL PlaySE(u16 seqID);
void *TaskManager_GetEnvironment(FieldTask *task);
FieldSystem *TaskManager_GetFieldSystem(FieldTask *task);
void sub_02046A20(FieldSystem *fieldSystem, FieldTask *task, FieldBattleDTO *dto);
u16 sub_02058720(const MapObject *mapObj);

#define TURNS_TO_GET_FREE 5

void PortRoute4_DeepMud(void); // the port's route pilot (port/game/route_gen4.c)

BOOL ov05_021E67C0(FieldTask *task)
{
    StuckInDeepMudTaskEnv *env = TaskManager_GetEnvironment(task);
    MapObject *playerObject = PlayerAvatar_GetMapObject(env->playerAvatar);
    int facing, direction, animation;

    PortRoute4_DeepMud();

    switch (env->state) {
    case 0:
        PlaySE(0x651);
        env->state++;
        // fall through
    case 1:
        if (sub_0205AD98(playerObject) == FALSE && PlayerAvatar_IsAnimationSetOrWalkOnSpotSlow(env->playerAvatar) == FALSE) {
            return FALSE;   // the last turn's animation still runs
        }

        if (env->turns >= TURNS_TO_GET_FREE) {
            PlaySE(0x652);
            PlayerAvatar_SetFlag4(env->playerAvatar, TRUE);
            MonRideTaskEnv_Free(env);
            return TRUE;
        }

        env->state++;
        // fall through
    case 2:
        facing = PlayerAvatar_GetFacingDirection(env->playerAvatar);
        direction = sub_02057020(env->playerAvatar, gSystem.pressedKeys, gSystem.heldKeys);

        if (direction == -1 || direction == facing) {
            return FALSE;
        }

        env->state = 1;
        env->turns++;

        if (TileBehavior_IsDeepMudWithGrass((u8)sub_02058720(playerObject)) == TRUE) {
            FieldSystem *fieldSystem = TaskManager_GetFieldSystem(task);
            FieldBattleDTO *dto;

            if (WildEncounters_TryMudEncounter(fieldSystem, &dto) == TRUE) {
                PlayerAvatar_SetFlag4(env->playerAvatar, TRUE);
                MonRideTaskEnv_Free(env);
                sub_02046A20(fieldSystem, task, dto);
                return FALSE;
            }
        }

        if (env->turns < TURNS_TO_GET_FREE) {
            animation = 0x28;
        } else {
            animation = 0x30;
            MapObject_SetFlag27(playerObject, TRUE);
        }

        sub_02057260(env->playerAvatar, sub_0205AFDC(direction, animation));
        return FALSE;
    }

    return FALSE;
}
