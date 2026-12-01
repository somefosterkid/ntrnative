#include "global.h"

#include "constants/heap.h"

#include "bg_window.h"
#include "overlay_96_scene.h"

void ov96_021F8D98(Ov96Scene *scene, Ov96TextWindow *param_2, u16 param_3);
void ov96_021F8DD4(Ov96Scene *scene);

void ov96_021F8DD4(Ov96Scene *scene) {
    ov96_021F8D98(scene, &scene->windows[0], 8);
    ov96_021F8D98(scene, &scene->windows[1], 0x18);
    return;
}
