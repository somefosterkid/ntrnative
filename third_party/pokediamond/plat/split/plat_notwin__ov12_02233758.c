/* ov12_02233758: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "generated/pokemon_data_params.h"
#include "battle_anim/is_form_symmetrical.h"
#include "constants/contests.h"
#include "constants/heap.h"
#include "generated/pokemon_sprite_attributes.h"
#include "global/assert.h"
#include "heap.h"
#include "nitro/mi/memory.h"
#include "overlay017/struct_ov17_0223F88C.h"
#include "pokemon.h"
#include "pokemon_sprite.h"
#include "unk_02094EDC.h"

void ov12_02233758(UnkStruct_ov17_0223F88C *param0)
{
    for (int i = 0; i < CONTEST_NUM_PARTICIPANTS; i++) {
        GF_ASSERT(param0->pokemonSpriteDataArray[i].tiles == NULL);

        param0->pokemonSpriteDataArray[i].tiles = Heap_Alloc(HEAP_ID_21, (32 * 10 * 10));
        param0->unk_08[i] = sub_02095484(param0->unk_04, i, param0->unk_00->contestMons[i], 0, &param0->pokemonSpriteDataArray[i], HEAP_ID_21, (256 - 40) - 32 * i, (104 + 8) - 32 * i, -0x200);

        PokemonSprite_SetAttribute(param0->unk_08[i], MON_SPRITE_HIDE, 1);
        PokemonSprite_SetAttribute(param0->unk_08[i], MON_SPRITE_HIDE_2, 1);

        if (IsFormSymmetrical(Pokemon_GetValue(param0->unk_00->contestMons[i], MON_DATA_SPECIES, NULL)) == TRUE) {
            PokemonSprite_SetAttribute(param0->unk_08[i], MON_SPRITE_FLIP_H, 1);
        }
    }

    GF_ASSERT(param0->pokemonSpriteData.tiles == NULL);

    param0->pokemonSpriteData.tiles = Heap_Alloc(HEAP_ID_21, (32 * 10 * 10));
    param0->pokemonSpriteData.palette = param0->pokemonSpriteDataArray[0].palette;
    param0->pokemonSpriteData.narcID = param0->pokemonSpriteDataArray[0].narcID;

    MI_CpuClear32(param0->pokemonSpriteData.tiles, (32 * 10 * 10));
}
