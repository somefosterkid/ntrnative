/* BattleSubscreen_DrawPalParkMenu: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "battle/battle_system.h"
#include "bg_window.h"
#include "struct_decls/font_oam.h"
#include "unk_02012744.h"

#include "../notwin/ov11_0225902C.h"

s32 BattleSubscreen_DrawActionMenu(void);

void BattleSubscreen_DrawPalParkMenu(UnkStruct_ov11_02259554 *arg0) {
    BgConfig *temp_r0;

    BattleSubscreen_DrawActionMenu();
    temp_r0 = BattleSystem_GetBgConfig(arg0->unk_00);
    Bg_FillTilemapRect(temp_r0, 4U, 0x2FFU, 0U, 0x10U, 0xAU, 8U, 0x11U);
    Bg_FillTilemapRect(temp_r0, 4U, 0x2FFU, 0x16U, 0x10U, 0xAU, 8U, 0x11U);
    Bg_ScheduleTilemapTransfer(temp_r0, 5U);
    sub_020129D0(arg0->unk_4E0, 0);
    sub_020129D0(arg0->unk_4F4, 0);
}
