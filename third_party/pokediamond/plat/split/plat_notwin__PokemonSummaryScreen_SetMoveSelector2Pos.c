/* PokemonSummaryScreen_SetMoveSelector2Pos: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c+hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "inlines.h"
#include "sprite.h"
#include "sprite_system.h"

#include "../notwin/sub_0207CBE8.h"

void PokemonSummaryScreen_SetMoveSelector2Pos(UnkStruct_PokemonSummaryScreen_SetMoveSelector2Pos *param0) {
    s16 x, y;

    Sprite_GetPositionXY(param0->unk_42C, &x, &y);
    Sprite_SetPositionXY(param0->unk_430, x, y);
    Sprite_SetDrawFlag(param0->unk_430, 1);
}
