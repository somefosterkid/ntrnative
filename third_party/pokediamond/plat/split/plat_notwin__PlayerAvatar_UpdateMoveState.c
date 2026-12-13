/* PlayerAvatar_UpdateMoveState: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c+permute), matched to the D/P asm by tools/dp/dpmatch.py */
#include "player_avatar.h"

s32 PlayerAvatar_GetUnk10(PlayerAvatar *);
int PlayerAvatar_GetFacingDirection(PlayerAvatar *const playerAvatar);
void PlayerAvatar_SetUnk10(PlayerAvatar *playerAvatar, int param1);

s32 PlayerAvatar_UpdateMoveState(PlayerAvatar *arg0, s32 arg1)
{
  int new_var;
  if (arg1 == (-1))
  {
    PlayerAvatar_SetUnk10(arg0, 0);
    return 0;
  }
  new_var = PlayerAvatar_GetFacingDirection(arg0);
  if ((new_var != arg1) && (PlayerAvatar_GetUnk10(arg0) != 1))
  {
    PlayerAvatar_SetUnk10(arg0, 2);
    return 2;
  }
  PlayerAvatar_SetUnk10(arg0, 1);
  return 1;
}
