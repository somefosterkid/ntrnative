/* ov55_021D77D0: no Platinum/HGSS twin; hand-decompiled (k2e) */
#include "pch/global_pch.h"
#include <nitro.h>

#include "bg_window.h"
#include "pokemon_sprite.h"
#include "render_oam.h"
#include "vram_transfer.h"

#include "../notwin/ov55_021D868C.h"

void ov55_021D77D0(void *data)
{
    UnkStruct_ov55_021D868C *param0 = data;

    if (param0->monSprite != NULL) {
        PokemonSpriteManager_UpdateCharAndPltt(param0->monSpriteMan);
    }

    Bg_RunScheduledUpdates(param0->bgConfig);
    VramTransfer_Process();
    RenderOam_Transfer();
    OS_SetIrqCheckFlag(OS_IE_V_BLANK);
}
