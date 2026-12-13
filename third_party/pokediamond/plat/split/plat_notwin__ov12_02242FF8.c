/* ov12_02242FF8: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c+prune), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/narc.h"
#include "nnsys/g2d/g2d_Image.h"
#include "palette.h"
#include "sprite_system.h"

#include "../notwin/ov12_02242FF8.h"

void ov12_02242FF8(UnkStruct_ov12_02242FF8 *arg0)
{
  SpriteSystem_LoadPaletteBuffer(arg0->unk_D0, PLTTBUF_MAIN_OBJ, arg0->unk_28, arg0->unk_2C, NARC_INDEX_CONTEST__GRAPHIC__CONTEST_OBJ, 0xB, 0, 1, NNS_G2D_VRAM_TYPE_2DMAIN, 0x80EC);
  SpriteSystem_LoadCharResObj(arg0->unk_28, arg0->unk_2C, NARC_INDEX_CONTEST__GRAPHIC__CONTEST_OBJ, 0x57, 1, NNS_G2D_VRAM_TYPE_2DMAIN, 0x80F0);
  SpriteSystem_LoadCellResObj(arg0->unk_28, arg0->unk_2C, NARC_INDEX_CONTEST__GRAPHIC__CONTEST_OBJ, 0x56, 1, 0x80ED);
  SpriteSystem_LoadAnimResObj(arg0->unk_28, arg0->unk_2C, NARC_INDEX_CONTEST__GRAPHIC__CONTEST_OBJ, 0x55, 1, 0x80ED);
}
