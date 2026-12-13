#include "pch/global_pch.h"
#define Sprite_SetAnim sub_02020130
/* PokemonSummaryScreen_UpdateMiscMonDataSprites: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/pokemon_summary_screen/main.h"
#include "constants/pokemon.h"
#include "sprite.h"
#include "sprite_system.h"

#include "applications/pokemon_summary_screen/main.h"
#include "applications/pokemon_summary_screen/sprites.h"
#include "constants/pokemon.h"
#include "sprite.h"

void PokemonSummaryScreen_UpdateMiscMonDataSprites(PokemonSummaryScreen *summaryScreen)
{
    for (u32 marking = 0; marking < MAX_POKEMON_MARKINGS; marking++) {
        if (summaryScreen->monData.markings & (1 << marking)) {
            Sprite_SetAnim(summaryScreen->sprites[SUMMARY_MARKING_SPRITES_START + marking], TRUE);
        } else {
            Sprite_SetAnim(summaryScreen->sprites[SUMMARY_MARKING_SPRITES_START + marking], FALSE);
        }
    }

    if (summaryScreen->monData.isShiny == TRUE && summaryScreen->monData.isEgg == FALSE) {
        Sprite_SetDrawFlag2(summaryScreen->sprites[SUMMARY_SPRITE_SHINY_ICON], TRUE);
    } else {
        Sprite_SetDrawFlag2(summaryScreen->sprites[SUMMARY_SPRITE_SHINY_ICON], FALSE);
    }

    if (summaryScreen->monData.pokerus == SUMMARY_POKERUS_CURED) {
        Sprite_SetDrawFlag2(summaryScreen->sprites[SUMMARY_SPRITE_POKERUS_CURED_ICON], TRUE);
    } else {
        Sprite_SetDrawFlag2(summaryScreen->sprites[SUMMARY_SPRITE_POKERUS_CURED_ICON], FALSE);
    }
}
