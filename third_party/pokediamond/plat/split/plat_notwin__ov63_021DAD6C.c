/* ov63_021DAD6C: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "../notwin/ov63_game_opening_dp.h"
#include "nitro/fx/fx.h"
#include "sprite.h"

extern const fx32 ov63_021DBF4C[3];
extern const fx32 ov63_021DBF58[3];

void ov63_021DAD6C(UnkStruct_ov63_021DA6E8 *param0, int param1)
{
    VecFx32 position;
    int indices1[3] = { 3, 4, 5 };
    int indices2[3] = { 6, 7, 8 };
    u8 i;

    if (param1 >= 1480) {
        for (i = 0; i < 3; i++) {
            position = *Sprite_GetPosition(param0->unk_18C[indices1[i]]);
            position.x -= ov63_021DBF4C[i];
            position.y -= FX32_CONST(4);
            Sprite_SetPosition(param0->unk_18C[indices1[i]], &position);
        }
    }

    if (param1 >= 1510) {
        for (i = 0; i < 3; i++) {
            position = *Sprite_GetPosition(param0->unk_18C[indices2[i]]);
            position.x -= ov63_021DBF58[i];
            position.y -= FX32_CONST(4);
            Sprite_SetPosition(param0->unk_18C[indices2[i]], &position);
        }
    }
}
