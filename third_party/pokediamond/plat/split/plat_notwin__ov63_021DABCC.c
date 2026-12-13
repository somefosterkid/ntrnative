#include <nitro.h>
#include <string.h>

#include "notwin/ov63_game_opening_dp.h"

#include "sprite.h"
#include "sprite_resource.h"

void ov63_021DA670(int param0, UnkStruct_ov63_021DA6E8 *param1, int param2, AffineSpriteListTemplate *param3, SpriteResourcesHeader *param4);
Sprite **ov63_021DAF80(UnkStruct_ov77_021D6734 *param0, const int param1);
void ov63_021DABCC(UnkStruct_ov63_021DA6E8 *param0, UnkStruct_ov77_021D6734 *param1);

void ov63_021DABCC(UnkStruct_ov63_021DA6E8 *param0, UnkStruct_ov77_021D6734 *param1)
{
    SpriteResourcesHeader v1;
    AffineSpriteListTemplate v0;
    int i;
    Sprite **v2;

    ov63_021DA670(4, param0, 0, &v0, &v1);
    v0.vramType = NNS_G2D_VRAM_TYPE_2DSUB;

    for (i = 0; i < 16; i++) {
        v2 = ov63_021DAF80(param1, i);
        *v2 = SpriteList_AddAffine(&v0);
        Sprite_SetAnimateFlag(*v2, FALSE);
        Sprite_SetDrawFlag(*v2, FALSE);
    }
}
