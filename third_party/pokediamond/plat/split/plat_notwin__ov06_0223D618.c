/* Shop_InitStringUtil: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/narc.h"
#include "message.h"
#include "string_template.h"

#include "../notwin/ov06_0223D618.h"

void Shop_InitStringUtil(UnkStruct_ov06_0223D618 *arg0) {
    arg0->unk_88 = MessageLoader_Init(MSG_LOADER_PRELOAD_ENTIRE_BANK, NARC_INDEX_MSGDATA__PL_MSG, 0x1E8U, 0xBU);
    arg0->unk_8C = StringTemplate_Default(0xBU);
}
