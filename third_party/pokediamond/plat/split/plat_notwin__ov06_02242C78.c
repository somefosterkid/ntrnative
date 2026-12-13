/* ov06_02242C78: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/narc.h"
#include "message.h"
#include "string_gf.h"
#include "string_template.h"

#include "../notwin/SetEternaGymFlowerClockState.h"

void ov06_02242C78(FieldSystem *fieldSystem, EternaGymFlowerClock *clock, u8 arg2, u32 arg3)
{
    int i;

    clock->msgLoader = MessageLoader_Init(MSG_LOADER_LOAD_ON_DEMAND, NARC_INDEX_MSGDATA__PL_MSG, 0x141, 4);
    clock->template = StringTemplate_Default(4);
    clock->fieldSystem = fieldSystem;
    clock->unk_5D = arg2;
    clock->numEntries = 0;

    for (i = 0; i < ETERNA_GYM_FLOWER_CLOCK_NUM_ENTRIES; i++) {
        clock->entries[i].text = 0;
        clock->entries[i].value = 0;
    }

    for (i = 0; i < ETERNA_GYM_FLOWER_CLOCK_NUM_STRINGS; i++) {
        clock->strings[i] = String_Init(0x40, 4);
    }
}
