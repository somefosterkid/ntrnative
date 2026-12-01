#include "global.h"

#include "bg_window.h"
#include "unk_02013534.h"
#include "overlay_96_scene.h"

void ov96_021F8D98(Ov96Scene *scene, Ov96TextWindow *textWindow, u16 width);

void ov96_021F8D98(Ov96Scene *scene, Ov96TextWindow *textWindow, u16 width) {
    UnkStruct_02013910 *a0;

    InitWindow(&textWindow->window);
    AddTextWindowTopLeftCorner(scene->bgConfig, &textWindow->window, width, 2U, 0U, 0U);
    a0 = sub_02013910(&textWindow->window, scene->heapID);
    textWindow->textMgr = a0;
    textWindow->vramOffset = sub_02013948(a0, NNS_G2D_VRAM_TYPE_2DMAIN);
}
