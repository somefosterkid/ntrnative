/* sub_02055DAC: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/map_object.h"
#include "constants/player_avatar.h"
#include "generated/movement_actions.h"
#include "location.h"
#include "map_object.h"
#include "map_object_move.h"
#include "nitro/fs/file.h"
#include "player_avatar.h"
#include "player_move.h"
#include "sound_playback.h"
#include "struct_decls/map_object.h"
#include "unk_020655F4.h"

void sub_02056B5C(PlayerAvatar *playerAvatar, MapObject *mapObj, int action);

BOOL sub_02055DAC(PlayerAvatar *playerAvatar, int dir)
{
    MapObject *mapObj = PlayerAvatar_GetMapObject(playerAvatar);
    int moveDir = MapObject_GetMovingDir(mapObj);

    Sound_PlayEffect(SEQ_SE_DP_SUNA_sseq);

    if (moveDir == DIR_NORTH) {
        if (PlayerAvatar_GetPlayerState(playerAvatar) == PLAYER_AVATAR_CYCLING && PlayerAvatar_GetSpeed(playerAvatar) >= AVATAR_MOVE_SPEED_3) {
            if (dir == DIR_NORTH) {
                sub_02056B5C(playerAvatar, mapObj, MovementAction_TurnActionTowardsDir(moveDir, MOVEMENT_ACTION_WALK_FASTER_SOUTH));
                PlayerAvatar_SetMoveState(playerAvatar, AVATAR_MOVE_STATE_MOVING);
                return TRUE;
            }
        }

        moveDir = Direction_GetOpposite(moveDir);
        u32 collision = PlayerAvatar_CheckCollision(playerAvatar, mapObj, moveDir);

        if (collision != PLAYER_COLLISION_NONE) {
            return FALSE;
        }

        MapObject_SetStatusFlagOn(mapObj, MAP_OBJ_STATUS_LOCK_DIR | MAP_OBJ_STATUS_PAUSE_ANIMATION);
        sub_02056B5C(playerAvatar, mapObj, MovementAction_TurnActionTowardsDir(moveDir, MOVEMENT_ACTION_WALK_SLOW_NORTH));
        PlayerAvatar_ClearSpeed(playerAvatar);
        PlayerAvatar_SetForceMovement(playerAvatar, TRUE);
        PlayerAvatar_SetMoveState(playerAvatar, AVATAR_MOVE_STATE_MOVING);
        PlayerAvatar_SetMoveThroughMudFlag(playerAvatar, TRUE);
        PlayerAvatar_SetFaceDirection(playerAvatar, FACE_NONE, FACE_NONE);
        return TRUE;
    } else if (moveDir == DIR_SOUTH) {
        if (PlayerAvatar_CheckMoveThroughMudFlag(playerAvatar) == FALSE) {
            sub_02056B5C(playerAvatar, mapObj, MovementAction_TurnActionTowardsDir(moveDir, MOVEMENT_ACTION_WALK_FASTER_SOUTH));
            PlayerAvatar_SetMoveState(playerAvatar, AVATAR_MOVE_STATE_MOVING);

            if (PlayerAvatar_GetCyclingGear(playerAvatar) == 1) {
                PlayerAvatar_SetSpeed(playerAvatar, AVATAR_MOVE_SPEED_3);
            }

            PlayerAvatar_SetFaceDirection(playerAvatar, FACE_NONE, FACE_NONE);
            return TRUE;
        } else {
            MapObject_SetStatusFlagOn(mapObj, MAP_OBJ_STATUS_LOCK_DIR | MAP_OBJ_STATUS_PAUSE_ANIMATION);
            sub_02056B5C(playerAvatar, mapObj, MovementAction_TurnActionTowardsDir(moveDir, MOVEMENT_ACTION_WALK_SLOW_NORTH));
            PlayerAvatar_SetForceMovement(playerAvatar, TRUE);
            PlayerAvatar_SetMoveState(playerAvatar, AVATAR_MOVE_STATE_MOVING);
            PlayerAvatar_SetMoveThroughMudFlag(playerAvatar, TRUE);
            PlayerAvatar_SetFaceDirection(playerAvatar, FACE_NONE, FACE_NONE);
            return TRUE;
        }
    }

    return FALSE;
}
