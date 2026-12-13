/* RankingsMachine_HandleDeleteRankingInput: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "nitro/pad/common/pad.h"
#include "sprite.h"
#include "sprite_system.h"
#include "system.h"

#include "../notwin/sub_020627DC.h"

void RankingsMachine_PrintRecordExplanation(UnkStruct_RankingsMachine_Delete *machineMan);

int RankingsMachine_HandleDeleteRankingInput(UnkStruct_RankingsMachine_Delete *machineMan)
{
    if (JOY_NEW(PAD_BUTTON_B)) {
        RankingsMachine_PrintRecordExplanation(machineMan);
        return 5;
    }

    if (JOY_NEW(PAD_BUTTON_A)) {
        machineMan->deleteState = 0;
        machineMan->rankingToDelete = &(machineMan->machineRankings[machineMan->selectedRecordID].rankingsInfo[machineMan->rankingIDs[machineMan->cursorPos]]);

        if (machineMan->rankingToDelete->playerID == 0xFF) {
            return 8;
        }

        return 7;
    }

    if (JOY_NEW(PAD_KEY_UP)) {
        if (machineMan->cursorPos > 0) {
            --machineMan->cursorPos;
            ManagedSprite_SetPositionXY(machineMan->managedSprites[0], 126, 16 + 16 * machineMan->cursorPos);
        }
    }

    if (JOY_NEW(PAD_KEY_DOWN)) {
        if (machineMan->cursorPos < machineMan->lastRankingID - 1) {
            ++machineMan->cursorPos;
            ManagedSprite_SetPositionXY(machineMan->managedSprites[0], 126, 16 + 16 * machineMan->cursorPos);
        }
    }

    return 6;
}
