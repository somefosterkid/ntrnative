/* BufferLearnedMoveInSlot: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/party_menu/defs.h"
#include "message.h"
#include "party.h"
#include "pokemon.h"
#include "string_gf.h"
#include "string_list.h"
#include "string_template.h"
#include "dpcall/BufferMoveName.h"

u8 BufferLearnedMoveInSlot(PartyMenuApplication *application, u8 moveSlot) {
    String *temp_r7;
    u16 temp_r4;

    temp_r4 = (u16) Pokemon_GetValue(Party_GetPokemonBySlotIndex(application->partyMenu->party, (s32) application->unk_B0D), moveSlot + 0x36, NULL);
    temp_r7 = MessageLoader_GetNewString(application->messageLoader, moveSlot + 0xA2);
    BufferMoveName(application->template, 0U, (u32) temp_r4);
    StringTemplate_Format(application->template, application->tmpFormat, temp_r7);
    String_Free(temp_r7);
    if (temp_r4 == 0) {
        StringList_AddFromString((StringList *) application->menuStrings[0x13], application->tmpFormat, -3U);
        return 0U;
    }
    StringList_AddFromString((StringList *) application->menuStrings[0x13], application->tmpFormat, (u32) moveSlot);
    return 1U;
}
