/* BattleRegulation_GetNameByIndex: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "battle_regulation.h"
#include "constants/narc.h"
#include "message.h"
#include "savedata.h"
#include "string_gf.h"

void BattleRegulation_GetNameByIndex(SaveData *arg0, int arg1, String *arg2, enum HeapID arg3) {
    MessageLoader *temp_r0;

    if (arg1 < 5U) {
        temp_r0 = MessageLoader_Init(MSG_LOADER_PRELOAD_ENTIRE_BANK, NARC_INDEX_MSGDATA__PL_MSG, 0x13AU, arg3);
        MessageLoader_GetString(temp_r0, arg1 + 0x38, arg2);
        MessageLoader_Free(temp_r0);
        return;
    }
    BattleRegulation_GetName(BattleRegulation_Load(arg0, 0), arg2);
}
