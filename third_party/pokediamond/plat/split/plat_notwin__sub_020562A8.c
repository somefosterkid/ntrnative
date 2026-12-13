/* sub_020562A8: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/player_avatar.h"
#include "generated/movement_actions.h"
#include "map_object.h"
#include "player_avatar.h"
#include "sound_playback.h"
#include "struct_decls/map_object.h"
#include "unk_020655F4.h"

u32 PlayerAvatar_CheckCollision(PlayerAvatar *playerAvatar, MapObject *mapObj, int dir);
BOOL PlayerAvatar_IsRunButtonHeld(PlayerAvatar *playerAvatar, u16 keyPress);
void PlayerAvatar_IncrementStepsRecord(PlayerAvatar *playerAvatar);
void PlayerAvatar_SetMovement(PlayerAvatar *playerAvatar, MapObject *mapObj, enum MovementAction movementAction);
enum MovementAction MapObject_GetDeepSnowMovementAction(MapObject *mapObj, u8 tileBehavior, enum MovementAction defaultAction);

void sub_020562A8(PlayerAvatar *playerAvatar, MapObject *mapObj, int dir, u16 keyPad, u16 keyPress)
{
    int movementAction;
    u32 collision = PlayerAvatar_CheckCollision(playerAvatar, mapObj, dir);

    if (PlayerAvatar_GetPlayerState(playerAvatar) != PLAYER_AVATAR_SURFING) {
        if (collision & PLAYER_COLLISION_JUMP) {
            movementAction = MOVEMENT_ACTION_JUMP_FAR_NORTH;
        } else if (collision != PLAYER_COLLISION_NONE) {
            movementAction = MOVEMENT_ACTION_WALK_ON_SPOT_SLOW_NORTH;

            if ((collision & PLAYER_COLLISION_WARP) == 0) {
                Sound_PlayEffect(SEQ_SE_DP_WALL_HIT_sseq);
            }

            MapObject_Turn(mapObj, dir);
        } else {
            movementAction = MOVEMENT_ACTION_WALK_NORMAL_NORTH;

            if (PlayerData_HasRunningShoes(PlayerAvatar_PlayerData(playerAvatar)) == TRUE) {
                if (PlayerAvatar_IsRunButtonHeld(playerAvatar, keyPress) == TRUE) {
                    movementAction = MOVEMENT_ACTION_RUN_NORTH;
                }
            }

            movementAction = MapObject_GetDeepSnowMovementAction(mapObj, (u8)MapObject_GetCurrTileBehavior(mapObj), movementAction);
            PlayerAvatar_IncrementStepsRecord(playerAvatar);
            PlayerAvatar_StartStep(playerAvatar);
        }
    } else {
        if ((collision == PLAYER_COLLISION_NONE) || (collision == PLAYER_COLLISION_WATER)) {
            movementAction = MapObject_GetDeepSnowMovementAction(mapObj, (u8)MapObject_GetCurrTileBehavior(mapObj), MOVEMENT_ACTION_WALK_NORMAL_NORTH);
            PlayerAvatar_IncrementStepsRecord(playerAvatar);
            PlayerAvatar_StartStep(playerAvatar);
        } else {
            movementAction = MOVEMENT_ACTION_WALK_ON_SPOT_SLOW_NORTH;

            if ((collision & PLAYER_COLLISION_WARP) == 0) {
                Sound_PlayEffect(SEQ_SE_DP_WALL_HIT_sseq);
            }

            MapObject_Turn(mapObj, dir);
        }
    }

    movementAction = MovementAction_TurnActionTowardsDir(dir, movementAction);
    PlayerAvatar_SetMovement(playerAvatar, mapObj, movementAction);
}
