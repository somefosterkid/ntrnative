/* EggHatch_CreateMonSprite: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c+hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "appearance.h"
#include "applications/easy_chat/defs.h"
#include "generated/pokemon_data_params.h"
#include "inlines.h"
#include "pokemon.h"
#include "pokemon_sprite.h"
#include "struct_defs/dp_sprite_anim_frame.h"
#include "struct_defs/pokemon.h"
#include "struct_defs/sprite_animation_frame.h"

#include "../notwin/sub_02086EE8.h"

int sub_02068E14(struct Pokemon *param0, int param1);

void sub_02069010(DPSpriteAnimFrame *frames, int species);

void EggHatch_CreateMonSprite(UnkStruct_EggHatch_CreateMonSprite *param0) {
    PokemonSpriteTemplate monSpriteTemplate;
    DPSpriteAnimFrame animFrames[MAX_ANIMATION_FRAMES];

    Pokemon *mon = param0->unk_00->unk_0C;
    int species = Pokemon_GetValue(mon, MON_DATA_SPECIES, NULL);
    int yOffset = sub_02068E14(mon, 2);

    BOOL isEgg = FALSE;
    Pokemon_SetValue(mon, MON_DATA_IS_EGG, &isEgg);

    Pokemon_BuildSpriteTemplate(&monSpriteTemplate, mon, 2);
    sub_02069010(&animFrames[0], (u16)species);

    param0->unk_68 = PokemonSpriteManager_CreateSprite(param0->unk_3C, &monSpriteTemplate, 0x80, 0x60 + yOffset, 0, 0, (SpriteAnimFrame *)&animFrames[0], NULL); // D/P frames are 2 bytes
}
