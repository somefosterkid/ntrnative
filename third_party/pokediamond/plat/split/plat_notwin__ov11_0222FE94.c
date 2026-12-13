/* BattleSys_SetRenderControlFlags: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "render_text.h"

#include "../notwin/ov11_0222FE94.h"

void BattleSys_SetRenderControlFlags(UnkStruct_ov11_0222FE94 *arg0) {
    if (0x404 & arg0->unk_2C) {
        RenderControlFlags_SetAutoScrollFlags(1);
        return;
    }
    RenderControlFlags_SetAutoScrollFlags(3);
    RenderControlFlags_SetCanABSpeedUpPrint(1);
    RenderControlFlags_SetSpeedUpOnTouch(1);
}
