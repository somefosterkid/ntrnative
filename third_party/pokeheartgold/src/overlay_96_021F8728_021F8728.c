#include "global.h"

#include "bg_window.h"
#include "heap.h"
#include "sprite.h"
#include "sprite_transfer.h"
#include "unk_02009D48.h"
#include "unk_0200A090.h"
#include "unk_02013534.h"
#include "overlay_96_scene.h"

void ov96_021F8E94(Ov96PlateText *param_1);

void ov96_021F8728(Ov96Scene *scene);

void ov96_021F8728(Ov96Scene *scene) {
    s32 i;
    Ov96TextWindow *window;

    for (i = 0; i < 5; i++) {
        ov96_021F8E94(&scene->plates[i].name);
        ov96_021F8E94(&scene->plates[i].label);
        Sprite_Delete(scene->plates[i].sprites[0]);
        Sprite_Delete(scene->plates[i].sprites[1]);
        Sprite_Delete(scene->plates[i].sprites[2]);
        Sprite_Delete(scene->plates[i].sprites[3]);
    }
    i = 0;
    window = scene->windows;
    do {
        sub_02013938(window->textMgr);
        RemoveWindow(&window->window);
        i = i + 1;
        window++;
    } while (i < 2);
    sub_020135AC(scene->fontSystem);
    SpriteTransfer_DeleteCharTransferTask(scene->charRes);
    SpriteTransfer_DeletePlttTransferTask(scene->plttRes);
    i = 0;
    do {
        Destroy2DGfxResObjMan(scene->resMan[i]);
        i = i + 1;
    } while (i < 6);
    SpriteList_Delete(scene->spriteList);
    Heap_Free(scene);
    return;
}
