#include "global.h"
struct PokemonSummary;

#include "sprite.h"
#include "sprite_system.h"
#include "pokemon_summary_app.h"
#include "pokemon_summary_args.h"

extern u8 _021105B0[6][2];

void sub_0208B400(struct PokemonSummary *arg0);

void sub_0208B400(PokemonSummary *arg0) {
    PokemonSummaryArgs *temp_r1;
    unsigned char new_var;
    temp_r1 = arg0->args;
    if (temp_r1->unk11 != 2) {
        new_var = _021105B0[temp_r1->partySlot][0];
        Sprite_SetPositionXY(arg0->sprites[9], (s16)new_var, (s16)(_021105B0[temp_r1->partySlot][1]));
        Sprite_SetAnimCtrlSeq(arg0->sprites[9], 2);
        return;
    }
    Sprite_SetDrawFlag(arg0->sprites[9], 0);
}
