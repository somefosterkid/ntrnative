/* PartyMenuCB_DetachBallSeal_Clear: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/party_menu/defs.h"
#include "party.h"
#include "pokemon.h"

enum PartyMenuState PartyMenuCB_DetachBallSeal_Clear(PartyMenuApplication *application) {
    Pokemon_ClearBallCapsuleData(Party_GetPokemonBySlotIndex(application->partyMenu->party, (s32) application->unk_B0D));
    application->partyMenu->menuSelectionResult = 0;
    return PARTY_MENU_STATE_27;
}
