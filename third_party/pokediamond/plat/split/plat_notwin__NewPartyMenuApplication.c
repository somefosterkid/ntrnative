/* NewPartyMenuApplication: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "../notwin/party_menu_dp.h"
#include "applications/party_menu/defs.h"
#include "applications/easy_chat/defs.h"
#include "bg_window.h"
#include "constants/heap.h"
#include "constants/narc.h"
#include "constants/pokemon.h"
#include "constants/string.h"
#include "font_special_chars.h"
#include "height_weight_data.h"
#include "message.h"
#include "overlay_manager.h"
#include "string_gf.h"
#include "string_template.h"

PartyMenuApplicationDP *NewPartyMenuApplication(ApplicationManager *appMan)
{
    PartyMenuApplicationDP *application;
    u32 i;

    application = ApplicationManager_NewData(appMan, sizeof(PartyMenuApplicationDP), HEAP_ID_PARTY_MENU);
    memset(application, 0, sizeof(PartyMenuApplicationDP));

    application->partyMenu = ApplicationManager_Args(appMan);
    application->bgConfig = BgConfig_New(HEAP_ID_PARTY_MENU);

    if (application->partyMenu->mode == PARTY_MENU_MODE_SELECT_CONFIRM && application->partyMenu->battleRegulation != NULL) {
        application->heightWeight = HeightWeightData_Load(HEAP_ID_PARTY_MENU);
    } else {
        application->heightWeight = NULL;
    }

    application->messageLoader = MessageLoader_Init(MSG_LOADER_PRELOAD_ENTIRE_BANK, NARC_INDEX_MSGDATA__PL_MSG, 402 /* D/P NARC_msg_narc_0402_bin */, HEAP_ID_PARTY_MENU);
    application->specialChars = FontSpecialChars_Init(15, 14, 0, HEAP_ID_PARTY_MENU);
    application->template = StringTemplate_Default(HEAP_ID_PARTY_MENU);

    for (i = 0; i < MAX_PARTY_SIZE; i++) {
        application->partyMembers[i].name = String_Init(MON_NAME_LEN + 1, HEAP_ID_PARTY_MENU);
    }

    application->tmpString = String_Init(256, HEAP_ID_PARTY_MENU);
    application->tmpFormat = String_Init(256, HEAP_ID_PARTY_MENU);

    for (i = 0; i < PARTY_MENU_DP_NUM_STRS; i++) {
        application->menuStrings[i] = String_Init(32, HEAP_ID_PARTY_MENU);
    }

    application->currPartySlot = application->partyMenu->selectedMonSlot;
    application->prevPartySlot = application->currPartySlot;

    return application;
}
