/* TrainerCaseApp_InitStrings: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/narc.h"
#include "message.h"
#include "string_gf.h"

#include "../notwin/ov57_021D79AC.h"

void TrainerCaseApp_InitStrings(UnkStruct_ov57_021D79AC *arg0) {
    MessageLoader *temp_r0;

    arg0->unk_3308 = String_Init(4U, 0x19U);
    arg0->unk_330C = String_Init(5U, 0x19U);
    temp_r0 = MessageLoader_Init(MSG_LOADER_PRELOAD_ENTIRE_BANK, NARC_INDEX_MSGDATA__PL_MSG, 0x22DU, 0x19U);
    MessageLoader_GetString(temp_r0, 0xBU, arg0->unk_330C);
    MessageLoader_Free(temp_r0);
}
