#include "global.h"

#include "bg_window.h"
#include "overlay_102_app_021eb1e0.h"

void ov102_021EB570(Ov102App_021EB1E0 *param_1, s8 param_2, s8 param_3);

void ov102_021EB570(Ov102App_021EB1E0 *param_1, s8 param_2, s8 param_3) {
    NNSG2dScreenData *scrn;
    scrn = param_1->unk_60;
    CopyToBgTilemapRect(param_1->unk_10, 3, (u8)((param_2 * 0x11) + 2), 0, 0xb, 6, scrn->rawData, 0, (u8)(param_3 * 6), (u8)(scrn->screenWidth >> 3), (u8)(scrn->screenHeight >> 3));
}
