#include "applications/capsule_menu/graphics.h"

#include <nitro.h>
#include <string.h>

#include "constants/narc.h"

#include "struct_defs/seal_case.h"

#include "applications/capsule_menu/defs.h"
#include "applications/capsule_menu/main.h"
#include "applications/capsule_menu/manager.h"

#include "ball_seal_info.h"
#include "bg_window.h"
#include "font.h"
#include "heap.h"
#include "message.h"
#include "sprite.h"
#include "sprite_system.h"
#include "string_gf.h"
#include "text.h"

#define SEAL_COUNT_TEXT_XOFFSET 7

/* D/P: NARC_INDEX_MSGDATA__MSG (26); the capsule menu text banks are 8 (messages) and 10 (seal names); D/P prints with FONT_SYSTEM */

void CapsuleGraphics_PopulateSealPage(CapsuleAppManager *appMan, int pageCutoff)
{
    int i;
    int sealIndex;
    int uniqueSeals;
    int maxSeals;
    BOOL sealOnCapsule;

    sealIndex = 0;
    uniqueSeals = 0;
    maxSeals = pageCutoff;

    for (i = 0; i < SEALS_PER_PAGE; i++) {
        appMan->sealPages.sealIDs[i] = 0;
    }

    maxSeals *= 8;

    for (i = 0; i < SEAL_ID_MAX; i++) {
        sealOnCapsule = SealIsOnCapsule(&appMan->activeCapsule, i);

        if (appMan->sealCounts[i] != 0 || sealOnCapsule == TRUE) {
            uniqueSeals++;

            if (uniqueSeals > maxSeals) {
                appMan->sealPages.sealIDs[sealIndex] = i + 1;
                sealIndex++;

                if (sealIndex >= SEALS_PER_PAGE) {
                    break;
                }
            }
        }
    }
}

void CapsuleGraphics_PrintMessage(Window *window, int entryID);

void CapsuleGraphics_UpdateSealCountText(CapsuleAppManager *appMan, int index);

void CapsuleGraphics_UpdateSealNameText(Window *window, int entryID);

void CapsuleGraphics_SetPageSpritesDrawFlag(CapsuleAppManager *appMan, int flag);
