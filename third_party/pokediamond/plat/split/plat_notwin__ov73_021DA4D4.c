/* ov73_021DA4D4: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "render_window.h"
#include "string_gf.h"
#include "text.h"

#include "../notwin/ov73_021DA4D4.h"

void ov73_021DA4D4(UnkStruct_ov73_021DA4D4 *arg0) {
    Bg_ClearTilemap(arg0->unk_04, 2U);
    Window_FillTilemap(arg0->unk_0C, 0xFU);
    Text_AddPrinterWithParamsAndColor(arg0->unk_0C, 0U, arg0->unk_1C->unk_34, 0x38U, 0U, 0U, 0x1020FU, NULL);
    Window_DrawStandardFrame(arg0->unk_0C, 0U, 0x1FU, 1U);
    Window_FillTilemap(arg0->unk_10, 0xFU);
    Text_AddPrinterWithParamsAndColor(arg0->unk_10, 0U, arg0->unk_1C->unk_64, 0U, 0U, 0U, 0x1020FU, NULL);
    Window_DrawStandardFrame(arg0->unk_10, 0U, 0x1FU, 1U);
    Window_CopyToVRAM(arg0->unk_0C);
    Window_CopyToVRAM(arg0->unk_10);
}
