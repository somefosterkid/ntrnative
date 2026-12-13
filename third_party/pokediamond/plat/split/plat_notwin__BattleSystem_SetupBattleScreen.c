/* BattleSystem_SetupBattleScreen: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "battle/battle_system.h"
#include "bg_window.h"
#include "graphics.h"
#include "gx_layers.h"
#include "nitro/gx/g2.h"
#include "nitro/gx/gx.h"
#include "nitro/gx/gx_bgcnt.h"
#include "nitro/rtc/common/type.h"
#include "palette.h"
#include "render_window.h"
#include "struct_defs/battle_system.h"
#include "system.h"

#include "../notwin/ov11_0222D980.h"
#include "dpcall/GfGfxLoader_LoadScrnData.h"

extern const UnkStruct_BgTemplates3 ov11_0225DAE0;
void BattleMain_VBlankCallback(void *data);
void BattleSys_SetRenderControlFlags(BattleSystem *battleSys);

void BattleSystem_SetupBattleScreen(BattleSystem *battleSys)
{
    UnkStruct_BgTemplates3 bgTemplates;
    int frame;

    battleSys->pendingBlendReset = 1;
    bgTemplates = ov11_0225DAE0;

    Bg_InitFromTemplate(battleSys->bgConfig, 1, &bgTemplates.t[0], 0);
    Bg_ClearTilemap(battleSys->bgConfig, 1);
    Bg_InitFromTemplate(battleSys->bgConfig, 2, &bgTemplates.t[1], 0);
    Bg_ClearTilemap(battleSys->bgConfig, 2);
    Bg_InitFromTemplate(battleSys->bgConfig, 3, &bgTemplates.t[2], 0);
    Bg_ClearTilemap(battleSys->bgConfig, 3);

    G2_SetBG0Priority(1);
    GXLayers_EngineAToggleLayers(1, 1);

    frame = BattleSystem_GetOptionsFrame(battleSys);

    ReplaceTransparentTiles(battleSys->bgConfig, 1, 1, 10, frame, 5);
    Graphics_LoadTilesToBgLayer(7, 3 + battleSys->background, battleSys->bgConfig, 3, 0, 0, 1, 5);
    PaletteData_LoadBufferFromFileStart(battleSys->paletteData, 7, 0x9E + battleSys->background * 3 + BattleSystem_GetBackgroundTimeOffset(battleSys), 5, 0, 0, 0);
    PaletteData_LoadBufferFromFileStart(battleSys->paletteData, 0x26, GetMessageBoxPaletteNARCMember(frame), 5, 0, 0x20, 0xA0);
    PaletteData_LoadBufferFromFileStart(battleSys->paletteData, 0xE, 7, 5, 0, 0x20, 0xB0);
    GfGfxLoader_LoadScrnData(7, 2, battleSys->bgConfig, 3, 0, 0, 1, 5);

    GX_SetVisibleWnd(0);
    GXS_SetVisibleWnd(0);
    G2_SetWnd0InsidePlane(0, 0);
    G2_SetWndOutsidePlane(0, 0);

    GXLayers_TurnBothDispOn();
    GXLayers_EngineAToggleLayers(0x10, 1);
    GXLayers_EngineBToggleLayers(0x10, 1);
    SetVBlankCallback(BattleMain_VBlankCallback, battleSys);

    battleSys->pendingBattleVRAMSetup = 1;

    Window_Add(battleSys->bgConfig, battleSys->windows, 1, 2, 0x13, 0x1B, 4, 0xB, 0x1F);
    Window_FillTilemap(battleSys->windows, 0xFF);
    Window_DrawMessageBoxWithScrollCursor(battleSys->windows, 0, 1, 10);

    BattleSys_SetRenderControlFlags(battleSys);
}
