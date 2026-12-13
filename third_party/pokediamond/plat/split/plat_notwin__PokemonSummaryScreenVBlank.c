/* PokemonSummaryScreenVBlank: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c+hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "inlines.h"
#include "nitro/os/common/interrupt.h"
#include "pokemon_sprite.h"
#include "sprite_system.h"
#include "vram_transfer.h"

#include "../notwin/sub_02079ECC.h"

void PokemonSummaryScreenVBlank(UnkStruct_PokemonSummaryScreenVBlank *param0) {
    Bg_RunScheduledUpdates(param0->unk_00);
    PokemonSpriteManager_UpdateCharAndPltt(param0->unk_2B8);
    VramTransfer_Process();
    SpriteSystem_TransferOam();
    OS_SetIrqCheckFlag(OS_IE_V_BLANK);
}
