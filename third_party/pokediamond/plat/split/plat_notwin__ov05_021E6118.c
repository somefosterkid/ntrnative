/* ov05_021E6118: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "map_object.h"
#include "player_avatar.h"
#include "struct_decls/map_object.h"

void ov05_021E6118(PlayerAvatar *arg0) {
    MapObject_CheckManagerStatus((MapObject *) arg0, (u32) Player_GetSpriteFromStateAndGender(4, PlayerAvatar_GetGender(arg0)));
}
