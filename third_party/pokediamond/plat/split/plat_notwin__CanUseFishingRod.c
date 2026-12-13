/* CanUseFishingRod: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "map_object.h"
#include "map_tile_behavior.h"
#include "player_avatar.h"

#include "../notwin/sub_0205D860.h"

s32 CanUseFishingRod(UnkStruct_CanUseFishingRod *arg0) {
    if (arg0->unk_04 == 1) {
        return 2;
    }
    if (TileBehavior_IsSurfable((u8) arg0->unk_0C) == 1) {
        if (((TileBehavior_IsBridge((u8) arg0->unk_0E) == 1) || (TileBehavior_IsBridgeStart((u8) arg0->unk_0E) == 1)) && (MapObject_IsStatusOnElevatedBridge(PlayerAvatar_GetMapObject(arg0->unk_14)) == 1)) {
            return -1;
        }
        return 0;
    }
    return -1;
}
