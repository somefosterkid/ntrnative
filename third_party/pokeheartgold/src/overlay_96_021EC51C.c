#include "global.h"

#include "sprite_system.h"

#include "overlay_96_app_021ed1d0.h"

void ov96_021EC51C(Ov96App_021ED1D0 *arg0);

void ov96_021EC51C(Ov96App_021ED1D0 *arg0) {
    u8 v1;

    v1 = 0;
    do {
        if (arg0->sprites[v1] != NULL) {
            Sprite_DeleteAndFreeResources(arg0->sprites[v1]);
            arg0->sprites[v1] = NULL;
        }
        v1 += 1;
    } while ((u32)v1 < 0x1AU);
    SpriteSystem_FreeResourcesAndManager(arg0->spriteSystem, arg0->spriteManager);
    SpriteSystem_Free(arg0->spriteSystem);
}
