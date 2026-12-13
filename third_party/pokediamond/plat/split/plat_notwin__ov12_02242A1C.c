/* ov12_02242A1C: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/narc.h"
#include "nnsys/g2d/g2d_Image.h"
#include "palette.h"
#include "sprite_system.h"

#include "../notwin/ov12_02242A1C.h"

s32 ov12_02242A90(void *);
s32 ov12_02242C38(void *);
s32 ov12_02242EE0(void *);
s32 ov12_02242FF8(void *);

void ov12_02242A1C(UnkStruct_ov12_02242A1C *arg0) {
    SpriteSystem_LoadPaletteBuffer(arg0->unk_D0, PLTTBUF_MAIN_OBJ, arg0->unk_28, arg0->unk_2C, NARC_INDEX_CONTEST__GRAPHIC__CONTEST_OBJ, 0xA, 0, 4, NNS_G2D_VRAM_TYPE_2DMAIN, 0x80E9);
    ov12_02242C38(arg0);
    ov12_02242A90(arg0);
    ov12_02242EE0(arg0);
    ov12_02242FF8(arg0);
}
