/* PartyMenu_ShowItemSwapConfirmation: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/SwapPokemonItem.h"

s32 PartyMenu_DrawYesNoChoice(void *);
s32 sub_0201BD70(u8);

s32 PartyMenu_ShowItemSwapConfirmation(UnkStruct_PartyMenu_ShowItemSwapConfirmation *arg0) {
    if (sub_0201BD70(arg0->unk_B24) == 0) {
        PartyMenu_DrawYesNoChoice(arg0);
        return 0xA;
    }
    return 9;
}
