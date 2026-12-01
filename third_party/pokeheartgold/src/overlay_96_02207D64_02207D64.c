#include "global.h"
#include "bg_window.h"
#include "heap.h"
#include "message_format.h"
#include "msgdata.h"
#include "pm_string.h"
#include "overlay_96_ov96hurdle_hud.h"

void ov96_02207D64(Ov96HurdleHud *hud);

void ov96_02207D64(Ov96HurdleHud *hud) {
    s32 i;

    for (i = 0; i < 3; i++) {
        Heap_Free(hud->picRes[i].charBuf);
        Heap_Free(hud->picRes[i].palBuf);
    }
    for (i = 0; i < 12; i++) {
        Heap_Free(hud->iconFile[i]);
    }
    Heap_Free(hud->scrnFile);
    for (i = 0; i < 3; i++) {
        String_Delete(hud->names[i]);
    }
    MessageFormat_Delete(hud->msgFormat);
    DestroyMsgData(hud->msgData);
    RemoveWindow(&hud->window);
    Heap_Free(hud);
}
