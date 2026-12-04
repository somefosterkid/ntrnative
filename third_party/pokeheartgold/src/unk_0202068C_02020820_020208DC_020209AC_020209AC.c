#include "global.h"

#include "unk_0202068C.h"

int sub_0202094C(NNSG3dResTex *, const NNSG3dResDictTexData *);

int sub_020209AC(NNSG3dResTex *param_1, u32 param_2) {
    return sub_0202094C(param_1, NNS_G3dGetTexDataByIdx(param_1, param_2));
}
