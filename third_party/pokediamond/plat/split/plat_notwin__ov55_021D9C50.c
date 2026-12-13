/* ov55_021D9C50: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/heap.h"
#include "generated/fade_types.h"
#include "nitro/gx/g3x.h"
#include "nnsys/g2d/g2d_Softsprite.h"
#include "pokemon_sprite.h"
#include "screen_fade.h"
#include "sound_playback.h"
#include "system.h"

#include "../notwin/ov55_021D95EC.h"

s32 G3X_ResetMtxStack_2(void);

s32 ov55_021D9C50(UnkStruct_ov55_021D9C50 *arg0, s32 arg1) {
    G3X_Reset();
    G3X_ResetMtxStack_2();
    NNS_G2dSetupSoftwareSpriteCamera();
    PokemonSpriteManager_DrawSprites(arg0->unk_DC);
    *(s32 *)0x04000540 = 0;
    if (IsScreenFadeDone() == 0) {
        return arg1;
    }
    if (3 & gSystem.pressedKeys) {
        Sound_PlayEffect(0x5DCU);
        StartScreenFade(FADE_BOTH_SCREENS, FADE_TYPE_BRIGHTNESS_OUT, FADE_TYPE_BRIGHTNESS_OUT, 0U, 6, 1, HEAP_ID_52);
        arg0->unk_3B0 = 0x16;
    }
    return arg1;
}
