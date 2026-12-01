#include "global.h"

#include "assert.h"
#include "error_handling.h"
#include "math_util.h"
#include "sprite_system.h"
#include "overlay_96_fall_sprites.h"

struct G2dRenderer;

struct GF_2DGfxResHeader;

struct GF_2DGfxResMan;

struct GF_2DGfxResObjList;

struct ManagedSprite;

struct ManagedSpriteTemplate;

struct Sprite;

struct SpriteList;

struct SpriteManager;

struct SpriteResourceHeaderList;

struct SpriteSystem;

extern const ManagedSpriteTemplate ov96_0221B0BC;

void ov96_021ECDEC(Ov96FallEntry *param0, SpriteSystem *spriteSystem, SpriteManager *spriteManager);

void ov96_021ECDEC(Ov96FallEntry *param0, SpriteSystem *spriteSystem, SpriteManager *spriteManager) {
    ManagedSpriteTemplate tmpl;
    float f;
    u32 rem;

    if (param0 == NULL) {
        GF_AssertFail();
    }
    MI_CpuFill8(param0, 0, sizeof(Ov96FallEntry));

    if (MTRandom() % 5 != 0) {
        rem = MTRandom() % 5;
        f = (float)(rem << 12) + 0.5f;
    } else {
        rem = MTRandom() % 5;
        f = (float)(rem << 12) - 0.5f;
    }
    param0->velY = ((int)f >> 1) + 0x1800;

    if (MTRandom() & 1) {
        f = (float)((MTRandom() << 31) >> 19) + 0.5f;
    } else {
        f = (float)((MTRandom() << 31) >> 19) - 0.5f;
    }
    param0->amplitude = ((int)f + 0x19a) >> 1;

    if ((u8)MTRandom() != 0) {
        f = (float)((MTRandom() << 24) >> 12) + 0.5f;
    } else {
        f = (float)((MTRandom() << 24) >> 12) - 0.5f;
    }
    param0->x = (int)f;

    rem = MTRandom() % 5;
    param0->speed = rem + 1;
    param0->active = 1;

    tmpl = ov96_0221B0BC;
    tmpl.x = param0->x >> 12;
    if ((MTRandom() & 1) == 0) {
        tmpl.animation = 0xc;
    }
    param0->sprite = SpriteSystem_NewSpriteWithYOffset(spriteSystem, spriteManager, &tmpl, 0x20c000);
    ManagedSprite_SetAnimateFlag(param0->sprite, 1);
}
