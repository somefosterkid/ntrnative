/* ov62_022301AC: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "appearance.h"
#include "generated/pokemon_data_params.h"
#include "pokemon.h"
#include "pokemon_sprite.h"
#include "struct_defs/sprite_animation_frame.h"

#include "../notwin/ov62_022301AC.h"

int sub_02068E14(struct Pokemon *param0, int param1);

s32 sub_02069010(SpriteAnimFrame *, u16);

void ov62_022301AC(UnkStruct_ov62_022301AC *arg0) {
    PokemonSpriteTemplate sp24;
    SpriteAnimFrame sp10[5];
    enum TrainerAppearance temp_r0;
    u32 temp_r4;

    Pokemon_BuildSpriteTemplate(&sp24, arg0->unk_428, 2U);
    temp_r4 = Pokemon_GetValue(arg0->unk_428, MON_DATA_SPECIES, NULL);
    temp_r0 = sub_02068E14((uintptr_t)arg0->unk_428, 2);
    arg0->unk_1AC = temp_r0;
    sub_02069010(sp10, (u16) temp_r4);
    arg0->unk_1A8 = PokemonSpriteManager_CreateSprite(arg0->unk_1A4, &sp24, 0xC0, temp_r0 + 0x30, -0x280, 0, sp10, NULL);
}
