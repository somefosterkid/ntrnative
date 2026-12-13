/* PartyMenu_HandleInput: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/party_menu/defs.h"
#include "applications/party_menu/main.h"
#include "nitro/pad/common/pad.h"
#include "sound_playback.h"
#include "system.h"

u8 PartyMenu_HandleInput(PartyMenuApplication *application);
void sub_0207FFC8(PartyMenuApplication *application);
u8 PartyMenu_HandleNavigationAndTouchScreen(PartyMenuApplication *application);

u8 PartyMenu_HandleInput(PartyMenuApplication *application)
{
    if (JOY_NEW(PAD_BUTTON_A)) {
        if (application->currPartySlot == 6) {
            return PARTY_MENU_INPUT_4;
        } else if (application->currPartySlot == 7) {
            Sound_PlayEffect(SE_CONFIRM_sseq_3);

            if (application->hideCancel == FALSE) {
                return PARTY_MENU_INPUT_CANCEL;
            }
        } else if (application->partyMenu->mode == PARTY_MENU_MODE_SELECT_NO_PROMPT || application->partyMenu->mode == PARTY_MENU_MODE_NPC_TRADE) {
            Sound_PlayEffect(SE_CONFIRM_sseq_3);
            return PARTY_MENU_INPUT_CONFIRM;
        } else if (application->partyMenu->mode == PARTY_MENU_MODE_FEED_POFFIN || application->partyMenu->mode == PARTY_MENU_MODE_MAILBOX) {
            if (application->partyMembers[application->currPartySlot].isEgg == FALSE) {
                Sound_PlayEffect(SE_CONFIRM_sseq_3);
                return PARTY_MENU_INPUT_CONFIRM;
            } else {
                Sound_PlayEffect(SEQ_SE_DP_CUSTOM06_sseq);
                return PARTY_MENU_INPUT_NONE;
            }
        } else if (application->partyMenu->mode == PARTY_MENU_MODE_BALL_SEAL) {
            if (application->partyMembers[application->currPartySlot].isEgg == FALSE) {
                Sound_PlayEffect(SE_CONFIRM_sseq_3);
                sub_0207FFC8(application);
                return PARTY_MENU_INPUT_CONFIRM;
            } else {
                Sound_PlayEffect(SEQ_SE_DP_CUSTOM06_sseq);
                return PARTY_MENU_INPUT_NONE;
            }
        } else {
            Sound_PlayEffect(SE_CONFIRM_sseq_3);
            sub_0207FFC8(application);
            return PARTY_MENU_INPUT_CONFIRM;
        }
    }

    if (JOY_NEW(PAD_BUTTON_B)) {
        if (application->hideCancel == FALSE) {
            Sound_PlayEffect(SE_CONFIRM_sseq_3);
            application->currPartySlot = 7;
            return PARTY_MENU_INPUT_CANCEL;
        }
    }

    u8 menuInput = PartyMenu_HandleNavigationAndTouchScreen(application);

    if (menuInput == PARTY_MENU_INPUT_TOUCH_SCREEN) {
        if (application->partyMenu->mode == PARTY_MENU_MODE_FEED_POFFIN
            || application->partyMenu->mode == PARTY_MENU_MODE_MAILBOX
            || application->partyMenu->mode == PARTY_MENU_MODE_BALL_SEAL) {
            if (application->partyMembers[application->currPartySlot].isEgg != FALSE) {
                Sound_PlayEffect(SEQ_SE_DP_CUSTOM06_sseq);
                return PARTY_MENU_INPUT_NONE;
            }
        }
    }

    return menuInput;
}
