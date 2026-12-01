#include "global.h"
#include "bg_window.h"
#include "heap.h"
#include "message_format.h"
#include "msgdata.h"
#include "overlay_96_ov96_hud.h"

void ov96_021F3C38(Ov96Hud *hud);

void ov96_021F3C38(Ov96Hud *hud) {
    s32 i;

    for (i = 0; i < 12; i++) {
        Heap_Free(hud->sub.icons[i].charData);
        Heap_Free(hud->sub.icons[i].plttData);
    }
    for (i = 0; i < 4; i++) {
        Heap_Free(hud->scrnBuf[i]);
    }
    Heap_Free(hud->scrnBuf[4]);
    for (i = 0; i < 2; i++) {
        Heap_Free(hud->scrnBuf[5 + i]);
    }
    MessageFormat_Delete(hud->msgFmt);
    DestroyMsgData(hud->msgData);
    for (i = 0; i < 5; i++) {
        RemoveWindow(&hud->windows[i]);
    }
    Heap_Free(hud);
}
