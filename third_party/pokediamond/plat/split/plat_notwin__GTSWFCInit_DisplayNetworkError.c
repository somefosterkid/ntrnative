/* GTSWFCInit_DisplayNetworkError: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "constants/heap.h"
#include "font.h"
#include "gts_application/gts.h"
#include "message.h"
#include "render_window.h"
#include "string_gf.h"
#include "string_template.h"
#include "text.h"

void GTSWFCInit_DisplayNetworkError(GTSApplicationState *appState, int messageId)
{
    String *fmtString = String_Init(16 * 8 * 2, HEAP_ID_62);

    MessageLoader_GetString(appState->disconnStatusMessageLoader, messageId, fmtString);
    StringTemplate_Format(appState->stringTemplate, appState->shortErrorBuffer, fmtString);

    Window_FillTilemap(&appState->networkErrWindow, 15);
    Window_DrawStandardFrame(&appState->networkErrWindow, 1, 1 + SCROLLING_MESSAGE_BOX_TILE_COUNT, 11);

    appState->textPrinter = Text_AddPrinterWithParams(&appState->networkErrWindow, FONT_MESSAGE, appState->shortErrorBuffer, 0, 0, TEXT_SPEED_INSTANT, NULL);

    String_Free(fmtString);
}
