#include "global.h"

u32 sub_020208CC(NNSG3dResTex *texture, const NNSG3dResDictTexData *textureData);

s32 sub_02020910(NNSG3dResTex *arg0, u32 arg1);

s32 sub_02020910(NNSG3dResTex *arg0, u32 arg1) {
    NNSG3dResDictTexData *var_r1 = NNS_G3dGetTexDataByIdx(arg0, arg1);
    if (var_r1 == 0) {
        return 0;
    }
    return sub_020208CC(arg0, var_r1);
}
