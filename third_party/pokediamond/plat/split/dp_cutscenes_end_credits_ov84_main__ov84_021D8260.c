#include "../notwin/ov84_end_credits.h"
#include "render_oam.h"

void ov84_021D7958(SysTask *task, void *data);

void ov84_021D7B54(DpEndCreditsApp *app);

Sprite *ov84_021D8260(DpEndCreditsApp *app, const SpriteResourcesHeader *resources, int x, int y, u32 priority, enum NNS_G2D_VRAM_TYPE vramType, BOOL draw)
{
    SpriteListTemplate template;
    Sprite *sprite;

    template.list = app->spriteList;
    template.resourceData = resources;
    template.position.x = x << FX32_SHIFT;
    template.position.y = y << FX32_SHIFT;
    template.position.z = 0;
    template.priority = priority;
    template.vramType = vramType;
    template.heapID = 75;

    sprite = SpriteList_Add(&template);
    if (sprite != NULL) {
        Sprite_SetAnimateFlag(sprite, TRUE);
        Sprite_SetAnimSpeed(sprite, FX32_ONE);
        Sprite_SetDrawFlag(sprite, draw);
    }
    return sprite;
}
