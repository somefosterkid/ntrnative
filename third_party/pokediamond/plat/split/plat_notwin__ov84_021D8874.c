/* ov84_021D8874: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "heap.h"

#include "../notwin/ov84_end_credits.h"

Sprite *ov84_021D82AC(DpEndCreditsApp *app);

DpEndCreditsBikeScene *ov84_021D8874(DpEndCreditsApp *app, BgConfig *bgConfig) {
    DpEndCreditsBikeScene *scene;

    scene = Heap_Alloc(75, sizeof(DpEndCreditsBikeScene));
    if (scene != NULL) {
        scene->unk_00 = app;
        scene->bgConfig = bgConfig;
        scene->timer = 0;
        scene->unk_18 = 0;
        scene->sprite = ov84_021D82AC(app);
        scene->scrollY = 0;
        scene->scrollSpeed = -0x36;
    }
    return scene;
}
