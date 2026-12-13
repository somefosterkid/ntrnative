/* TradeSequence_GetReceivingForm: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "../notwin/ov84_021D82B8.h"
#include "../notwin/ov84_end_credits.h"
#include "cutscenes/end_credits/defs.h"
#include "nitro/hw/ARM9/ioreg_G2S.h"

void ov84_021D87B0(struct EndCreditsStringsManager *arg0, s32 arg1);

BOOL TradeSequence_GetReceivingForm(UnkStruct_ov84_021D847C *fade) {
    DpEndCreditsApp *app = fade->unk_00;
    s32 level;

    switch (fade->unk_04) {
    case 0:
        ov84_021D87B0(app->stringsBottom, 0);
        fade->unk_04++;
        break;
    case 1:
        fade->unk_08 += fade->unk_0C;
        level = fade->unk_08 >> 12;
        if (level >= 16) {
            level = 16;
        }
        *(vu16 *)REG_DB_BLDALPHA_ADDR = level | ((16 - level) << 8);
        if (level == 16) {
            fade->unk_04++;
        }
        break;
    default:
        return TRUE;
    }
    return FALSE;
}
