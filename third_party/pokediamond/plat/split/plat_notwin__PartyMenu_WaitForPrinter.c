/* PartyMenu_WaitForPrinter: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c+hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "inlines.h"
#include "nitro/pad/common/pad.h"
#include "render_window.h"
#include "sprite.h"
#include "sprite_system.h"
#include "system.h"

#include "../notwin/sub_02073EEC.h"

BOOL sub_0201BD70(u8);
void PartyMenu_PrintShortMessage(UnkStruct_PartyMenu_WaitForPrinter *, s32, s32);

s32 PartyMenu_WaitForPrinter(UnkStruct_PartyMenu_WaitForPrinter *param0) {
    if (sub_0201BD70(param0->unk_B24) == 0 && (gSystem.pressedKeys & (PAD_BUTTON_A | PAD_BUTTON_B))) {
        Window_EraseMessageBox(&param0->window, 1);
        PartyMenu_PrintShortMessage(param0, 0x1D, 1);
        Sprite_SetExplicitPalette2(param0->unk_5C8, 0);
        return 1;
    }
    return 0xF;
}
