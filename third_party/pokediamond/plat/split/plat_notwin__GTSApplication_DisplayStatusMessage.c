/* GTSApplication_DisplayStatusMessage: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "font.h"
#include "gts_application/gts.h"
#include "message.h"
#include "render_window.h"
#include "string_gf.h"
#include "string_template.h"
#include "text.h"

void GTSApplication_DisplayStatusMessage(GTSApplicationState *appState, MessageLoader *messageLoader, int messageId, int textSpeed, u16 unused)
{
    String *template = MessageLoader_GetNewString(messageLoader, messageId);

    StringTemplate_Format(appState->stringTemplate, appState->genericMessageBuffer, template);
    String_Free(template);
    Window_FillTilemap(&appState->bottomInstructionWindow, 0xf0f);
    Window_DrawMessageBoxWithScrollCursor(&appState->bottomInstructionWindow, 0, 1, 10);

    appState->textPrinter = Text_AddPrinterWithParams(&appState->bottomInstructionWindow, FONT_MESSAGE, appState->genericMessageBuffer, 0, 0, textSpeed, NULL);
    appState->frameDelay = 0;
}
