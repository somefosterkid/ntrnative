/* PokemonSummaryScreen_LoadMonSprite: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/pokemon_summary_screen/main.h"
#include "constants/heap.h"
#include "generated/pokemon_sprite_attributes.h"
#include "generated/species_data_params.h"
#include "pokemon.h"
#include "pokemon_sprite.h"
#include "struct_defs/pokemon.h"
#include "struct_defs/sprite_animation_frame.h"

s32 sub_02068B70(PokemonSpriteTemplate *, Pokemon *, s32);
s32 sub_02069010(SpriteAnimFrame *, u16);

void PokemonSummaryScreen_LoadMonSprite(PokemonSummaryScreen *arg0) {
    PokemonSpriteTemplate sp10;
    Pokemon *temp_r1;

    arg0->monSprite.spriteManager = PokemonSpriteManager_New(HEAP_ID_19);
    temp_r1 = PokemonSummaryScreen_MonData(arg0);
    if (arg0->data->dataType == 2) {
        sub_02068B70(&sp10, temp_r1, 2);
    } else {
        Pokemon_BuildSpriteTemplate(&sp10, temp_r1, 2U);
    }
    sub_02069010(arg0->monSprite.frames, arg0->monData.species);
    arg0->monSprite.flip = SpeciesData_GetSpeciesValue((s32) arg0->monData.species, SPECIES_DATA_FLIP_SPRITE) ^ 1;
    arg0->monSprite.sprite = PokemonSpriteManager_CreateSprite((PokemonSpriteManager *) arg0->monSprite.spriteManager, &sp10, 0x34, 0x68, 0, 0, arg0->monSprite.frames, NULL);
    PokemonSprite_SetAttribute(arg0->monSprite.sprite, MON_SPRITE_FLIP_H, arg0->monSprite.flip);
}
