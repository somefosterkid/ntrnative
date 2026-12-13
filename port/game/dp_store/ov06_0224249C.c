/* ov06_0224249C: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hv1), matched to the D/P asm by tools/dp/dpmatch.py */
#include "../notwin/ov06_0224249C.h"
#include "nitro/fx/fx.h"
#include "nitro/fx/fx_const.h"

void PlayerAvatar_CopyPositionVector(PlayerAvatar *playerAvatar, VecFx32 *pos);

extern const DPSlidingBagStop ov06_0224F834[DP_SLIDING_BAG_STOP_COUNT];
extern const DPSlidingBag ov06_0224F8B8[DP_SLIDING_BAG_COUNT];

u8 ov06_0224249C(DPSlidingBagGym *gym, int direction)
{
    VecFx32 pos;
    u8 i, tileX, tileZ, bag, tile;
    int dir;

    PlayerAvatar_CopyPositionVector(gym->fieldSystem->playerAvatar, &pos);
    tileX = pos.x / (16 * FX32_ONE);
    tileZ = pos.z / (16 * FX32_ONE);

    for (i = 0; i < DP_SLIDING_BAG_STOP_COUNT; i++) {
        if (tileX == ov06_0224F834[i].tileX && tileZ == ov06_0224F834[i].tileZ) {
            bag = ov06_0224F834[i].bagIndex;

            if (ov06_0224F834[i].atPositionB) {
                tile = ov06_0224F8B8[bag].tileXB;
                dir = 2;
            } else {
                tile = ov06_0224F8B8[bag].tileXA;
                dir = 3;
            }

            if (tile == gym->bagTileX[bag] && dir == direction) {
                return bag;
            }
        }
    }

    return DP_SLIDING_BAG_STOP_COUNT;
}
