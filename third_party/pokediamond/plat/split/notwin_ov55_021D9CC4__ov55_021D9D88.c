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

void ov55_021D7AA4(BgConfig *bgConfig);
void ov55_021D781C(BgConfig *bgConfig);
void ov55_021D74E0(UnkStruct_ov55_021D868C *param0);
void ov55_021D7EE4(UnkStruct_ov55_021D868C *param0);
void ov55_021D8044(UnkStruct_ov55_021D868C *param0);

int ov55_021D9CC4(UnkStruct_ov55_021D868C *param0, int param1);

int ov55_021D9D88(UnkStruct_ov55_021D868C *param0, int param1)
{
    int i;

    Bg_ClearTilemap(param0->bgConfig, 3);
    GfGfxLoader_LoadScrnData(89, 8, param0->bgConfig, 0, 0, 0, 0, 52);
    GfGfxLoader_LoadScrnData(89, 4, param0->bgConfig, 1, 0, 0, 0, 52);

    for (i = 0; i < 10; i++) {
        Sprite_SetDrawFlag(param0->sprites[i], FALSE);
    }

    param0->cursor = 0;
    param0->unk_3CB = 0;
    ov55_021D7EE4(param0);
    ov55_021D8044(param0);
    param0->state = 1;

    return param1;
}
