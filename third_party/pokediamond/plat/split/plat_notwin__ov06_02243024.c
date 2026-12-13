/* ov06_02243024: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "../notwin/SetEternaGymFlowerClockState.h"
#include "bg_window.h"
#include "list_menu.h"
#include "message.h"
#include "render_window.h"
#include "sound_playback.h"
#include "string_gf.h"
#include "string_template.h"

void ov06_02243024(EternaGymFlowerClock *arg0)
{
    int i;

    Sound_PlayEffect(0x5DC);
    Window_EraseMessageBox(&arg0->msgWindow, 0);
    Window_Remove(&arg0->msgWindow);
    ListMenu_Free(arg0->listMenu, NULL, NULL);
    Window_EraseStandardFrame(arg0->listTemplate.window, 0);
    Window_Remove(&arg0->listWindow);
    for (i = 0; i < ETERNA_GYM_FLOWER_CLOCK_NUM_STRINGS; i++) {
        String_Free(arg0->strings[i]);
    }
    StringTemplate_Free(arg0->template);
    MessageLoader_Free(arg0->msgLoader);
}
