/* PartyMenu_DrawYesNoChoice: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "menu.h"

#include "../notwin/sub_020732CC.h"

extern WindowTemplate sYesNoChoiceTemplate;

void PartyMenu_DrawYesNoChoice(UnkStruct_sub_020732CC *arg0) {
    arg0->unk_6FC = Menu_MakeYesNoChoice(arg0->unk_00, &sYesNoChoiceTemplate, 1U, 0xEU, 0xCU);
}
