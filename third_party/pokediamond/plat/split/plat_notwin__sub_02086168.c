/* sub_02086168: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c+hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "cutscenes/egg_hatch/graphics.h"
#include "generated/pokemon_data_params.h"
#include "inlines.h"
#include "overlay_manager.h"
#include "pokemon.h"
#include "pokemon_sprite.h"
#include "screen_fade.h"
#include "struct_defs/pokemon.h"

#include "../notwin/unk_02086084.h"

void *OverlayManager_GetData(ApplicationManager *appMan);

BOOL sub_02086FA8(UnkStruct_sub_02086168 *param0);

BOOL sub_02086168(ApplicationManager *appMan, int *state) {
    UnkStruct_sub_02086168 *data = OverlayManager_GetData(appMan);

    switch (*state) {
    case 0:
        if (IsScreenFadeDone() == TRUE) {
            (*state)++;
        }

        if (Pokemon_GetValue(data->unk_00->unk_0C, MON_DATA_SPECIES, NULL) == 0x1EA) {
            data->unk_58 = TRUE;
        } else {
            data->unk_58 = FALSE;
        }
        break;
    case 1:
        if (sub_02086FA8(data) == FALSE) {
            (*state)++;
        } else {
            PokemonSpriteManager_DrawSprites(data->unk_3C);
            EggHatchParticleSystem_Update();
        }
        break;
    default:
        if (IsScreenFadeDone() == TRUE) {
            return TRUE;
        }
        break;
    }

    return FALSE;
}
