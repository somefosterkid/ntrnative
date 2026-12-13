/* BattleSystem_EnterSubMenu: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "battle/battle_subscreen.h"
#include "font.h"
#include "game_overlay.h"

#include "../notwin/ov11_0222D5C0_1.h"

s32 ov11_02231338(void *, s32);
extern s32 SDK_OVERLAY_OVERLAY_08_ID;
extern s32 SDK_OVERLAY_OVERLAY_09_ID;

void BattleSystem_EnterSubMenu(UnkStruct_ov11_0222D7F8 *arg0) {
    BattleSubscreen_Free(arg0->unk_19C);
    BattleSubscreenBg_Free(arg0->unk_04);
    arg0->unk_23FB = (u8) (4 | arg0->unk_23FB);
    Font_Free(FONT_SUBSCREEN);
    ov11_02231338(arg0, 3);
    Overlay_UnloadByID((u32) &SDK_OVERLAY_OVERLAY_08_ID);
    Overlay_LoadByID((u32) &SDK_OVERLAY_OVERLAY_09_ID, OVERLAY_LOAD_ASYNC);
}
