/* BattleSystem_ExitSubMenu: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/heap.h"
#include "font.h"
#include "game_overlay.h"
#include "nitro/mi/memory.h"
#include "overlay005/map_prop.h"
#include "sprite_util.h"

#include "../notwin/ov11_0222D88C.h"

s32 BattleSys_SetRenderControlFlags(void *);
s32 ov11_02231338(void *, s32);
extern s32 SDK_OVERLAY_OVERLAY_08_ID;
extern s32 SDK_OVERLAY_OVERLAY_09_ID;
void GfGfx_EngineBTogglePlanes(u8 layerMask, u8 enable);
BOOL HandleLoadOverlay(const FSOverlayID overlayID, enum OverlayLoadType loadType);
void UnloadOverlayByID(const FSOverlayID overlayID);
void sub_02002840(u16 tile);
u32 sub_02022300(void);
u16 CommSys_CurNetId(void);

void BattleSystem_ExitSubMenu(UnkStruct_ov11_0222D88C *arg0) {
    u32 temp_r5;

    UnloadOverlayByID((u32) &SDK_OVERLAY_OVERLAY_09_ID);
    HandleLoadOverlay((u32) &SDK_OVERLAY_OVERLAY_08_ID, OVERLAY_LOAD_ASYNC);
    ov11_02231338(arg0, 0);
    temp_r5 = sub_02022300();
    MIi_CpuClear16(0U, GetHardwareSubBgPaletteAddress(), temp_r5);
    arg0->unk_19C = BattleSubscreen_New(arg0, BattleSystem_GetTrainerGender(arg0, CommSys_CurNetId()));
    Font_InitManager(FONT_SUBSCREEN, HEAP_ID_5);
    arg0->unk_23FB = (u8) (2 | arg0->unk_23FB);
    BattleSubscreenBg_Init(arg0->unk_04);
    GfGfx_EngineBTogglePlanes(0x10U, 1U);
    BattleSubscreen_LoadGraphics(arg0->unk_19C);
    BattleSubscreen_SetupBackground(arg0->unk_19C, 0, 1, 0);
    BattleSubscreen_LoadSprites(arg0->unk_19C);
    sub_02002840(1U);
    BattleSys_SetRenderControlFlags(arg0);
    SetSubScreenViewRect((G2dRenderer *) SpriteSystem_GetRenderer(arg0->unk_90), 0, 0x110000);
}
