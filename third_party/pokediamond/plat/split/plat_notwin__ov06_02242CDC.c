/* ov06_02242CDC: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "list_menu.h"
#include "render_window.h"

#include "../notwin/SetEternaGymFlowerClockState.h"

void ov06_02242DA8(EternaGymFlowerClock *arg0);

void ov06_02242CDC(EternaGymFlowerClock *arg0, u8 arg1, u8 arg2, u16 arg3)
{
    Window_Add(arg0->fieldSystem->bgConfig, &arg0->listWindow, 3, arg1, arg2, 20, 14, 13, 1);
    LoadStandardWindowGraphics(arg0->fieldSystem->bgConfig, 3, 0x3D9, 11, 0, 4);
    Window_DrawStandardFrame(&arg0->listWindow, 1, 0x3D9, 11);
    ov06_02242DA8(arg0);
    arg0->listMenu = ListMenu_New(&arg0->listTemplate, 0, arg3, 4);
}
