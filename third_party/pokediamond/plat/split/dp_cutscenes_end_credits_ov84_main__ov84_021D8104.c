#include "pch/global_pch.h"
#include "nitro/gx.h"

#include <nitro/code32.h>

void ov84_021D8104(int plane1, int plane2, int ev1, int ev2)
{
    G2S_SetBlendAlpha(plane1, plane2, ev1, ev2);
}

#include <nitro/codereset.h>
