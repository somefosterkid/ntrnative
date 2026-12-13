/* TradeSendPhase_CreatePokemonSprite: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "../notwin/ov81_022393A4.h"
#include "cutscenes/trade_sequence/main.h"
#include "pokemon_sprite.h"
#include "struct_defs/daycare.h"
#include "struct_defs/sprite_animation_frame.h"

void sub_02068B70(PokemonSpriteTemplate *tmpl, BoxPokemon *boxMon, u8 face);
void sub_02069010(SpriteAnimFrame *frames, int species);
u8 sub_02068E1C(BoxPokemon *boxMon, u32 face);
const BoxPokemon *ov81_02238818(TradeSequenceData *sequenceData);
u16 ov81_02238830(TradeSequenceData *sequenceData);

PokemonSprite *TradeSendPhase_CreatePokemonSprite(TradeSendPhase *tsPhase)
{
    PokemonSpriteTemplate template;
    BoxPokemon *boxMon;
    int y;

    boxMon = (BoxPokemon *)ov81_02238818(tsPhase->sequenceData);

    sub_02068B70(&template, boxMon, 2);
    sub_02069010(tsPhase->animFrames, ov81_02238830(tsPhase->sequenceData));

    y = (100 - 20) + sub_02068E1C(boxMon, 2);

    return PokemonSpriteManager_CreateSprite(tsPhase->spriteManager, &template, 128, y, 0, 0, tsPhase->animFrames, NULL);
}
