#include "global.h"

fx32 ov96_02213514(VecFx32 *arg0, VecFx32 *arg1);

fx32 ov96_02213514(VecFx32 *pSrc, VecFx32 *arg1) {
    VecFx32 v1;
    VecFx32 v0;

    VEC_Normalize(pSrc, &v1);
    VEC_Normalize(arg1, &v0);
    return VEC_DotProduct(&v1, &v0);
}
