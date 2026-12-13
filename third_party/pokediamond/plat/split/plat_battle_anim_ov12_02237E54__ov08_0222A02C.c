#include "battle_anim/ov12_02237E54.h"

#include <nitro.h>
#include <string.h>

#include "struct_defs/seal_case.h"

#include "applications/capsule_menu/main.h"

#include "ball_seal_info.h"
#include "dpcall/Seal_GetYCoord.h"

int SealAnim_GetDistance(s16 x1, s16 y1, s16 x2, s16 y2)
{
    int distance;
    s16 dx = (x1 - x2);
    s16 dy = (y1 - y2) * -1;

    distance = FX_Sqrt(((dy * dy) + (dx * dx)) * FX32_ONE) / FX32_ONE;

    return distance;
}

int ov12_02237E80(BallSeal *param0)
{
    int v0;
    s16 v1 = BallSeal_GetX(param0);
    s16 v2 = Seal_GetYCoord(param0);
    v0 = SealAnim_GetDistance(v1, v2, 190, 70);

    return v0;
}

int ov12_02237EA0(BallSeal *param0);
