/* ov55_021D8140: no Platinum/HGSS twin; hand-decompiled (k2c) */
#include <nitro.h>

#include "bg_window.h"

#include "../notwin/ov55_021D868C.h"

void ov55_021D8140(UnkStruct_ov55_021D868C *param0)
{
    int i;

    for (i = 0; i < 8; i++) {
        if (Window_IsInUse(&param0->listWindows[i])) {
            Window_Remove(&param0->listWindows[i]);
        }
    }

    for (i = 0; i < 4; i++) {
        if (Window_IsInUse(&param0->unk_348[i])) {
            Window_Remove(&param0->unk_348[i]);
        }
    }

    if (Window_IsInUse(&param0->msgWindow)) {
        Window_Remove(&param0->msgWindow);
    }

    if (Window_IsInUse(&param0->unk_398)) {
        Window_Remove(&param0->unk_398);
    }

    if (Window_IsInUse(&param0->menuWindow)) {
        Window_Remove(&param0->menuWindow);
    }
}
