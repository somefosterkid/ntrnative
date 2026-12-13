// w12b: D/P layout layer for the NitroSystem g2d animation controller: the older NitroSystem (no pActiveCurrent) via plat/nns_dp, so
// NNSG2dCellAnimation / NNSG2dMultiCellAnimation (and the Sprite anim unions) are 4 B smaller (Sprite_Delete sub_0201FFC8: transferHandle
// ldr [animData+0x5c], MultiCell nodes/cellAnims +0x70/+0x74). Same guard as the SDK header (NNS_G2D_ANIMATION_H_).
#include "../../../nns_dp/nnsys/g2d/g2d_Animation.h"
