#ifndef LAYER_PLAYER_AVATAR_H
#define LAYER_PLAYER_AVATAR_H

#include <nitro/types.h>

/* D/P = Platinum's PlayerAvatar minus unk_10 (symmap votes: D/P PlayerAvatar_SetUnk10 = Platinum SetMoveState, SetUnk14 = SetPlayerMoveState,
   SetState = SetPlayerState, GetUnk20 = GetSpeed, SetUnk24Unk28 = SetFaceDirection, SetUnk30 = SetSurfMountAnimManager); 15 fields, 0x3C bytes.
   0x0C: Platinum's movementActionSpeed has no D/P accessor, so the bytes stay padding here. */
struct PlayerAvatar {
    /* 0x00 */ u32 movementFlag;
    /* 0x04 */ u32 requestStateFlag;
    /* 0x08 */ u32 movementAction;
    /* 0x0C */ u8 padding0[4];
    /* 0x10 */ int moveState;
    /* 0x14 */ int playerMoveState;
    /* 0x18 */ int playerAvatarState;
    /* 0x1C */ int gender;
    /* 0x20 */ int speed;
    /* 0x24 */ s32 faceLeftOrRight;
    /* 0x28 */ s32 faceUpOrDown;
    /* 0x2C */ struct LocalMapObject *mapObject;
    /* 0x30 */ struct OverworldAnimManager *surfMountAnimMan;
    /* 0x34 */ struct PlayerData *player;
    /* 0x38 */ const struct PlayerData *playerConst;
};

#endif // LAYER_PLAYER_AVATAR_H
