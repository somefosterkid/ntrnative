/* BattleSubscreen_OpenPalParkMenu: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/ov11_0225902C.h"

s32 BattleSubscreen_SlideInPanel(void *, u8);
s32 BattleSubscreen_DrawPalParkMenu(void);

void BattleSubscreen_OpenPalParkMenu(UnkStruct_ov11_02259540 *arg0) {
    u8 temp_r4;

    temp_r4 = arg0->unk_18;
    BattleSubscreen_DrawPalParkMenu();
    BattleSubscreen_SlideInPanel(arg0, temp_r4);
}
