/* Shop_ShowConfirmPurchase: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "field_message.h"
#include "menu.h"

#include "../notwin/ov06_0223D9E8.h"

extern WindowTemplate ov06_0224F348;

s32 Shop_ShowConfirmPurchase(UnkStruct_ov06_0223E5E4 *arg0) {
    if (FieldMessage_FinishedPrinting(arg0->unk_23C) == 0) {
        return 7;
    }
    arg0->unk_80 = Menu_MakeYesNoChoice(arg0->unk_00, &ov06_0224F348, 0x1FU, 0xBU, 0xBU);
    return 8;
}
