#include "global.h"

#include "bg_window.h"
#include "heap.h"
#include "obj_char_transfer.h"
#include "unk_02013534.h"
#include "overlay_96_panel.h"

void ov96_021F8E94(Ov96PlateText *param_1);

void ov96_021F8E94(Ov96PlateText *param_1) {
    if (param_1->textObj != NULL) {
        TextOBJ_Destroy(param_1->textObj);
        sub_02021B5C(&param_1->res);
        param_1->textObj = NULL;
    }
    return;
}

Ov96Panel *ov96_021F8EB0(enum HeapID heapID, BgConfig *bgConfig, struct Ov96SpriteMgr *spriteMgr);

Ov96Panel *ov96_021F8EB0(enum HeapID heapID, BgConfig *bgConfig, struct Ov96SpriteMgr *spriteMgr) {
    UnkStruct_02013910 *a0;
    Ov96TextWindow *window;
    Ov96Panel *panel;

    panel = Heap_Alloc(heapID, sizeof(Ov96Panel));
    MI_CpuFill8(panel, 0U, sizeof(Ov96Panel));
    panel->heapID = heapID;
    panel->fontSystem = FontSystem_NewInit(4, heapID);
    panel->spriteMgr = spriteMgr;
    window = &panel->window;
    InitWindow(&window->window);
    AddTextWindowTopLeftCorner(bgConfig, &window->window, 8U, 2U, 0U, 0U);
    a0 = sub_02013910(&window->window, panel->heapID);
    window->textMgr = a0;
    window->vramOffset = sub_02013948(a0, NNS_G2D_VRAM_TYPE_2DSUB);
    return panel;
}
