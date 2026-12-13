/* ov55_021DA0A4: no Platinum/HGSS twin; hand-decompiled (k2e) */
#include "pch/global_pch.h"
#include <nitro.h>

#include "bg_window.h"
#include "message.h"
#include "game_options.h"
#include "render_window.h"
#include "savedata.h"
#include "string_gf.h"
#include "string_template.h"
#include "text.h"

#include "../notwin/ov55_021D868C.h"

void ov55_021DA0A4(UnkStruct_ov55_021D868C *param0, int msgId)
{
    int textSpeed = Options_TextFrameDelay(SaveData_GetOptions(param0->saveData));

    if (Window_IsInUse(&param0->msgWindow)) {
        Window_Remove(&param0->msgWindow);
    }

    Window_Add(param0->bgConfig, &param0->msgWindow, 2, 2, 19, 27, 4, 12, 0x12D);
    MessageLoader_GetString(param0->msgLoader, msgId, param0->strBuf);
    StringTemplate_Format(param0->strTemplate, param0->unk_BC, param0->strBuf);
    Window_FillTilemap(&param0->msgWindow, 15);
    Window_DrawMessageBoxWithScrollCursor(&param0->msgWindow, TRUE, 0x1E2, 10);
    param0->printerId = Text_AddPrinterWithParams(&param0->msgWindow, FONT_MESSAGE, param0->unk_BC, 0, 0, textSpeed, NULL);
}

void ov55_021DA15C(UnkStruct_ov55_021D868C *param0, int msgId);
