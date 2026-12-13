/* sub_02056B74: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "nitro/fs/file.h"
#include "player_avatar.h"
#include "struct_decls/map_object.h"

#ifndef TRUE
#define TRUE 1
#endif
u32 PlayerAvatar_CheckMapObjCollision(PlayerAvatar *playerAvatar, MapObject *mapObj, int dir);
BOOL sub_02056D58(PlayerAvatar *playerAvatar, MapObject *mapObj, int dir);
BOOL sub_02056CCC(PlayerAvatar *playerAvatar, MapObject *mapObj, int dir);
BOOL PlayerAvatar_WillHitBikeRamp(PlayerAvatar *playerAvatar, MapObject *mapObj, int dir);
BOOL PlayerAvatar_WillBeOnWater(PlayerAvatar *playerAvatar, MapObject *mapObj, int dir);
BOOL PlayerAvatar_WillBeOnBikeBridge(PlayerAvatar *playerAvatar, MapObject *mapObj, int dir);
BOOL PlayerAvatar_CheckBikeCollision(PlayerAvatar *playerAvatar, MapObject *mapObj, int dir);
u32 sub_02056B74(PlayerAvatar *playerAvatar, MapObject *mapObj, int dir);

u32 sub_02056B74(PlayerAvatar *playerAvatar, MapObject *mapObj, int dir)
{
    u32 collisionFlag = 0;
    u32 objCollision = PlayerAvatar_CheckMapObjCollision(playerAvatar, mapObj, dir);

    if (objCollision & 0xA) {
        collisionFlag |= 1;
        if (sub_02056D58(playerAvatar, mapObj, dir)) {
            collisionFlag |= 8;
        }
    }
    if (objCollision & 4) {
        collisionFlag |= 2;
    }
    if (sub_02056CCC(playerAvatar, mapObj, dir)) {
        collisionFlag |= 4;
    }
    if (PlayerAvatar_WillHitBikeRamp(playerAvatar, mapObj, dir) == TRUE) {
        collisionFlag |= 0x10;
    }
    if (PlayerAvatar_WillBeOnWater(playerAvatar, mapObj, dir) == TRUE) {
        collisionFlag |= 0x20;
    }
    if (PlayerAvatar_WillBeOnBikeBridge(playerAvatar, mapObj, dir) == TRUE) {
        collisionFlag |= 0x40 | 1;
    }
    if (PlayerAvatar_CheckBikeCollision(playerAvatar, mapObj, dir) == TRUE) {
        collisionFlag |= 1;
    }
    return collisionFlag;
}
