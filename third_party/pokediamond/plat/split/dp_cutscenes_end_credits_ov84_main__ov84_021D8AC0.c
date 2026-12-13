#include "../notwin/ov84_end_credits.h"

#include "brightness_controller.h"
#include "graphics.h"
#include "heap.h"

extern const BgTemplate ov84_021DAC70;
extern const BgTemplate ov84_021DAC8C;

void ov84_021D8C3C(DpEndCreditsSkyScene *scene);

BOOL ov84_021D88DC(DpEndCreditsBikeScene *scene, int *state);

BOOL ov84_021D8958(DpEndCreditsBikeScene *scene, int *state);

BOOL ov84_021D8AC0(DpEndCreditsSkyScene *scene, int *state)
{
    ov84_021D8C3C(scene);
    Heap_Free(scene);
    return TRUE;
}

BOOL ov84_021D8B70(DpEndCreditsSkyScene *scene, int *state);
