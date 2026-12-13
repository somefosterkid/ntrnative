/* PartyMenu_ConfirmItemUpdate: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "system.h"

#include "../notwin/SwapPokemonItem.h"

s32 ResetWindowOnInput(void *);
s32 sub_0201BD70(u8);

s32 PartyMenu_ConfirmItemUpdate(UnkStruct_PartyMenu_ConfirmItemUpdate *arg0) {
    if ((sub_0201BD70(arg0->unk_B24) == 0) && (3 & gSystem.pressedKeys)) {
        return ResetWindowOnInput(arg0);
    }
    return 0xB;
}
