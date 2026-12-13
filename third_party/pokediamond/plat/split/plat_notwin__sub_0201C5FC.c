/* CalcTextureDataSizeFromResourceName: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "ascii_util.h"
#include "nnsys/g3d/binres/res_struct.h"
#include "nnsys/g3d/binres/res_struct_accessor.h"

s32 sub_0201C5A4(s32, void *);
void ov13_022173D0(NNSG3dResName *resource, const char *src);

void CalcTextureDataSizeFromResourceName(s32 arg0, s8 *arg1) {
    NNSG3dResName sp0;

    ov13_022173D0(&sp0, arg1);
    sub_0201C5A4(arg0, NNS_G3dGetResDataByName(arg0 + 0x3C, &sp0));
}
