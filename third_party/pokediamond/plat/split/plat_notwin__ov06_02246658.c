/* HidePlayerMapObj: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "map_object.h"
#include "player_avatar.h"

#include "../notwin/ov06_02246658.h"

void HidePlayerMapObj(UnkStruct_ov06_02246658 *arg0, s32 arg1) {
    MapObject_SetHidden(PlayerAvatar_GetMapObject(arg0->unk_38), arg1);
}
