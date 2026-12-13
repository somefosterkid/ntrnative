/* LoadHeldMailSpriteData: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "battle/battle_system.h"
#include "constants/narc.h"
#include "geonet_locations.h"
#include "nnsys/g2d/g2d_Image.h"
#include "palette.h"
#include "sprite_system.h"

#include "../notwin/ov09_022169AC.h"

s32 sub_020724C4(void);
s32 sub_020724C8(void);
s32 sub_020724D0(void);

void LoadHeldMailSpriteData(UnkStruct_ov09_022169AC *arg0) {
    SpriteSystem *temp_r4;

    temp_r4 = BattleSystem_GetSpriteSystem(arg0->unk_00->unk_08);
    SpriteSystem_LoadPaletteBuffer(arg0->unk_1E8, PLTTBUF_SUB_OBJ, temp_r4, arg0->unk_1FB4, NARC_INDEX_GRAPHIC__PL_PLIST_GRA, sub_020724C8(), 0, 1, NNS_G2D_VRAM_TYPE_2DSUB, 0xB00A);
    SpriteSystem_LoadCellResObj(temp_r4, arg0->unk_1FB4, NARC_INDEX_GRAPHIC__PL_PLIST_GRA, (s32) GeonetLocations_GetLocationListCount(), 0, 0xB00A);
    SpriteSystem_LoadAnimResObj(temp_r4, arg0->unk_1FB4, NARC_INDEX_GRAPHIC__PL_PLIST_GRA, sub_020724D0(), 0, 0xB00A);
    SpriteSystem_LoadCharResObj(temp_r4, arg0->unk_1FB4, NARC_INDEX_GRAPHIC__PL_PLIST_GRA, sub_020724C4(), 0, NNS_G2D_VRAM_TYPE_2DSUB, 0xB016);
}
