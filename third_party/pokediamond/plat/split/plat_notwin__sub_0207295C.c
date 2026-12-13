/* PartyMenu_LoadContextMenuPrompt: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "message.h"
#include "party.h"
#include "pokemon.h"
#include "string_gf.h"
#include "string_template.h"
#include "struct_defs/pokemon.h"

#include "../notwin/sub_02072844.h"

void PartyMenu_LoadContextMenuPrompt(UnkStruct_sub_0207295C *arg0) {
    Pokemon *temp_r6;
    String *temp_r4;
    UnkStruct_sub_0207295C_1 *temp_r2;

    temp_r2 = arg0->unk_5A4;
    if (temp_r2->unk_20 == 0xF) {
        MessageLoader_GetString(arg0->unk_69C, 0x2AU, arg0->unk_6A4);
        return;
    }
    temp_r6 = Party_GetPokemonBySlotIndex(temp_r2->unk_00, (s32) arg0->unk_B25);
    temp_r4 = MessageLoader_GetNewString(arg0->unk_69C, 0x25U);
    StringTemplate_SetNickname(arg0->unk_6A0, 0U, Pokemon_GetBoxPokemon(temp_r6));
    StringTemplate_Format(arg0->unk_6A0, arg0->unk_6A4, temp_r4);
    String_Free(temp_r4);
}
