#include <nitro.h>
#include "palette.h"
#include "sprite_system.h"

extern const SpriteTemplate ov12_022453D8;

/* Platinum ov17_02241720 (D/P: loads from the narc by ID, no open NARC handle) */
ManagedSprite *ov12_02233884(PaletteData *param0, SpriteSystem *param1, SpriteManager *param2, const void *param3, int param4)
{
    ManagedSprite *v0;
    SpriteTemplate v1;
    u32 v2, v3, v4, v5;

    switch (param4) {
    case 0:
        v2 = 31;
        v3 = 1;
        v4 = 32;
        v5 = 30;
        break;
    case 1:
        v2 = 37;
        v3 = 3;
        v4 = 38;
        v5 = 36;
        break;
    default:
        v2 = 34;
        v3 = 2;
        v4 = 35;
        v5 = 33;
        break;
    }

    SpriteSystem_LoadCharResObj(param1, param2, 46, v2, TRUE, NNS_G2D_VRAM_TYPE_2DMAIN, 33001 + param4);
    SpriteSystem_LoadPaletteBuffer(param0, PLTTBUF_MAIN_OBJ, param1, param2, 46, v3, FALSE, 1, NNS_G2D_VRAM_TYPE_2DMAIN, 33002 + param4);
    SpriteSystem_LoadCellResObj(param1, param2, 46, v4, TRUE, 33001 + param4);
    SpriteSystem_LoadAnimResObj(param1, param2, 46, v5, TRUE, 33001 + param4);

    v1 = ov12_022453D8;
    v1.resources[0] = 33001 + param4;
    v1.resources[1] = 33002 + param4;
    v1.resources[2] = 33001 + param4;
    v1.resources[3] = 33001 + param4;
    v1.x = (8 * 12) + (4 * 8) * param4;
    v1.y = (8 * 5) + 0 * param4;

    v0 = SpriteSystem_NewSprite(param1, param2, &v1);
    Sprite_TickFrame(v0->sprite);

    return v0;
}
