#include "global.h"
#include "heap.h"
#include "message_format.h"
#include "msgdata.h"
#include "pokeathlon/pokeathlon.h"
#include "overlay_96_ov96_hud.h"

s32 ov96_021F4558(Ov96Hud *);

Ov96Hud *ov96_021F3BF0(enum HeapID heapID, BgConfig *bgConfig, PokeathlonCourseData *data);

Ov96Hud *ov96_021F3BF0(enum HeapID heapID, BgConfig *bgConfig, PokeathlonCourseData *data) {
    Ov96Hud *hud;

    hud = Heap_Alloc(heapID, sizeof(Ov96Hud));
    MI_CpuFill8(hud, 0U, sizeof(Ov96Hud));
    hud->heapId = heapID;
    hud->bgConfig = bgConfig;
    hud->data = data;
    ov96_021F4558(hud);
    hud->msgData = NewMsgDataFromNarc(MSGDATA_LOAD_LAZY, NARC_msgdata_msg, 0x135, heapID);
    hud->msgFmt = MessageFormat_New(heapID);
    return hud;
}
