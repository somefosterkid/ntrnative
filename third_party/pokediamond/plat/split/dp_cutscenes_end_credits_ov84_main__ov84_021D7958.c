#include "../notwin/ov84_end_credits.h"
#include "render_oam.h"

void ov84_021D7958(SysTask *task, void *data)
{
    DpEndCreditsApp *app = data;

    SpriteList_Update(app->spriteList);
    RenderOam_Transfer();
}

void ov84_021D7B54(DpEndCreditsApp *app);

Sprite *ov84_021D8260(DpEndCreditsApp *app, const SpriteResourcesHeader *resources, int x, int y, u32 priority, enum NNS_G2D_VRAM_TYPE vramType, BOOL draw);
