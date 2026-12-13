/* PokemonSummaryScreen_UpdateMoveCategoryIcon: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/narc.h"
#include "generated/move_attributes.h"
#include "generated/move_classes.h"
#include "move_table.h"
#include "sprite.h"
#include "sprite_system.h"
#include "type_icon.h"

#include "../notwin/sub_0207CB70.h"

void PokemonSummaryScreen_UpdateMoveCategoryIcon(UnkStruct_sub_0207CB70 *arg0, s32 arg1) {
    enum NarcID temp_r6;
    u32 temp_r4;

    temp_r4 = MoveTable_LoadParam(arg1, MOVEATTRIBUTE_CLASS);
    temp_r6 = CategoryIcon_GetNARC();
    SpriteSystem_ReplaceCharResObj(arg0->unk_400, arg0->unk_404, temp_r6, (s32) CategoryIcon_GetChar((enum MoveClass) temp_r4), 1, 0xA);
    Sprite_SetExplicitPalette2(arg0->unk_450, CategoryIcon_GetPltt((enum MoveClass) temp_r4) + 3);
}
