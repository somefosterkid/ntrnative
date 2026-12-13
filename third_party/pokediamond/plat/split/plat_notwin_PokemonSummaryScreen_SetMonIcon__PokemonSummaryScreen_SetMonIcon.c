#include "pch/global_pch.h"
#define Pokemon_IconSpriteIndex sub_0206B6C8
#define SpeciesData_GetSpeciesValue GetMonBaseStat
/* PokemonSummaryScreen_SetMonIcon: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/pokemon_summary_screen/main.h"
#include "constants/narc.h"
#include "generated/species_data_params.h"
#include "pokemon.h"
#include "pokemon_icon.h"
#include "sprite.h"
#include "sprite_system.h"

#include "applications/pokemon_summary_screen/main.h"
#include "applications/pokemon_summary_screen/sprites.h"
#include "constants/narc.h"
#include "pokemon.h"
#include "pokemon_icon.h"
#include "sprite.h"
#include "sprite_system.h"

void PokemonSummaryScreen_SetMonIcon(PokemonSummaryScreen *summaryScreen)
{
    void *monData = PokemonSummaryScreen_MonData(summaryScreen);
    u32 iconIndex;

    if (summaryScreen->data->dataType == SUMMARY_DATA_BOX_MON) {
        iconIndex = BoxPokemon_IconSpriteIndex(monData);
    } else {
        iconIndex = Pokemon_IconSpriteIndex(monData);
    }

    SpriteSystem_ReplaceCharResObj(summaryScreen->spriteSys, summaryScreen->spriteMan, NARC_INDEX_POKETOOL__ICONGRA__PL_POKE_ICON, iconIndex, 0, 11);
    Sprite_SetExplicitPalette2(summaryScreen->sprites[SUMMARY_SPRITE_MON_ICON], PokeIconPaletteIndex(summaryScreen->monData.species, summaryScreen->monData.form, summaryScreen->monData.isEgg) + 7);
    Sprite_SetFlipMode(summaryScreen->sprites[SUMMARY_SPRITE_MON_ICON], (SpeciesData_GetSpeciesValue(summaryScreen->monData.species, SPECIES_DATA_FLIP_SPRITE) ^ 1));
}
