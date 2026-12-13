/* ov84_021D7F94: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "../notwin/ov84_end_credits.h"

#include "sprite.h"

void ov84_021D7EDC(DpEndCreditsApp *app);
void ov84_021D8240(SpriteResourcesHeader *resources, UnkStruct_ov84_021D821C *anim, NNSG2dImageProxy *imageProxy, NNSG2dImagePaletteProxy *paletteProxy, u32 priority);
Sprite *ov84_021D8260(DpEndCreditsApp *app, const SpriteResourcesHeader *resources, int x, int y, u32 priority, enum NNS_G2D_VRAM_TYPE vramType, BOOL draw);
void GfGfx_EngineATogglePlanes(u8 layerMask, u8 enable);
void GfGfx_EngineBTogglePlanes(u8 layerMask, u8 enable);
void sub_020200BC(Sprite *sprite, BOOL animate);
void sub_020200D8(Sprite *sprite, fx32 speed);

void ov84_021D7F94(DpEndCreditsApp *app) {
    SpriteResourcesHeader resources;

    ov84_021D7EDC(app);
    ov84_021D8240(&resources, app->anim, &app->imageProxy[0], &app->plttProxy[0], 1);
    app->sprite = ov84_021D8260(app, &resources, 0xC8, 0x160, 0, 1, 0);
    sub_020200BC(app->sprite, 1);
    sub_020200D8(app->sprite, 0x1000);
    GfGfx_EngineATogglePlanes(0x10U, 1U);
    GfGfx_EngineBTogglePlanes(0x10U, 1U);
}
