/* UpdateBattleMoveAttributes: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c+hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "inlines.h"
#include "sprite.h"
#include "sprite_system.h"

#include "../notwin/sub_0207B960.h"

void PokemonSummaryScreen_ClearBattleAttributeWindows(UnkStruct_UpdateBattleMoveAttributes *);
void PokemonSummaryScreen_PrintBattleMoveAttributes(UnkStruct_UpdateBattleMoveAttributes *, s32);
void PokemonSummaryScreen_UpdateMoveCategoryIcon(UnkStruct_UpdateBattleMoveAttributes *, s32);

void UpdateBattleMoveAttributes(UnkStruct_UpdateBattleMoveAttributes *param0, s32 param1) {
    if (param1 == -1) {
        PokemonSummaryScreen_ClearBattleAttributeWindows(param0);
        Sprite_SetDrawFlag2(param0->unk_450, 0);
        return;
    }
    PokemonSummaryScreen_PrintBattleMoveAttributes(param0, param1);
    PokemonSummaryScreen_UpdateMoveCategoryIcon(param0, param1);
    Sprite_SetDrawFlag2(param0->unk_450, 1);
}
