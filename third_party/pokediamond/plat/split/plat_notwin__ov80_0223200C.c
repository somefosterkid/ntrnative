/* GTSSelectMon_RemoveWindows: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"

void GTSSelectMon_RemoveWindows(s32 arg0) {
    Window_Remove(arg0 + 0xFB8);
    Window_Remove(arg0 + 0xEE8);
    Window_Remove(arg0 + 0xED8);
    Window_Remove(arg0 + 0xE98);
    Window_Remove(arg0 + 0xEC8);
    Window_Remove(arg0 + 0xEB8);
}
