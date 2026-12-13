/* BattleMain_VBlankCallback: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "gx_layers.h"
#include "math_util.h"
#include "nitro/gx/g2.h"
#include "nitro/gx/gx_vramcnt.h"
#include "nitro/os/common/interrupt.h"
#include "palette.h"
#include "pokemon_sprite.h"
#include "sprite_system.h"
#include "struct_defs/battle_system.h"
#include "vram_transfer.h"

void BattleMain_VBlankCallback(void *inBattleSys)
{
    BattleSystem *battleSys = inBattleSys;

    LCRNG_Next();

    if (battleSys->pendingBlendReset) {
        battleSys->pendingBlendReset = 0;
        G2_BlendNone();
        G2S_BlendNone();
    }

    if (battleSys->pendingBattleVRAMSetup) {
        battleSys->pendingBattleVRAMSetup = 0;

        GXBanks banks = {
            GX_VRAM_BG_128_A,
            GX_VRAM_BGEXTPLTT_NONE,
            GX_VRAM_SUB_BG_32_H,
            GX_VRAM_SUB_BGEXTPLTT_NONE,
            GX_VRAM_OBJ_64_E,
            GX_VRAM_OBJEXTPLTT_NONE,
            GX_VRAM_SUB_OBJ_16_I,
            GX_VRAM_SUB_OBJEXTPLTT_NONE,
            GX_VRAM_TEX_01_BC,
            GX_VRAM_TEXPLTT_01_FG
        };

        GXLayers_SetBanks(&banks);
    }

    if (battleSys->pendingSubMenuVRAMSetup) {
        battleSys->pendingSubMenuVRAMSetup = 0;

        GXBanks banks = {
            GX_VRAM_BG_128_A,
            GX_VRAM_BGEXTPLTT_NONE,
            GX_VRAM_SUB_BG_128_C,
            GX_VRAM_SUB_BGEXTPLTT_NONE,
            GX_VRAM_OBJ_64_E,
            GX_VRAM_OBJEXTPLTT_NONE,
            GX_VRAM_SUB_OBJ_16_I,
            GX_VRAM_SUB_OBJEXTPLTT_NONE,
            GX_VRAM_TEX_0_B,
            GX_VRAM_TEXPLTT_01_FG
        };

        GXLayers_SetBanks(&banks);
    }

    PokemonSpriteManager_UpdateCharAndPltt(battleSys->monSpriteMan);
    VramTransfer_Process();
    SpriteSystem_TransferOam();
    PaletteData_CommitFadedBuffers(battleSys->paletteData);
    Bg_RunScheduledUpdates(battleSys->bgConfig);

    OS_SetIrqCheckFlag(OS_IE_V_BLANK);
}
