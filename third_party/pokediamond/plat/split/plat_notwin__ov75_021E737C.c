/* SetupTextLoaders: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/heap.h"
#include "constants/narc.h"
#include "font_special_chars.h"
#include "message.h"
#include "string_gf.h"
#include "string_template.h"

#include "../notwin/ov75_021E7214.h"

void SetupTextLoaders(UnkStruct_ov75_021E737C *arg0) {
    arg0->unk_114 = MessageLoader_Init(MSG_LOADER_PRELOAD_ENTIRE_BANK, NARC_INDEX_MSGDATA__PL_MSG, 7U, 6U);
    arg0->unk_110 = FontSpecialChars_Init(1U, 2U, 0U, HEAP_ID_6);
    arg0->unk_118 = StringTemplate_Default(6U);
    arg0->unk_11C = MessageLoader_Init(MSG_LOADER_PRELOAD_ENTIRE_BANK, NARC_INDEX_MSGDATA__PL_MSG, 0x158U, 6U);
    arg0->unk_120 = MessageLoader_Init(MSG_LOADER_PRELOAD_ENTIRE_BANK, NARC_INDEX_MSGDATA__PL_MSG, 0x24CU, 6U);
    arg0->unk_3F8 = String_Init(0x100U, 6U);
}
