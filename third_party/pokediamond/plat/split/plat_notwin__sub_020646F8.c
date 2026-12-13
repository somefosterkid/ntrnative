/* sub_020646F8: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "billboard.h"
#include "nnsys/g3d/kernel.h"

void sub_020646F8(Billboard *arg0) {
    ((s32 (*)(Billboard *, NNSG3dRenderObj *)) arg0->frameNum)(arg0, Billboard_GetRenderObj(arg0));
}
