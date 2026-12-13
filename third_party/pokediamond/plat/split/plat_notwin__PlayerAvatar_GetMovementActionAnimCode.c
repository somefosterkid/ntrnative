/* PlayerAvatar_GetMovementActionAnimCode: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/player_avatar.h"
#include "player_avatar.h"
#include "sound_playback.h"
#include "struct_decls/map_object.h"

int PlayerAvatar_CalcFaceDirectionInternal(PlayerAvatar *playerAvatar, u16 pressedKeys, u16 heldKeys);
enum AvatarMoveState PlayerAvatar_GetMoveStateFromPlayerAvatarState(PlayerAvatar *playerAvatar, int direction);
void PlayerAvatar_SetUnk10(PlayerAvatar *playerAvatar, int moveState);
u32 sub_0205AFDC(int direction, int animCode);
int PlayerAvatar_GetFacingDirection(PlayerAvatar *playerAvatar);
MapObject *PlayerAvatar_GetMapObject(PlayerAvatar *playerAvatar);
BOOL PlayerAvatar_IsRunButtonHeld(PlayerAvatar *playerAvatar, u16 heldKeys);

u32 PlayerAvatar_GetMovementActionAnimCode(PlayerAvatar *playerAvatar, u16 pressedKeys, u16 heldKeys, int actionSpeed, int isRunning, int _collision)
{
    u32 animCode;
    int facingDir = PlayerAvatar_CalcFaceDirectionInternal(playerAvatar, pressedKeys, heldKeys);
    int moveState = PlayerAvatar_GetMoveStateFromPlayerAvatarState(playerAvatar, facingDir);

    PlayerAvatar_SetUnk10(playerAvatar, moveState);

    if (moveState == AVATAR_MOVE_STATE_NONE) {
        facingDir = PlayerAvatar_GetFacingDirection(playerAvatar);
        animCode = sub_0205AFDC(facingDir, 0);
        return animCode;
    }

    if (moveState == AVATAR_MOVE_STATE_TURNING) {
        animCode = sub_0205AFDC(facingDir, 0x28);
        return animCode;
    }

    PlayerAvatar_GetMapObject(playerAvatar);
    u32 collision = _collision;

    if (collision & 4) {
        animCode = 0x38;
    } else if (collision != 0) {
        animCode = 0x1c;

        if ((collision & 8) == 0) {
            Sound_PlayEffect(0x601);
        }
    } else {
        switch (actionSpeed) {
        case 0:
            animCode = 4;
            break;
        case 1:
            animCode = 8;
            break;
        case 2:
            animCode = 0xc;
            break;
        case 3:
            animCode = 0x4c;
            break;
        case 4:
            animCode = 0x10;
            break;
        case 5:
            animCode = 0x14;
            break;
        default:
            animCode = 4;
        }

        if (isRunning == TRUE && PlayerAvatar_IsRunButtonHeld(playerAvatar, heldKeys) == TRUE) {
            animCode = 0x58;
        }
    }

    return sub_0205AFDC(facingDir, animCode);
}
