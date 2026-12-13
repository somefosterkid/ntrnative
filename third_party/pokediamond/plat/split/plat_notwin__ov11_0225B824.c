/* ov11_0225B824: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "battle/battle_system.h"
#include "nitro/mi/memory.h"
#include "palette.h"
#include "render_text.h"
#include "system.h"

#include "../notwin/ov11_0225B780.h"

void ov11_0225B824(s32 arg0, UnkStruct_ov11_0225B824 *arg1) {
    PaletteData *temp_r0;
    u8 *temp_r4;
    u8 temp_r6;
    u8 temp_r7;

    temp_r6 = RenderControlFlags_GetSpeedUpBattle();
    temp_r7 = RenderControlFlags_GetWaitBattle();
    RenderControlFlags_ZeroSpeedUpBattle();
    RenderControlFlags_ZeroWaitBattle();
    temp_r0 = BattleSystem_GetPaletteData(arg1->unk_00);
    if (PaletteData_GetSelectedBuffersMask(temp_r0) == 0) {
        temp_r4 = (u8 *)PaletteData_GetFadedBuffer(temp_r0, PLTTBUF_SUB_BG);
        if ((gSystem.touchHeld != 0) && ((temp_r6 == 1) || (temp_r7 == 1))) {
            if (memcmp(temp_r4 + 0x16, arg1->unk_5C + 0x16, 0xAU) == 0) {
                MIi_CpuCopy16(arg1->unk_60 + 0x16, temp_r4 + 0x16, 0xAU);
            }
        } else if (memcmp(temp_r4 + 0x16, arg1->unk_60 + 0x16, 0xAU) == 0) {
            MIi_CpuCopy16(arg1->unk_5C + 0x16, temp_r4 + 0x16, 0xAU);
        }
    }
}
