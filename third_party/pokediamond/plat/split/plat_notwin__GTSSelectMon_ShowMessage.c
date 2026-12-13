/* GTSSelectMon_ShowMessage: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "font.h"
#include "gts_application/gts.h"
#include "message.h"
#include "render_window.h"
#include "string_gf.h"
#include "string_template.h"
#include "text.h"

void GTSSelectMon_ShowMessage(GTSApplicationState *appState, int entryID, int renderDelay, int unused1, u16 unused2, int isConfirmWindow)
{
    Window *window;
    String *str = MessageLoader_GetNewString(appState->gtsMessageLoader, entryID);
    StringTemplate_Format(appState->stringTemplate, appState->genericMessageBuffer, str);

    if (isConfirmWindow == 0) {
        window = &appState->bottomInstructionWindow;
    } else {
        window = &appState->confirmationWindow;
    }

    Window_FillTilemap(window, 0xf0f);
    Window_DrawMessageBoxWithScrollCursor(window, 0, 1, 10);

    appState->textPrinter = Text_AddPrinterWithParams(window, FONT_MESSAGE, appState->genericMessageBuffer, 0, 0, renderDelay, NULL);

    String_Free(str);
}
