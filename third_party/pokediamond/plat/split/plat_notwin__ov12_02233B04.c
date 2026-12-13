#include "constants/narc.h"
#include "nnsys/g2d/g2d_Image.h"
#include "sprite_system.h"
#include "palette.h"

void ov12_02233B04(PaletteData *param0, SpriteSystem *param1, SpriteManager *param2)
{
    SpriteSystem_LoadCharResObj(param1, param2, NARC_INDEX_CONTEST__GRAPHIC__CONTEST_OBJ, 14, TRUE, NNS_G2D_VRAM_TYPE_2DMAIN, 33013);
    SpriteSystem_LoadCellResObj(param1, param2, NARC_INDEX_CONTEST__GRAPHIC__CONTEST_OBJ, 13, TRUE, 33011);
    SpriteSystem_LoadAnimResObj(param1, param2, NARC_INDEX_CONTEST__GRAPHIC__CONTEST_OBJ, 12, TRUE, 33011);
}
