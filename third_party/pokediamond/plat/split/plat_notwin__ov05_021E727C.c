/* ov05_021E727C: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "map_object.h"
#include "map_object_move.h"
#include "player_avatar.h"
#include "struct_decls/map_object_manager.h"

s32 sub_02059BF4(s32);
s32 sub_02059C00(s32);
int PlayerAvatar_GetXCoord(PlayerAvatar *const playerAvatar);
int PlayerAvatar_GetZCoord(PlayerAvatar *const playerAvatar);

s32 MapObjectManager_GetFirstObjectWithXAndZ(MapObjectManager *, s32, s32);

void ov05_021E727C(PlayerAvatar *arg0, s32 arg1) {
    s32 sp0;
    s32 temp_r5;
    s32 temp_r6;
    s32 temp_r7;

    temp_r6 = PlayerAvatar_GetXCoord(arg0);
    temp_r7 = sub_02059BF4(arg1);
    sp0 = PlayerAvatar_GetZCoord(arg0);
    temp_r5 = sub_02059C00(arg1);
    MapObjectManager_GetFirstObjectWithXAndZ(MapObject_MapObjectManager(PlayerAvatar_GetMapObject(arg0)), temp_r6 + temp_r7, sp0 + temp_r5);
}
