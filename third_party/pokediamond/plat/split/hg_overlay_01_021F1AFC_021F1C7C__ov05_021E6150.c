#include "global.h"

#include "player_avatar.h"

s32 ov01_021F3084(PlayerAvatar *, u32);

void ov01_021F1C7C(PlayerAvatar *arg0);

void ov01_021F1CD0(PlayerAvatar *arg0);

void ov01_021F1CEC(PlayerAvatar *arg0);
void ov01_021F1D08(PlayerAvatar *arg0);
void ov01_021F1D24(PlayerAvatar *arg0);
void ov01_021F1D40(PlayerAvatar *arg0);

void ov01_021F1D5C(PlayerAvatar *arg0);
void ov01_021F1D78(PlayerAvatar *arg0);

s32 ov01_021F1DF4(FieldSystem *, PlayerAvatar *, s32, s32);
s32 ov01_021F2538(FieldSystem *, PlayerAvatar *, s32);
s32 sub_0205CBE4(PlayerAvatar *, s32);
s32 ov01_021F1D94(FieldSystem *fieldSystem, PlayerAvatar *playerAvatar, s32 direction, s32 playerEvents);

void ov01_021F1C7C(PlayerAvatar *avatar);

void ov01_021F1C98(PlayerAvatar *arg0);

void ov01_021F1C98(PlayerAvatar *avatar) {
    ov01_021F3084(avatar, PlayerAvatar_GetSpriteByStateAndGender(7, PlayerAvatar_GetGender(avatar)));
}

void ov01_021F1CB4(PlayerAvatar *arg0);

void ov01_021F1CB4(PlayerAvatar *avatar) {
    ov01_021F3084(avatar, PlayerAvatar_GetSpriteByStateAndGender(8, PlayerAvatar_GetGender(avatar)));
}

void ov01_021F1CD0(PlayerAvatar *avatar) {
    ov01_021F3084(avatar, PlayerAvatar_GetSpriteByStateAndGender(9, PlayerAvatar_GetGender(avatar)));
}

void ov01_021F1CEC(PlayerAvatar *avatar);

void ov01_021F1D08(PlayerAvatar *avatar);

void ov01_021F1D24(PlayerAvatar *avatar);

void ov01_021F1D40(PlayerAvatar *avatar);

void ov01_021F1D5C(PlayerAvatar *avatar);

void ov01_021F1D78(PlayerAvatar *avatar);

s32 ov01_021F1D94(FieldSystem *fieldSystem, PlayerAvatar *playerAvatar, s32 direction, s32 playerEvents);
