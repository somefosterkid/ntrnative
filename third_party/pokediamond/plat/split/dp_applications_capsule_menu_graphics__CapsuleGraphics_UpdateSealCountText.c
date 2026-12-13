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

void CapsuleGraphics_PopulateSealPage(CapsuleAppManager *appMan, int pageCutoff);

void CapsuleGraphics_PrintMessage(Window *window, int entryID);

void CapsuleGraphics_UpdateSealCountText(CapsuleAppManager *appMan, int index)
{
    int sealID;
    String *string;
    Window *window = &appMan->graphicsMan.windows[index + 3];

    sealID = appMan->sealPages.sealIDs[index];

    if (sealID == 0) {
        Window_FillTilemap(window, 0xEE);
        Window_CopyToVRAM(window);
        return;
    }

    Window_FillTilemap(window, 0);

    string = String_Init(100, HEAP_ID_53);
    String_FormatInt(string, SealCase_GetSealCount(appMan->sealCount, sealID - 1), 3, 1, 1);
    Text_AddPrinterWithParamsAndColor(window, FONT_SYSTEM, string, SEAL_COUNT_TEXT_XOFFSET, 0, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(1, 2, 0), NULL);
    Window_CopyToVRAM(window);
    String_Free(string);
}

void CapsuleGraphics_UpdateSealNameText(Window *window, int entryID);

void CapsuleGraphics_SetPageSpritesDrawFlag(CapsuleAppManager *appMan, int flag);
