/* ov17_021D7934: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/heap.h"
#include "constants/narc.h"
#include "nnsys/g2d/g2d_Image.h"
#include "sprite_resource.h"
#include "sprite_transfer.h"

#include "../notwin/ov17_021D78D0.h"

void ov17_021D7934(UnkStruct_ov17_021D7934 *arg0, enum NarcID arg1, s32 arg2, s32 arg3, enum NNS_G2D_VRAM_TYPE arg4, s32 arg5) {
    SpriteTransfer_RequestCharAtEnd(SpriteResourceCollection_AddTiles(arg0->unk_40, arg1, arg2, arg3, arg5, arg4, HEAP_ID_14));
}
