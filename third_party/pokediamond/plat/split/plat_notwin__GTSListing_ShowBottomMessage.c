/* GTSListing_ShowBottomMessage: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "font.h"
#include "gts_application/gts.h"
#include "message.h"
#include "pokemon.h"
#include "render_window.h"
#include "string_gf.h"
#include "string_template.h"
#include "struct_defs/pokemon.h"
#include "text.h"

void GTSListing_ShowBottomMessage(GTSApplicationState *appState, int messageId, int textSpeed, int unused1, u16 unused2, Pokemon *mon)
{
    String *str;

    StringTemplate_SetSpeciesName(appState->stringTemplate, 0, Pokemon_GetBoxPokemon(mon));
    str = MessageLoader_GetNewString(appState->gtsMessageLoader, messageId);
    StringTemplate_Format(appState->stringTemplate, appState->genericMessageBuffer, str);
    Window_FillTilemap(&appState->bottomInstructionWindow, 0xf0f);
    Window_DrawMessageBoxWithScrollCursor(&appState->bottomInstructionWindow, 0, 1, 10);

    appState->textPrinter = Text_AddPrinterWithParams(&appState->bottomInstructionWindow, FONT_MESSAGE, appState->genericMessageBuffer, 0, 0, textSpeed, NULL);

    String_Free(str);
}
