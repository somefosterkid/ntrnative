#include "global.h"

#include "constants/heap.h"

#include "sprite.h"
#include "unk_02009D48.h"
#include "overlay_96_scene.h"

void ov96_021F87D0(Ov96Scene *scene);

void ov96_021F87D0(Ov96Scene *scene) {
    SpriteList_RenderAndAnimateSprites(scene->spriteList);
    return;
}

void ov96_021F8980(Ov96Scene *scene);
void ov96_021F8A50(Ov96Scene *scene);
void ov96_021F8AFC(Ov96Scene *scene, u8 param_2, Ov96NamePlate *plate);
void ov96_021F8DD4(Ov96Scene *scene);
void ov96_021F87E0(Ov96Scene *scene, s32 param_2);

void ov96_021F87E0(Ov96Scene *scene, s32 param_2) {
    u32 uVar1;
    Ov96NamePlate *plate;

    ov96_021F8980(scene);
    ov96_021F8A50(scene);
    uVar1 = 0;
    plate = scene->plates;
    do {
        ov96_021F8AFC(scene, uVar1 & 0xff, plate);
        uVar1 = uVar1 + 1;
        plate++;
    } while ((s32)uVar1 < 5);
    ov96_021F8DD4(scene);
    G2dRenderer_SetSubSurfaceCoords(&scene->renderer, 0, 0x12c000);
    G2dRenderer_SetMainSurfaceCoords(&scene->renderer, 0, 0);
    return;
}

#if defined(SDK_PORT) || defined(NONMATCHING)
#include "g2d_renderer.h"

void ov96_021F8A98(SpriteTemplate *param_1, Ov96Scene *scene, u32 param_3, NNS_G2D_VRAM_TYPE param_4);
Sprite *ov96_021F8ACC(SpriteTemplate *param_1, s32 param_2, u32 param_3);

// Creates the four sprites of name plate `plate`; the 4th (sprites[3]) gets image/palette VRAM slots by `slot`.
void ov96_021F8AFC(Ov96Scene *scene, u8 slot, Ov96NamePlate *plate) {
    SpriteTemplate tmpl;
    NNSG2dImageProxy *img;
    NNSG2dImagePaletteProxy *pal;
    NNS_G2D_VRAM_TYPE vram;
    Sprite *sprite;
    u32 loc;

    ov96_021F8A98(&tmpl, scene, 0, NNS_G2D_VRAM_TYPE_2DMAIN);
    plate->sprites[0] = ov96_021F8ACC(&tmpl, 0x11, 4);
    plate->sprites[1] = ov96_021F8ACC(&tmpl, 5, 0);
    plate->sprites[2] = ov96_021F8ACC(&tmpl, 0x12, 1);
    sprite = plate->sprites[3] = ov96_021F8ACC(&tmpl, 0, 2);
    vram = Sprite_GetVramType(sprite);
    img = Sprite_GetImageProxy(sprite);
    pal = Sprite_GetPaletteProxy(sprite);
    loc = NNS_G2dGetImageLocation(img, vram);
    NNS_G2dInitImageProxy(img);
    NNS_G2dSetImageLocation(img, vram, (slot << 9) + loc);
    loc = NNS_G2dGetImagePaletteLocation(pal, vram);
    NNS_G2dInitImagePaletteProxy(pal);
    NNS_G2dSetImagePaletteLocation(pal, vram, ((slot + 6) << 5) + loc);
    Sprite_SetImageProxy(sprite, img);
    Sprite_SetPaletteProxy(sprite, pal);
    Sprite_SetPalOffset(sprite, slot);
}
#endif
