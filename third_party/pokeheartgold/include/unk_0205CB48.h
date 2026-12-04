#ifndef POKEHEARTGOLD_UNK_0205CB48_H
#define POKEHEARTGOLD_UNK_0205CB48_H

#include "player_avatar.h"

void PlayerAvatar_GetCoordsInFront(PlayerAvatar *playerAvatar, int *x, int *z);
void PlayerAvatar_UpdateMovement(PlayerAvatar *playerAvatar);
void PlayerAvatar_MoveControl(PlayerAvatar *playerAvatar, MapLoadManager *mapLoadManager, int a2, u16 a3, u16 a4, int a5);
void sub_0205CF44(PlayerAvatar *playerAvatar);
BOOL sub_0205CF60(PlayerAvatar *playerAvatar);
void sub_0205CFBC(PlayerAvatar *playerAvatar, int direction);
int sub_0205DD94(PlayerAvatar *avatar, u16 newKeys, u16 heldKeys);
BOOL sub_0205DE98(PlayerAvatar *playerAvatar);
void sub_0205DA1C(PlayerAvatar *avatar, LocalMapObject *object, u32 movement);
struct LandDataManager;
void sub_0205D340(PlayerAvatar *playerAvatar, void *landDataManager, int dir, u16 keyPad, u16 keyPress);
void sub_0205D3A8(PlayerAvatar *playerAvatar, LocalMapObject *mapObj, const struct LandDataManager *landDataManager, int dir, u16 keyPad, u16 keyPress);
void sub_0205D640(PlayerAvatar *playerAvatar, LocalMapObject *mapObj, const struct LandDataManager *landDataManager, int dir, u16 keyPad, u16 keyPress);
void sub_0205D6E8(PlayerAvatar *playerAvatar, LocalMapObject *mapObj, const struct LandDataManager *landDataManager, int dir, u16 keyPad, u16 keyPress);

#endif // POKEHEARTGOLD_UNK_0205CB48_H
