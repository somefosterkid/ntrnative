/* PCHallOfFame_DrawAllPokemon: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand (Platinum body, D/P cry call)), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/pc_hall_of_fame/manager.h"
#include "bg_window.h"
#include "character_sprite.h"
#include "constants/pokemon.h"
#include "generated/pokemon_data_params.h"
#include "graphics.h"
#include "message.h"
#include "nitro/gx/g2_oam.h"
#include "nitro/gx/gx_load.h"
#include "nitro/os/ARM9/cache.h"
#include "pokemon.h"
#include "pokemon_sprite.h"
#include "sound_chatot.h"
#include "sprite.h"
#include "sprite_util.h"
#include "string_gf.h"
#include "string_template.h"
#include "struct_defs/pc_hall_of_fame_screen_def.h"
#include "struct_defs/pokemon.h"

#include "../notwin/ov70_021D7FF8.h"

u32 sub_02005578(u16 species);
extern const TileRegion PCHallOfFame_TileRegion;

void PCHallOfFame_DrawAllPokemon(PCHallOfFameApp *pcHallOfFameApp)
{
    PokemonSpriteTemplate spriteTemplate;
    const PCHallOfFameScreen *pcHallOfFameScreen;
    int i;

    pcHallOfFameScreen = pcHallOfFameApp->pcHallOfFameScreen;

    for (i = 0; i < pcHallOfFameScreen->pokemonCount; i++) {
        Pokemon_InitWith(pcHallOfFameApp->mon, pcHallOfFameScreen->pokemon[i].species, pcHallOfFameScreen->pokemon[i].level, INIT_IVS_RANDOM, TRUE, pcHallOfFameScreen->pokemon[i].personality, OTID_SET, pcHallOfFameScreen->pokemon[i].OTID);
        Pokemon_SetValue(pcHallOfFameApp->mon, MON_DATA_FORM, (void *)(&(pcHallOfFameScreen->pokemon[i].form)));
        Pokemon_BuildSpriteTemplate(&spriteTemplate, pcHallOfFameApp->mon, FACE_FRONT);
        CharacterSprite_LoadPokemonSpriteRegion(spriteTemplate.narcID, spriteTemplate.character, 61, &PCHallOfFame_TileRegion, pcHallOfFameApp->unk_200, pcHallOfFameScreen->pokemon[i].personality, FALSE, FACE_FRONT, pcHallOfFameScreen->pokemon[i].species);

        DC_FlushRange(pcHallOfFameApp->unk_200, sizeof(pcHallOfFameApp->unk_200));
        GX_LoadOBJ(pcHallOfFameApp->unk_200, 3200 * i, 3200);

        Graphics_LoadPalette(spriteTemplate.narcID, spriteTemplate.palette, PAL_LOAD_MAIN_OBJ, i * 0x20, 0x20, 61);

        if (i == pcHallOfFameScreen->pokemonIndex) {
            Sound_SetUsingDefaultChatotCry(TRUE);
            sub_02005578(pcHallOfFameScreen->pokemon[i].species);
            Sprite_SetExplicitOAMMode(pcHallOfFameApp->sprites[i], GX_OAM_MODE_NORMAL);
        } else {
            Sprite_SetExplicitOAMMode(pcHallOfFameApp->sprites[i], GX_OAM_MODE_XLU);
        }

        Sprite_SetDrawFlag(pcHallOfFameApp->sprites[i], TRUE);
    }

    for (; i < MAX_PARTY_SIZE; i++) {
        Sprite_SetDrawFlag(pcHallOfFameApp->sprites[i], FALSE);
    }
}
