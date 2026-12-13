/* DrawYesNoChoice: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */


#include "applications/party_menu/windows.h"

s32 DrawYesNoChoice(PartyMenuApplication *application) {
    PartyMenu_DrawYesNoChoice(application);
    return 0x17;
}
