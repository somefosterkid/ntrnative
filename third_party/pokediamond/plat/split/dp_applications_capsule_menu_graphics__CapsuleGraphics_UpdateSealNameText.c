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

void CapsuleGraphics_UpdateSealCountText(CapsuleAppManager *appMan, int index);

void CapsuleGraphics_UpdateSealNameText(Window *window, int entryID)
{
    MessageLoader *messageLoader;
    String *string;

    if (entryID == 0xFFFF) {
        Window_FillTilemap(window, 15);
        Window_CopyToVRAM(window);
        return;
    }

    messageLoader = MessageLoader_Init(MSG_LOADER_PRELOAD_ENTIRE_BANK, 26, 10, HEAP_ID_53);
    string = MessageLoader_GetNewString(messageLoader, entryID);

    Window_FillTilemap(window, 15);
    Text_AddPrinterWithParams(window, FONT_SYSTEM, string, 0, 0, TEXT_SPEED_INSTANT, NULL);
    Window_CopyToVRAM(window);
    String_Free(string);
    MessageLoader_Free(messageLoader);
}

void CapsuleGraphics_SetPageSpritesDrawFlag(CapsuleAppManager *appMan, int flag);
