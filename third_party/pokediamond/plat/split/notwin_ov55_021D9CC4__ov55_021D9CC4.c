/* ov55_021D9CC4: no Platinum/HGSS twin; hand-decompiled (k2e) */
#include "pch/global_pch.h"
#include <nitro.h>
#include <nnsys.h>

#include "bg_window.h"
#include "gx_layers.h"
#include "pokemon_sprite.h"
#include "screen_fade.h"
#include "sprite.h"

#include "../notwin/ov55_021D868C.h"
#include "dpcall/GfGfxLoader_LoadScrnData.h"

void G3X_ResetMtxStack_2(void);
void ov55_021D7AA4(BgConfig *bgConfig);
void ov55_021D781C(BgConfig *bgConfig);
void ov55_021D74E0(UnkStruct_ov55_021D868C *param0);
void ov55_021D7EE4(UnkStruct_ov55_021D868C *param0);
void ov55_021D8044(UnkStruct_ov55_021D868C *param0);

int ov55_021D9CC4(UnkStruct_ov55_021D868C *param0, int param1)
{
    G3X_Reset();
    G3X_ResetMtxStack_2();
    NNS_G2dSetupSoftwareSpriteCamera();
    PokemonSpriteManager_DrawSprites(param0->monSpriteMan);
    G3_SwapBuffers(GX_SORTMODE_AUTO, GX_BUFFERMODE_Z);

    if (!IsScreenFadeDone()) {
        return param1;
    }

    if (param0->monSprite != NULL) {
        PokemonSprite_Delete(param0->monSprite);
        PokemonSpriteManager_Free(param0->monSpriteMan);
        param0->monSprite = NULL;
    }

    ov55_021D7AA4(param0->bgConfig);
    param0->bgConfig = BgConfig_New(52);
    ov55_021D781C(param0->bgConfig);
    ov55_021D74E0(param0);

    Graphics_LoadTilesToBgLayer(89, 10, param0->bgConfig, 4, 0, 0, 0, 52);
    GfGfxLoader_LoadScrnData(89, 11, param0->bgConfig, 4, 0, 0, 0, 52);
    StartScreenFade(0, 1, 1, 0, 3, 1, 52);
    param0->state = 2;

    return param1;
}
