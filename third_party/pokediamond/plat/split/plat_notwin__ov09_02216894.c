/* LoadSummaryStatusesSpriteData: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/pokemon_summary_screen/main.h"
#include "battle/battle_system.h"
#include "constants/narc.h"
#include "nnsys/g2d/g2d_Image.h"
#include "palette.h"
#include "sprite_system.h"
#include "unk_02030CE8.h"

#include "../notwin/ov09_022167BC.h"

void LoadSummaryStatusesSpriteData(UnkStruct_ov09_02216894 *arg0) {
    SpriteSystem *temp_r4;

    temp_r4 = BattleSystem_GetSpriteSystem(arg0->unk_00->unk_08);
    SpriteSystem_LoadPaletteBuffer(arg0->unk_1E8, PLTTBUF_SUB_OBJ, temp_r4, arg0->unk_1FB4, NARC_INDEX_GRAPHIC__PL_PST_GRA, (s32) PokemonSummaryScreen_StatusIconPltt(), 0, 1, NNS_G2D_VRAM_TYPE_2DSUB, 0xB008);
    SpriteSystem_LoadCellResObj(temp_r4, arg0->unk_1FB4, NARC_INDEX_GRAPHIC__PL_PST_GRA, (s32) PokemonSummaryScreen_StatusIconCell(), 0, 0xB008);
    SpriteSystem_LoadAnimResObj(temp_r4, arg0->unk_1FB4, NARC_INDEX_GRAPHIC__PL_PST_GRA, (s32) PokemonSummaryScreen_StatusIconAnim(), 0, 0xB008);
    SpriteSystem_LoadCharResObj(temp_r4, arg0->unk_1FB4, NARC_INDEX_GRAPHIC__PL_PST_GRA, Email_SaveSize(), 0, NNS_G2D_VRAM_TYPE_2DSUB, 0xB00D);
}
