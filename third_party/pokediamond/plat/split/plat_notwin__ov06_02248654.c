/* HideAndStopPlayerMapObj: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "map_object.h"
#include "player_avatar.h"
#include "struct_decls/map_object.h"

#include "../notwin/ov06_02248654.h"

void MapObject_UnpauseMovement(MapObject *mapObj);

void HideAndStopPlayerMapObj(UnkStruct_ov06_02248654 *arg0, s32 arg1) {
    MapObject *temp_r0;

    temp_r0 = PlayerAvatar_GetMapObject(arg0->unk_60->unk_38);
    MapObject_UnpauseMovement(temp_r0);
    MapObject_SetHidden(temp_r0, arg1);
}
