#include "player_move.h"

#include <nitro.h>
#include <string.h>

#include "constants/map_object.h"
#include "constants/player_avatar.h"
#include "generated/movement_actions.h"

#include "struct_decls/map_object.h"

#include "map_object.h"
#include "map_object_move.h"
#include "map_tile_behavior.h"
#include "player_avatar.h"
#include "sound_playback.h"
#include "unk_020655F4.h"

#define SEQ_SE_DP_SNOW_WALK   0x61F
#define SEQ_SE_DP_FOOT3_0     0x641
#define SEQ_SE_DP_FOOT3_1     0x642
#define SEQ_SE_DP_MARSH_WALK  0x655
#define SEQ_SE_DP_KUSA        0x653

int PlayerAvatar_GetMoveState(const PlayerAvatar *playerAvatar);
BOOL MovementAction_IsWalkOnSpotSlow(enum MovementAction movementAction);

void PlayerAvatar_PlayWalkSE(PlayerAvatar *playerAvatar)
{
    if (PlayerAvatar_GetMoveState(playerAvatar) == AVATAR_MOVE_STATE_MOVING) {
        MapObject *mapObj = PlayerAvatar_GetMapObject(playerAvatar);
        u8 curTile, nextTile = MapObject_GetCurrTileBehavior(mapObj);

        int animationCode = MapObject_GetMovementAction(mapObj);
        int moveAction = MovementAction_GetDirFromAction(animationCode);

        if (moveAction == -1) {
            curTile = nextTile;
        } else {
            curTile = MapObject_GetTileBehaviorFromDir(mapObj, moveAction);
        }

        if (MapObject_IsOnSnow(mapObj, nextTile) == TRUE) {
            Sound_PlayEffect(SEQ_SE_DP_SNOW_WALK);
        }

        if (TileBehavior_IsPuddle(nextTile) == TRUE) {
            Sound_PlayEffect(SEQ_SE_DP_FOOT3_0);
        }

        if (TileBehavior_IsShallowWater(nextTile) == TRUE) {
            Sound_PlayEffect(SEQ_SE_DP_FOOT3_1);
        }

        TileBehavior_IsSand(nextTile);

        if (TileBehavior_IsMud(nextTile) == TRUE && TileBehavior_IsDeepMud(nextTile) != TRUE) {
            Sound_PlayEffect(SEQ_SE_DP_MARSH_WALK);
        }

        int code = MapObject_GetMovementAction(mapObj);

        if (!MovementAction_IsWalkOnSpotSlow(code)) {
            if (TileBehavior_IsVeryTallGrass(nextTile) == TRUE || TileBehavior_IsVeryTallGrass(curTile) == TRUE) {
                Sound_PlayEffect(SEQ_SE_DP_KUSA);
            }
        }
    }
}
