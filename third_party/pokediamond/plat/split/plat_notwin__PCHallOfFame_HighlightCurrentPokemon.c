/* PCHallOfFame_HighlightCurrentPokemon: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand (Platinum body, D/P cry call)), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/pc_hall_of_fame/manager.h"
#include "bg_window.h"
#include "constants/pokemon.h"
#include "message.h"
#include "nitro/gx/g2_oam.h"
#include "sound_chatot.h"
#include "sprite.h"
#include "sprite_util.h"
#include "string_gf.h"
#include "string_template.h"
#include "struct_defs/pc_hall_of_fame_screen_def.h"
#include "struct_defs/pokemon.h"

#include "../notwin/ov70_021D7A20.h"

u32 sub_02005578(u16 species);
void PCHallOfFame_PrintCurrentTextState(PCHallOfFameApp *pcHallOfFameApp);

BOOL PCHallOfFame_HighlightCurrentPokemon(PCHallOfFameApp *pcHallOfFameApp, int *state)
{
    const PCHallOfFameScreen *pcHallOfFameScreen;
    int i;

    pcHallOfFameScreen = pcHallOfFameApp->pcHallOfFameScreen;

    for (i = 0; i < pcHallOfFameScreen->pokemonCount; i++) {
        if (i == pcHallOfFameScreen->pokemonIndex) {
            Sprite_SetExplicitOAMMode(pcHallOfFameApp->sprites[i], GX_OAM_MODE_NORMAL);
            Sprite_SetPriority(pcHallOfFameApp->sprites[i], 0);
            Sound_SetUsingDefaultChatotCry(TRUE);
            sub_02005578(pcHallOfFameScreen->pokemon[i].species);
        } else {
            Sprite_SetExplicitOAMMode(pcHallOfFameApp->sprites[i], GX_OAM_MODE_XLU);
            Sprite_SetPriority(pcHallOfFameApp->sprites[i], i + 1);
        }
    }

    PCHallOfFame_PrintCurrentTextState(pcHallOfFameApp);

    return TRUE;
}
