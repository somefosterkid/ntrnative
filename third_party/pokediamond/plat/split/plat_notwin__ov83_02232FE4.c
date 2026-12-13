/* UpdateConnectedPlayersCount: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "constants/narc.h"
#include "constants/string.h"
#include "message.h"
#include "message_util.h"
#include "string_gf.h"
#include "string_template.h"
#include "text.h"

#include "../notwin/ov83_02232E0C.h"

void UpdateConnectedPlayersCount(UnkStruct_ov83_02232FE4 *arg0, Window *arg1, s32 arg2) {
    String *temp_r0;

    arg0->unk_2B94 = arg2;
    arg0->unk_29A4 = MessageLoader_Init(MSG_LOADER_LOAD_ON_DEMAND, NARC_INDEX_MSGDATA__PL_MSG, 0x172U, 0x57U);
    arg0->unk_29A0 = StringTemplate_Default(0x57U);
    Window_FillTilemap(arg1, 0U);
    StringTemplate_SetNumber(arg0->unk_29A0, 0U, arg0->unk_2B94, 1U, PADDING_MODE_SPACES, CHARSET_MODE_EN);
    temp_r0 = MessageUtil_ExpandedString(arg0->unk_29A0, arg0->unk_29A4, 0x38U, 0x57U);
    Text_AddPrinterWithParamsAndColor(arg1, 1U, temp_r0, 0U, 0U, 0xFFU, 0x10200U, NULL);
    Window_CopyToVRAM(arg1);
    String_Free(temp_r0);
    MessageLoader_Free(arg0->unk_29A4);
    StringTemplate_Free(arg0->unk_29A0);
}
