/* ov62_0222E888: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c+prune), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/narc.h"
#include "nnsys/g2d/g2d_Image.h"
#include "sprite_system.h"

#include "../notwin/ov62_0222E888.h"

void ov62_0222E888(UnkStruct_ov62_0222E888 *arg0)
{
  SpriteSystem_LoadCharResObj(arg0->unk_DC, arg0->unk_E0, NARC_INDEX_APPLICATION__CUSTOM_BALL__DATA__CB_DATA, 0x109, 1, NNS_G2D_VRAM_TYPE_2DSUB, 0xAFC8);
  SpriteSystem_LoadCellResObj(arg0->unk_DC, arg0->unk_E0, NARC_INDEX_APPLICATION__CUSTOM_BALL__DATA__CB_DATA, 0xAD, 1, 0xB798);
  SpriteSystem_LoadAnimResObj(arg0->unk_DC, arg0->unk_E0, NARC_INDEX_APPLICATION__CUSTOM_BALL__DATA__CB_DATA, 0x51, 1, 0xBB80);
}
