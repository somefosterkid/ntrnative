/* GTSWFCInit_CleanupWindows: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"

void GTSWFCInit_CleanupWindows(s32 arg0) {
    Window_Remove(arg0 + 0xE98);
    Window_Remove(arg0 + 0xEB8);
    Window_Remove(arg0 + 0xEC8);
}
