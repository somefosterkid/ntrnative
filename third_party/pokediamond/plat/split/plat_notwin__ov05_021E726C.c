/* ov05_021E726C: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "player_avatar.h"
#include "struct_decls/map_object.h"

s32 ov05_021F3490(MapObject *, s32);

void ov05_021E726C(PlayerAvatar *arg0, s32 arg1) {
    ov05_021F3490(PlayerAvatar_GetMapObject(arg0), arg1);
}
