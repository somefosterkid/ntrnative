/* ov82_0222E474: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"

void ov82_0222E474(s32 arg0) {
    Window_Remove(arg0 + 0xD80);
    Window_Remove(arg0 + 0xDB0);
    Window_Remove(arg0 + 0xD90);
    Window_Remove(arg0 + 0xDA0);
    Window_Remove(arg0 + 0xDC0);
}
