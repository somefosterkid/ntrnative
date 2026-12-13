/* EggHatch_VBlankCallback: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c+hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "inlines.h"
#include "nitro/os/common/interrupt.h"
#include "palette.h"
#include "pokemon_sprite.h"
#include "sprite_system.h"
#include "vram_transfer.h"

#include "../notwin/sub_02086664.h"

void EggHatch_VBlankCallback(UnkStruct_EggHatch_VBlankCallback *param0) {
    PokemonSpriteManager_UpdateCharAndPltt(param0->unk_3C);
    VramTransfer_Process();
    SpriteSystem_TransferOam();
    PaletteData_CommitFadedBuffers(param0->unk_08);
    Bg_RunScheduledUpdates(param0->unk_04);
    OS_SetIrqCheckFlag(OS_IE_V_BLANK);
}
